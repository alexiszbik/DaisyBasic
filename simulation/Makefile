# Desktop simulation — GNU Make (used on Windows; also works on macOS and Linux).

REPO_ROOT     := ..
DAISYSP_ROOT  := $(REPO_ROOT)/DaisySP/Source
BUILD_DIR     := build
OBJ_DIR       := $(BUILD_DIR)/obj

DAISYSP_MODULES := Control Drums Dynamics Effects Filters Noise PhysicalModeling Sampling Synthesis Utility

DAISYSP_SRCS := $(wildcard $(DAISYSP_ROOT)/*/*.cpp)
DAISYSP_OBJS := $(addprefix $(OBJ_DIR)/,$(notdir $(DAISYSP_SRCS:.cpp=.o)))

SIM_SRCS     := main.cpp $(REPO_ROOT)/DSP.cpp
RTAUDIO_SRC  := rtaudio/RtAudio.cpp

VPATH := . $(dir $(DAISYSP_SRCS))

CXX      ?= c++
CXXFLAGS := -std=c++17 -O3 -Wall -I$(REPO_ROOT) -Irtaudio $(foreach m,$(DAISYSP_MODULES),-I$(DAISYSP_ROOT)/$(m)) -I$(DAISYSP_ROOT)

# mingw32-make uses sh.exe when it is on PATH, otherwise cmd.exe.
# cmd's mkdir returns 1 if the directory already exists, which breaks `make -j`.
ifeq ($(OS),Windows_NT)
  TARGET      := $(BUILD_DIR)/daisybasic_sim.exe
  RTAUDIO_DEF := -D__WINDOWS_WASAPI__
  LDLIBS      := -lwinmm -lole32 -lksuser -lmfplat -lmfuuid -lwmcodecdspuuid
  WIN_SHELL   := $(notdir $(subst \,/,$(SHELL)))
  ifneq (,$(filter sh sh.exe bash bash.exe,$(WIN_SHELL)))
    MKDIR_P = mkdir -p $(1)
    RM_RF   = rm -rf $(1)
  else
    MKDIR_P = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
    RM_RF   = if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
  endif
else
  UNAME_S := $(shell uname -s 2>/dev/null)
  ifeq ($(UNAME_S),Darwin)
    TARGET      := $(BUILD_DIR)/daisybasic_sim
    RTAUDIO_DEF := -D__MACOSX_CORE__
    LDLIBS      := -framework CoreAudio -framework CoreFoundation
  else
    TARGET      := $(BUILD_DIR)/daisybasic_sim
    RTAUDIO_DEF := -D__LINUX_ALSA__
    LDLIBS      := -lasound -lpthread
  endif
  MKDIR_P = mkdir -p $(1)
  RM_RF   = rm -rf $(1)
endif

RTAUDIO_OBJ := $(OBJ_DIR)/RtAudio.o
MAIN_OBJ    := $(OBJ_DIR)/main.o
DSP_OBJ     := $(OBJ_DIR)/DSP.o

OBJS := $(MAIN_OBJ) $(DSP_OBJ) $(RTAUDIO_OBJ) $(DAISYSP_OBJS)

.PHONY: all clean run

all: $(TARGET)

# Created once. Order-only so a later timestamp on the directory does not rebuild objects.
# Parent first: cmd mkdir does not always create intermediate directories.
$(OBJ_DIR):
	$(call MKDIR_P,$(BUILD_DIR))
	$(call MKDIR_P,$(OBJ_DIR))

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: %.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(RTAUDIO_DEF) -c $< -o $@

$(DSP_OBJ): $(REPO_ROOT)/DSP.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(RTAUDIO_OBJ): $(RTAUDIO_SRC) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(RTAUDIO_DEF) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	$(call RM_RF,$(BUILD_DIR))
