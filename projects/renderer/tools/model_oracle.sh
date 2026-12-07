#!/bin/bash
# Model oracle (DEC-113): render one model through GLideN64's native replay
# (side A) and through bt_replay (side B), then compare them by numbers.
#
#   bash tools/model_oracle.sh [id ...]
#
# With no ids it runs the named set (the models DEC-113 is about) plus 20
# controls taken evenly from the ids bt_view can list. Each id gets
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

# The models DEC-113 names: 2163, 2172, 2178 stretched and 2212 missing, with
# 1666, 1686, 1702, 1724, 2170 and 2190 as the brief's other ids.
NAMED="1666 1686 1702 1724 2163 2170 2172 2178 2190 2212"
NCONTROLS=20

mkdir -p "$ROOT"/{A,B,log}

if [ "$#" -gt 0 ]; then
    IDS="$*"
else
    # 20 controls, evenly spaced through the id list, skipping the named set.
    MAP=$(mktemp)
    "$BT" "$ROM" --list-models x 2>/dev/null > "$MAP"
    N=$(wc -l < "$MAP")
    CTRL=""
    NCTRL=0
    if [ "$N" -gt 0 ]; then
        STEP=$(( N / NCONTROLS ))
        [ "$STEP" -lt 1 ] && STEP=1
        i=0
        while read -r id; do
            [ "$NCTRL" -ge "$NCONTROLS" ] && break
            if [ $(( i % STEP )) -eq 0 ]; then
                case " $NAMED " in
                    *" $id "*) ;;
                    *) CTRL="$CTRL $id"; NCTRL=$(( NCTRL + 1 )) ;;
                esac
            fi
            i=$(( i + 1 ))
        done < "$MAP"
    fi
    rm -f "$MAP"
    IDS="$NAMED$CTRL"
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

"$PY" "$SP/tools/model_oracle_compare.py"
