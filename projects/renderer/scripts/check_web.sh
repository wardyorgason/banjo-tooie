#!/usr/bin/env bash
# Criterion 4 check: start serve.py, curl the page, .js and .wasm, check the
# status code and the COOP/COEP headers, then stop the server.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PORT=8099
LOG="$ROOT/build/serve-test.log"

mkdir -p "$ROOT/build"
python3 "$ROOT/scripts/serve.py" --port "$PORT" >"$LOG" 2>&1 &
SRV=$!
trap 'kill "$SRV" 2>/dev/null; wait "$SRV" 2>/dev/null' EXIT

# Wait for the server to listen (poll, max ~5s).
for i in $(seq 1 50); do
    if curl -s -o /dev/null "http://127.0.0.1:$PORT/web/smoke.html"; then
        break
    fi
    sleep 0.1
done

fail=0
check() {
    local path="$1"
    echo "=== $path"
    local hdr body
    hdr=$(curl -s -D - -o /dev/null "http://127.0.0.1:$PORT$path")
    echo "$hdr" | tr -d '\r' | grep -E '^(HTTP/|Cross-Origin-Opener-Policy|Cross-Origin-Embedder-Policy)' || true
    local code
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

check /web/smoke.html
check /build/web/bt_smoke.js
check /build/web/bt_smoke.wasm

# A body sanity check on the wasm magic ("\0asm").
magic=$(curl -s "http://127.0.0.1:$PORT/build/web/bt_smoke.wasm" | head -c 4 | od -An -tx1 | tr -d ' \n')
echo "wasm magic bytes: $magic"
if [ "$magic" != "0061736d" ]; then
    echo "FAIL: wasm magic is not 00 61 73 6d"
    fail=1
fi

echo
if [ "$fail" -eq 0 ]; then
    echo "RESULT: PASS (all 200 with COOP/COEP)"
else
    echo "RESULT: FAIL"
fi
exit "$fail"
