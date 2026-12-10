# DaisyBasic desktop simulation

Terminal app that runs the same `DSP` class as the Daisy firmware, using [RtAudio](https://github.com/thestk/rtaudio) for playback on macOS, Linux, and Windows.

## Prerequisites

- **Git** and submodules: `DaisySP` (repo root) and `simulation/rtaudio`
- **CMake** 3.21+
- A **C++17 compiler**
  - **Windows:** [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/) or Visual Studio Community with *Desktop development with C++* (recommended), or MinGW
  - **macOS:** Xcode Command Line Tools (`xcode-select --install`)
  - **Linux:** `g++`, `cmake`, ALSA dev package (e.g. `libasound2-dev` on Debian/Ubuntu)

```bash
git submodule update --init --recursive
```

### VS Code / Cursor

Install extensions:

- **C/C++** (`ms-vscode.cpptools`)
- **CMake Tools** (`ms-vscode.cmake-tools`)

CMake is configured for the `simulation/` folder (see `.vscode/settings.json`). After opening the repo:

1. **CMake: Select Configure Preset** → *Simulation (Release)*
2. **CMake: Configure**, then **CMake: Build** (or status bar *Build*)
3. Run the `simulation` task (**Terminal → Run Task…**) to build and launch audio.

You still need a compiler on the machine (see above); extensions alone are not enough.

## Run (command line)

**macOS / Linux**

```bash
chmod +x simulation/run_mac.sh
./simulation/run_mac.sh
```

**Windows**

```cmd
simulation\run_win.bat
```

**Manual CMake** (from `simulation/`):

```bash
cmake --preset sim-release
cmake --build build
./build/daisybasic_sim          # macOS / Linux
build\daisybasic_sim.exe        # Windows
```

Build output goes in `simulation/build/` (gitignored). Debug builds use preset `sim-debug` and output in `simulation/build-debug/`.