@echo off
setlocal EnableExtensions

set "SCRIPT_DIR=%~dp0"
set "BUILD_DIR=%SCRIPT_DIR%build"
set "EXE=%BUILD_DIR%\daisybasic_sim.exe"

cd /d "%SCRIPT_DIR%"

if not exist "rtaudio\RtAudio.cpp" (
  echo RtAudio submodule missing. From repo root run:
  echo   git submodule update --init simulation/rtaudio
  exit /b 1
)

cmake --preset sim-release
if errorlevel 1 exit /b 1

cmake --build "%BUILD_DIR%" --config Release
if errorlevel 1 exit /b 1

if exist "%EXE%" (
  "%EXE%"
) else (
  echo Build failed: %EXE% not found.
  exit /b 1
)

endlocal