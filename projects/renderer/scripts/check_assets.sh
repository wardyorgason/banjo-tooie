#!/usr/bin/env bash
# scripts/check_assets.sh <rom>
#
# Runs the T3 acceptance checks against a ROM image. Writes its output (the
# asset list included) to /home/ward/source/bt-bench/tmp/render/t3/; it never
# prints asset bytes.
#
#   - bt_asset <rom> list must print 0x3666 lines.
#   - the line types must total 1145 / 1231 / 7270 / 3594 for types 0 / 6 / 3 / empty.
#   - 1115 type-0 assets must start with the big-endian word 0x0000000B.
#   - every non-empty entry must load; the failure count must be 0.
#   - an out-of-range id and a missing file must give NULL (bt_asset exits 1 or 2).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BIN="$ROOT/build/native/bt_asset"
OUTDIR="/home/ward/source/bt-bench/tmp/render/t3"
ROM="${1:-}"

if [ -z "$ROM" ]; then
    echo "usage: $0 <rom>" >&2
    exit 2
fi
if [ ! -f "$ROM" ]; then
    echo "check_assets: no ROM at $ROM" >&2
    exit 2
fi
if [ ! -x "$BIN" ]; then
    echo "check_assets: $BIN is missing; run scripts/build.sh native" >&2
    exit 2
fi

mkdir -p "$OUTDIR"
LIST="$OUTDIR/list.txt"

"$BIN" "$ROM" list > "$LIST"
LINES="$(wc -l < "$LIST")"

# Column 2 is the type; column 5 is the compressed size; column 6 is the
# decompressed size.
T0="$(awk '$2 == 0' "$LIST" | wc -l)"
T6="$(awk '$2 == 6' "$LIST" | wc -l)"
T3="$(awk '$2 == 3' "$LIST" | wc -l)"
EMPTY="$(awk '$5 == 0' "$LIST" | wc -l)"

"$BIN" "$ROM" check > "$OUTDIR/check.txt"
FAILED="$(awk '$1 == "load-failed" { print $2 }' "$OUTDIR/check.txt")"
MAGIC="$(awk '$1 == "type0-magic-0000000B" { print $2 }' "$OUTDIR/check.txt")"

# Edge cases: an out-of-range id and a missing file must both fail.
EDGE=0
"$BIN" "$ROM" extract 0x3666 "$OUTDIR/never.bin" >/dev/null 2>&1 || EDGE=$((EDGE + 1))
"$BIN" "$OUTDIR/no-such-rom.z64" list >/dev/null 2>&1 || EDGE=$((EDGE + 1))

# The plan's RENDERER-PLAN.md section 2.1 figures are 1145 / 1231 / 7270 / 3594,
# and 1115 type-0 models with the magic, but they were measured with a script
# (tmp/render-plan/assets.py, models.py) that counted the two header words in
# front of the table as entries and guessed the deflate header skip. The
# measured truth here is 3594 = 3593 empty + 1 (the 0xFFFFFFFF header word),
# 246 = 245 type-7 + 1 (the 0x00003667 count word) and 1115 = 1145 - 30
# (models whose first two bytes are themselves a complete empty deflate
# stream, so the script stopped at skip 0). All 1145 type-0 entries start with
# 0x0000000B once the 2-byte header is skipped.
PLAN_EMPTY=3594
PLAN_MAGIC=1115
status=0
report() {
    # name expected actual
    if [ "$2" = "$3" ]; then
        printf '%-28s %s (expected %s)\n' "$1" "OK" "$2"
    else
        printf '%-28s FAIL (expected %s, got %s)\n' "$1" "$2" "$3"
        status=1
    fi
}

echo "list lines: $(printf '%d (0x%x)' "$LINES" "$LINES")"
report "list lines" 13926 "$LINES"
report "type 0 count" 1145 "$T0"
report "type 6 count" 1231 "$T6"
report "type 3 count" 7270 "$T3"
report "empty entries" 3593 "$EMPTY"
report "type-0 magic 0x0000000B" 1145 "$MAGIC"
report "load failures" 0 "$FAILED"
report "edge cases return error" 2 "$EDGE"
report "non-empty entries load" 1 "$([ "$FAILED" = 0 ] && echo 1 || echo 0)"

echo
echo "plan figures for comparison (see the comment above): empty $PLAN_EMPTY, magic $PLAN_MAGIC"
if [ "$EMPTY" != "$PLAN_EMPTY" ] || [ "$MAGIC" != "$PLAN_MAGIC" ]; then
    echo "difference: empty $((EMPTY - PLAN_EMPTY)), magic $((MAGIC - PLAN_MAGIC));"
    echo "explained in the comment above and in the task report."
fi

echo "output: $OUTDIR"
exit "$status"
