# DaisyBasic desktop simulation

Terminal app that runs the same `DSP` class as the Daisy firmware, using [RtAudio](https://github.com/thestk/rtaudio) for playback on macOS, Linux, and Windows.

## Prerequisites

- **Git** and submodules: `DaisySP` (repo root) and `simulation/rtaudio`
- A **C++17 compiler**
  - **Windows:** MinGW-w64 (`g++`) and **GNU Make** (`mingw32-make` or `make`, for example via [MSYS2](https://www.msys2.org/))
  - **macOS:** Xcode Command Line Tools (`xcode-select --install`) and **CMake** 3.21+
  - **Linux:** `g++`, **CMake** 3.21+, ALSA dev package (e.g. `libasound2-dev` on Debian/Ubuntu)

```bash
git submodule update --init --recursive
```

### VS Code / Cursor

Install extensions:

- **C/C++** (`ms-vscode.cpptools`)
- **CMake Tools** (`ms-vscode.cmake-tools`) — macOS and Linux only

On macOS and Linux, CMake is configured for the `simulation/` folder (see `.vscode/settings.json`). After opening the repo:

1. **CMake: Select Configure Preset** → *Simulation (Release)*
2. **CMake: Configure**, then **CMake: Build** (or status bar *Build*)
3. Run the `simulation` task (**Terminal → Run Task…**) to build and launch audio.

On Windows, the `simulation` task runs `simulation\run_win.bat`, which builds with GNU Make. CMake is not used.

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

**Manual build**

macOS / Linux, from `simulation/`:

```bash
cmake --preset sim-release
cmake --build build
./build/daisybasic_sim
```

Windows, from `simulation/` (MinGW):

```cmd
mingw32-make -j
build\daisybasic_sim.exe
```

Build output goes in `simulation/build/` (gitignored). On macOS and Linux, debug builds use preset `sim-debug` and output in `simulation/build-debug/`.
