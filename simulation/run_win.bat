@echo off
setlocal EnableExtensions

set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

if not exist "rtaudio\RtAudio.cpp" (
  echo RtAudio submodule missing. From repo root run:
  echo   git submodule update --init simulation/rtaudio
  exit /b 1
)

where mingw32-make >nul 2>&1 && set "MAKE=mingw32-make" || set "MAKE=make"
%MAKE% -j
if errorlevel 1 exit /b 1

if exist "build\daisybasic_sim.exe" (
  "build\daisybasic_sim.exe"
) else (
  echo Build failed: build\daisybasic_sim.exe not found.
  exit /b 1
)

endlocal
