cmake_minimum_required(VERSION 3.21)

project(daisybasic_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(DAISYSP_ROOT "${REPO_ROOT}/DaisySP/Source")

set(DAISYSP_MODULES
    Control
    Drums
    Dynamics
    Effects
    Filters
    Noise
    PhysicalModeling
    Sampling
    Synthesis
    Utility
)

file(GLOB DAISYSP_SOURCES CONFIGURE_DEPENDS "${DAISYSP_ROOT}/*/*.cpp")

add_executable(daisybasic_sim
    main.cpp
    "${REPO_ROOT}/DSP.cpp"
    rtaudio/RtAudio.cpp
    ${DAISYSP_SOURCES}
)

target_include_directories(daisybasic_sim PRIVATE
    "${REPO_ROOT}"
    "${CMAKE_CURRENT_SOURCE_DIR}/rtaudio"
    "${DAISYSP_ROOT}"
)

foreach(module IN LISTS DAISYSP_MODULES)
    target_include_directories(daisybasic_sim PRIVATE "${DAISYSP_ROOT}/${module}")
endforeach()

if(MSVC)
    target_compile_options(daisybasic_sim PRIVATE /W3)
else()
    target_compile_options(daisybasic_sim PRIVATE -Wall)
endif()

if(WIN32)
    target_compile_definitions(daisybasic_sim PRIVATE __WINDOWS_WASAPI__)
    target_link_libraries(daisybasic_sim PRIVATE
        winmm
        ole32
        ksuser
        mfplat
        mfuuid
        wmcodecdspuuid
    )
elseif(APPLE)
    target_compile_definitions(daisybasic_sim PRIVATE __MACOSX_CORE__)
    target_link_libraries(daisybasic_sim PRIVATE
        "-framework CoreAudio"
        "-framework CoreFoundation"
    )
else()
    target_compile_definitions(daisybasic_sim PRIVATE __LINUX_ALSA__)
    find_package(Threads REQUIRED)
    target_link_libraries(daisybasic_sim PRIVATE asound Threads::Threads)
endif()

# Keep the binary next to build/ (not build/Release) for MSVC multi-config generators.
foreach(output_config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(daisybasic_sim PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${output_config} "${CMAKE_BINARY_DIR}"
    )
endforeach()