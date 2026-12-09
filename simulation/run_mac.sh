#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ ! -f "${SCRIPT_DIR}/rtaudio/RtAudio.cpp" ]]; then
  echo "RtAudio submodule missing. From repo root run:"
  echo "  git submodule update --init simulation/rtaudio"
  exit 1
fi

make -C "${SCRIPT_DIR}" -j"$(sysctl -n hw.ncpu 2>/dev/null || echo 4)"
exec "${SCRIPT_DIR}/build/daisybasic_sim"