#!/bin/bash
# Build the Banjo-Tooie web port from this repository.
#
#   bash scripts/build.sh [variant] [build-dir]
#
# It configures harness/CMakeLists.txt with emcmake and builds the targets
# bt (Node) and bt_web (browser).  The parts that stay outside the repository
# are variables with today's paths as defaults:
#
#   WASM_DIR        the wasm workspace: runtime, variants, gfx, rsp, emsdk
#   VARIANT_DIR     the generated code of one variant (RecompiledFuncs, bt_config.h)
#   GFX_DIR         the third-party GLideN64 tree, libretro-common, libgliden64.a
#   RSP_DIR         the generated RSP audio microcode C
#   RUNTIME_DIR     N64ModernRuntime and N64Recomp (third-party)
#   RUNTIME_BUILD   the build of the runtime libraries
#   EMCC            the emcc of emsdk (default: emcc on PATH)
#
# Example: nm variant into /home/ward/source/bt-bench/wasm/build-a0
#
#   bash scripts/build.sh nm /home/ward/source/bt-bench/wasm/build-a0
set -euo pipefail

PORT_DIR=$(cd "$(dirname "$0")/.." && pwd)

WASM_DIR=${WASM_DIR:-/home/ward/source/bt-bench/wasm}
BT_VARIANT=${1:-nm}
BUILD_DIR=${2:-/home/ward/source/bt-bench/wasm/build-a0}
VARIANT_DIR=${VARIANT_DIR:-$WASM_DIR/variants/$BT_VARIANT}
GFX_DIR=${GFX_DIR:-$WASM_DIR/gfx}
RSP_DIR=${RSP_DIR:-$WASM_DIR/rsp}
RUNTIME_DIR=${RUNTIME_DIR:-$WASM_DIR/runtime}
RUNTIME_BUILD=${RUNTIME_BUILD:-$WASM_DIR/runtime-build}
EMCC=${EMCC:-$WASM_DIR/emsdk/upstream/emscripten/emcc}

for need in "$VARIANT_DIR/bt_config.h" "$VARIANT_DIR/RecompiledFuncs" \
            "$GFX_DIR/build/libgliden64.a" "$RSP_DIR/n_aspMain.cpp" \
            "$RUNTIME_BUILD/librecomp/liblibrecomp.a"; do
    if [ ! -e "$need" ]; then
        echo "missing outside part: $need" >&2
        exit 1
    fi
done

export EM_CONFIG=${EM_CONFIG:-$WASM_DIR/emsdk/.emscripten}
export PATH="$(dirname "$EMCC"):$PATH"
command -v emcmake >/dev/null || { echo "emcmake not on PATH; set EMCC" >&2; exit 1; }

JOBS=${JOBS:-$(nproc)}
mkdir -p "$BUILD_DIR"

emcmake cmake -S "$PORT_DIR/harness" -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE:-Release}" \
    -DBT_VARIANT="$BT_VARIANT" \
    -DBT_WASM_DIR="$WASM_DIR" \
    -DBT_VARIANT_DIR="$VARIANT_DIR" \
    -DBT_GFX_DIR="$GFX_DIR" \
    -DBT_RSP_DIR="$RSP_DIR" \
    -DBT_RUNTIME_DIR="$RUNTIME_DIR" \
    -DBT_RUNTIME_BUILD="$RUNTIME_BUILD" \
    -DBT_RECOMP_OPT="${BT_RECOMP_OPT:--O2}"

cmake --build "$BUILD_DIR" --target bt_web -j "$JOBS"
cmake --build "$BUILD_DIR" --target bt -j "$JOBS"

ls -la "$BUILD_DIR/bt_web.wasm" "$BUILD_DIR/bt_web.js" "$BUILD_DIR/bt.wasm" "$BUILD_DIR/bt.js"
