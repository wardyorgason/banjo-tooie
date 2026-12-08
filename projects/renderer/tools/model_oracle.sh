#!/bin/bash
# Model oracle (DEC-113): render one model through GLideN64's native replay
# (side A) and through bt_replay (side B), then compare them by numbers.
#
#   bash tools/model_oracle.sh [id ...]
#   bash tools/model_oracle.sh --set ward [id ...]
#
# With no ids it runs the named set (the models DEC-113 is about) plus the 24
# pinned controls in CONTROLS (the gate: ok=34). The controls used to be picked
# from the ids bt_view can list at run time; DEC-131 pins them so the gate's
# model set cannot drift (see CONTROLS).
#
# --set ward (DEC-131) runs Ward's problem list from DEC-129 instead, in its own
# root ($ROOT defaults to .../model-oracle-ward) with its own side-A frames
# (frames/modeloracle-ward-<id>), so the gate's table is not touched. It is a
# tracker, not a gate. Note: it compares bt with GLideN64 on bt_view's own
# capture of each model, so a fault that both renderers draw the same way (a
# bad texture or vertex set-up in the capture) shows as ok. Ids after
# --set ward narrow the set. Each id gets
#
#   $ROOT/cap_<id>/          the capture (bt_view --capture)
#   $ROOT/A/<id>.png         side A (run_replay.sh -> frames/<name>/cap_<id>/vi_*.png)
#   $ROOT/B/<id>.png         side B (bt_replay)
#   $ROOT/log/<id>.log       the runs' stdout
#
# then model_oracle_compare.py writes $ROOT/table.txt.
#
# Output goes only under /home/ward/source/bt-bench/tmp/render/t7/a3/model-oracle
# (bt_replay's OUT_BASE is .../t7/a3) and side A's own frames directory. The ROM
# is read, never copied.
set -u
SP="$(cd "$(dirname "$0")/.." && pwd)"
ROM="${ROM:-/home/ward/source/bt-bench/workers/gate/decompressed.us.z64}"
ROOT="${ROOT:-/home/ward/source/bt-bench/tmp/render/t7/a3/model-oracle}"
BT="${BT_VIEW:-$SP/build/native/bt_view}"
REPLAY="${BT_REPLAY:-$SP/build/native/bt_replay}"
RUN_A=/home/ward/source/bt-bench/wasm/native/run_replay.sh
FRAMES=/home/ward/source/bt-bench/tmp/webnm/frames
NAME=modeloracle
PY="${PYTHON:-python3}"

# DEC-129: the models Ward listed as wrong on the web page (1845 is not a
# model id bt_view can list, so it is left out).
WARD_SET="1724 1726 1739 1741 1745 1768 1788 1795 1799
1831 1832 1833 1834 1835 1836 1837 1838 1839 1840 1841 1842 1843 1844 1846 1847
1859 1860 1862 1878 1891 1893 1898 1916 1924 1939 1952 1969 1975"
SET=default
if [ "${1:-}" = "--set" ]; then
    SET="${2:-}"
    shift 2
    case "$SET" in
        ward)
            ROOT="${ROOT_WARD:-/home/ward/source/bt-bench/tmp/render/t7/a3/model-oracle-ward}"
            NAME=modeloracle-ward
            ;;
        *)
            echo "unknown set: $SET (known: ward)" >&2
            exit 2
            ;;
    esac
fi

# The models DEC-113 names: 2163, 2172, 2178 stretched and 2212 missing, with
# 1666, 1686, 1702, 1724, 2170 and 2190 as the brief's other ids.
NAMED="1666 1686 1702 1724 2163 2170 2172 2178 2190 2212"
# DEC-131: the controls are pinned, not picked from the model list at run time.
# They used to be every Nth id of `bt_view --list-models`, which made the gate's
# model set follow whatever order that list happened to have: when the list
# shifted, 1517, 1547, 1549 and 2196 (still in the shared root, B images dated
# 2026-12-07) dropped out of ids.txt and were never re-rendered again, so ok=34
# was really 30 models. A gate whose models change without anyone editing it is
# not a gate. Adding a model here is a deliberate edit; the 24 below are the 20
# the derived rule had been selecting plus those four.
CONTROLS="1500 1517 1547 1549 1569 1632 1697 1755 1819 1887 1946 2006 2068 2126
2185 2196 2245 2304 2361 2420 2542 7451 7510 7569"

mkdir -p "$ROOT"/{A,B,log}

if [ "$#" -gt 0 ]; then
    IDS="$*"
elif [ "$SET" = ward ]; then
    IDS=" $(echo $WARD_SET)"
else
    IDS="$NAMED $CONTROLS"
fi

echo "model oracle: root $ROOT"
echo "model oracle: ids$IDS"

# The id list, so the compare script still has a row for an id that never got
# a capture (bt_view could not load it).
for id in $IDS; do
    echo "$id"
done > "$ROOT/ids.txt"

for id in $IDS; do
    log="$ROOT/log/$id.log"
    : > "$log"
    echo "== $id" >> "$log"
    # Drop this id's previous outputs, so a failed run is not masked by them.
    rm -rf "$ROOT/cap_$id" "$ROOT/A/$id.png" "$ROOT/B/$id.png"
    rm -rf "$FRAMES/$NAME-$id"

    # The capture. bt_view also draws the model itself (its own 320x240 view),
    # which the log keeps for reference; that draw is not compared.
    nice -n 19 "$BT" "$ROM" "$id" "$ROOT/view" --capture "$ROOT" >> "$log" 2>&1
    if [ ! -f "$ROOT/cap_$id/events.bin" ]; then
        echo "capture failed" >> "$log"
        echo "$id: no capture"
        continue
    fi

    # Side B: bt_replay reads the capture directly.
    nice -n 19 "$REPLAY" "$ROOT/cap_$id" "$ROOT/B/$id.png" 320x240 >> "$log" 2>&1
    echo "-- side B" >> "$log"

    # Side A: GLideN64's native replay through the docker wrapper. CAPDIR is
    # exported: run_replay.sh reads it in the container, and it replays every
    # cap_* it finds, so hand it a directory holding only this id's capture.
    one="$ROOT/side-a/$id"
    rm -rf "$one"
    mkdir -p "$one"
    ln -s "$ROOT/cap_$id" "$one/cap_$id"
    export CAPDIR="$one"
    nice -n 19 bash "$RUN_A" "$NAME-$id" >> "$log" 2>&1
    echo "-- side A" >> "$log"

    src="$FRAMES/$NAME-$id/cap_$id"
    if [ -d "$src" ]; then
        first=$(ls "$src"/vi_*.png 2>/dev/null | head -1)
        if [ -n "$first" ]; then
            cp "$first" "$ROOT/A/$id.png"
        fi
    fi
    echo "$id: done"
done

ROOT="$ROOT" "$PY" "$SP/tools/model_oracle_compare.py"
