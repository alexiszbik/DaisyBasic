#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"
EXE="${BUILD_DIR}/daisybasic_sim"

if [[ ! -f "${SCRIPT_DIR}/rtaudio/RtAudio.cpp" ]]; then
  echo "RtAudio submodule missing. From repo root run:"
  echo "  git submodule update --init simulation/rtaudio"
  exit 1
fi

cmake --preset sim-release -S "${SCRIPT_DIR}"
cmake --build "${BUILD_DIR}" -j"$(sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || echo 4)"
exec "${EXE}"