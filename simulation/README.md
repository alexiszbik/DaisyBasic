# DaisyBasic desktop simulation

Terminal app that runs the same `DSP` class as the Daisy firmware, using [RtAudio](https://github.com/thestk/rtaudio) for playback on macOS and Windows.

## Prerequisites

- A C++17 compiler (Xcode Clang on macOS, Visual Studio or MinGW on Windows)
- **GNU Make** (`make` on macOS/Linux; [MSYS2](https://www.msys2.org/) / MinGW `mingw32-make` on Windows)
- Git submodules: `DaisySP` (repo root) and `simulation/rtaudio`

```bash
git submodule update --init --recursive
```

## Run

**VS Code / Cursor** (repo root): **Terminal → Run Task…** → `simulation`, or command palette **Tasks: Run Task** → `simulation`.

**macOS**

```bash
chmod +x simulation/run_mac.sh
./simulation/run_mac.sh
```

**Windows**

```cmd
simulation\run_win.bat
```

**Manual build** (from `simulation/`):

```bash
make -j
./build/daisybasic_sim          # macOS / Linux
build\daisybasic_sim.exe        # Windows
```

Build artifacts go in `simulation/build/` (gitignored).