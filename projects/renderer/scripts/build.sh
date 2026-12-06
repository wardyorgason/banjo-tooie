#!/usr/bin/env bash
# Build the bt-render project.
# Usage: scripts/build.sh native|web [Debug|Release]
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TARGET="${1:-}"
CONFIG="${2:-Debug}"

case "$TARGET" in
    native|web) ;;
    *)
        echo "usage: $0 native|web [Debug|Release]" >&2
        exit 2
        ;;
esac

if [ ! -x "$ROOT/tools/bin/sokol-shdc" ]; then
    echo "sokol-shdc is missing; running scripts/fetch_shdc.sh"
    bash "$ROOT/scripts/fetch_shdc.sh"
fi

BUILD_DIR="$ROOT/build/$TARGET"

if [ "$TARGET" = "native" ]; then
    cmake -S "$ROOT" -B "$BUILD_DIR" \
        -DCMAKE_BUILD_TYPE="$CONFIG"
    cmake --build "$BUILD_DIR" --parallel
else
    # shellcheck disable=SC1091
    source /home/ward/source/bt-bench/wasm/emsdk/emsdk_env.sh >/dev/null 2>&1
    emcmake cmake -S "$ROOT" -B "$BUILD_DIR" \
        -DCMAKE_BUILD_TYPE="$CONFIG"
    cmake --build "$BUILD_DIR" --parallel
fi

echo "build.sh: $TARGET build finished in $BUILD_DIR"
