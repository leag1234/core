#!/usr/bin/env bash
# Build the PDF viewer engine (drawingfile.js / drawingfile_native.js / drawingfile.wasm)
# with CMake inside the Emscripten image used for the x2t WebAssembly build.
#
# usage: build-docker.sh WORK_DIR [IMAGE]
#   Output: WORK_DIR/build/dist/engine/
# WORK_DIR also holds the third-party sources fetched by Common/3dParty (OpenSSL, ICU) and caches.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CORE="$(cd "$HERE/../../../.." && pwd)"
WORK="$(mkdir -p "${1:?work dir}" && cd "$1" && pwd)"
IMAGE="${2:-eo-wasm-emsdk:5.0.4}"
mkdir -p "$WORK"/{home,em-cache,ccache,build,third_party}
docker run --rm -u "$(id -u):$(id -g)" -e HOME=/w/home -e EM_CACHE=/w/em-cache -e CCACHE_DIR=/w/ccache \
  -v "$WORK:/w" -v "$CORE:/core:ro" -w /w "$IMAGE" bash -euo pipefail -c '
    emcmake cmake -S /core/DesktopEditor/graphics/pro/js -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
      -DEO_CORE_OUTPUT_DIR=/w/build/dist -DEO_CORE_3RD_PARTY_DIR=/w/third_party \
      -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
    cmake --build build -j"$(nproc)"'
