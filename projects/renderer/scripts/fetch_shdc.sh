#!/usr/bin/env bash
# Download the sokol-shdc Linux binary into tools/bin/ (gitignored).
# Usage: scripts/fetch_shdc.sh
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DEST="$ROOT/tools/bin"
URL="https://raw.githubusercontent.com/floooh/sokol-tools-bin/master/bin/linux/sokol-shdc"
OUT="$DEST/sokol-shdc"

mkdir -p "$DEST"
if [ -x "$OUT" ]; then
    echo "sokol-shdc already present at $OUT"
    exit 0
fi
echo "Downloading $URL"
if ! curl -fsSL --retry 3 -o "$OUT.part" "$URL"; then
    echo "error: download failed: $URL" >&2
    echo "error: fall back to writing shaders by hand (see RENDERER-PHASE0.md risk 2)" >&2
    rm -f "$OUT.part"
    exit 1
fi
mv "$OUT.part" "$OUT"
chmod +x "$OUT"
if ! "$OUT" --help >/dev/null 2>&1; then
    echo "error: $OUT is not runnable" >&2
    exit 1
fi
echo "sokol-shdc ready at $OUT"
"$OUT" --version 2>/dev/null || true
