#!/usr/bin/env bash
# Criterion 7 check: start serve.py with --rom, curl the viewer page, its .js
# and .wasm and /rom, check 200 and COOP/COEP, then check a path outside the
# served folders gives 404.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PORT=8093
ROM="${1:-/home/ward/source/bt-bench/workers/gate/decompressed.us.z64}"
LOG="$ROOT/build/serve-viewer.log"

mkdir -p "$ROOT/build"
python3 "$ROOT/scripts/serve.py" --port "$PORT" --rom "$ROM" >"$LOG" 2>&1 &
SRV=$!
trap 'kill "$SRV" 2>/dev/null; wait "$SRV" 2>/dev/null' EXIT

for i in $(seq 1 50); do
    if curl -s -o /dev/null "http://127.0.0.1:$PORT/web/viewer.html"; then
        break
    fi
    sleep 0.1
done

fail=0
check() {
    local path="$1"
    echo "=== $path"
    local hdr code
    hdr=$(curl -s -D - -o /dev/null "http://127.0.0.1:$PORT$path")
    echo "$hdr" | tr -d '\r' | grep -E '^(HTTP/|Cross-Origin-Opener-Policy|Cross-Origin-Embedder-Policy|Content-Length)' || true
    code=$(echo "$hdr" | tr -d '\r' | awk 'NR==1{print $2}')
    if [ "$code" != "200" ]; then
        echo "FAIL: status $code for $path"
        fail=1
    fi
    if ! echo "$hdr" | tr -d '\r' | grep -qi '^Cross-Origin-Opener-Policy: same-origin'; then
        echo "FAIL: missing COOP for $path"
        fail=1
    fi
    if ! echo "$hdr" | tr -d '\r' | grep -qi '^Cross-Origin-Embedder-Policy: require-corp'; then
        echo "FAIL: missing COEP for $path"
        fail=1
    fi
}

check /web/viewer.html
check /build/web/bt_viewer.js
check /build/web/bt_viewer.wasm
check /rom

magic=$(curl -s "http://127.0.0.1:$PORT/build/web/bt_viewer.wasm" | head -c 4 | od -An -tx1 | tr -d ' \n')
echo "wasm magic bytes: $magic"
if [ "$magic" != "0061736d" ]; then
    echo "FAIL: wasm magic is not 00 61 73 6d"
    fail=1
fi

romlen=$(curl -s -o /dev/null -w '%{size_download}' "http://127.0.0.1:$PORT/rom")
echo "/rom bytes: $romlen"
if [ "$romlen" != "$(stat -c %s "$ROM")" ]; then
    echo "FAIL: /rom size does not match the ROM file"
    fail=1
fi

echo "=== /etc/passwd (must be 404)"
code=$(curl -s -o /dev/null -w '%{http_code}' "http://127.0.0.1:$PORT/etc/passwd")
echo "status $code"
if [ "$code" != "404" ]; then
    echo "FAIL: a path outside the served folders was reachable"
    fail=1
fi
echo "=== /../../etc/passwd (must be 404)"
code=$(curl -s -o /dev/null -w '%{http_code}' --path-as-is "http://127.0.0.1:$PORT/../../etc/passwd")
echo "status $code"
if [ "$code" != "404" ]; then
    echo "FAIL: a path traversal was reachable"
    fail=1
fi

echo
if [ "$fail" -eq 0 ]; then
    echo "RESULT: PASS (all 200 with COOP/COEP, outside path 404)"
else
    echo "RESULT: FAIL"
fi
exit "$fail"
