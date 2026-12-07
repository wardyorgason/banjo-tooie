#!/bin/bash
# A6 A/B oracle (DEC-85): run GLideN64's native replay (side A) and bt_replay
# (side B) on the matching captures, then compare with compare.py.
#
# Run from WSL from the repository root: bash tools/a6/a6_run.sh
# DEC-99: CAPSET selects the capture set under tmp/webnm/frames
# (default cull/matching; play = the gameplay captures).  Each set gets its own
# side-A frames, side-B PNGs and table.
set -u
SP="$(cd "$(dirname "$0")" && pwd)"
# Side B defaults to the bt-render-main worktree's bt_replay: that is the build
# the recorded 17.61 table was measured with (DEC-99).  Point BT_REPLAY at
# another worktree's build/native/bt_replay to compare it instead (e.g. the
# bt-render-vp worktree DEC-85 used, whose branch has since moved on).
BT="${BT_REPLAY:-/mnt/c/Users/wardy/source/banjo-tooie-wt/bt-render-main/build/native/bt_replay}"
FRAMES=/home/ward/source/bt-bench/tmp/webnm/frames
CAPSET="${CAPSET:-cull/matching}"
CAPROOT="$FRAMES/$CAPSET"
if [ "$CAPSET" = "cull/matching" ]; then
  # DEC-85 paths: unchanged for the default set.
  ADIR="$FRAMES/a6gl"
  BDIR=/home/ward/source/bt-bench/tmp/render/t7/a3/a6
  NAME=a6gl
else
  SETTAG="$(echo "$CAPSET" | tr '/' '-')"
  ADIR="$FRAMES/a6gl-$SETTAG"
  BDIR=/home/ward/source/bt-bench/tmp/render/t7/a3/a6-$SETTAG
  NAME="a6gl-$SETTAG"
fi
REPLAY=/home/ward/source/bt-bench/wasm/native/run_replay.sh
LOG="$BDIR/a6_run.log"
TABLE="$BDIR/table.txt"

# How many captures this set has.
NCAPS=$(ls -d "$CAPROOT"/cap_* 2>/dev/null | wc -l)
if [ "$NCAPS" -eq 0 ]; then
  echo "no captures in $CAPROOT" >&2
  exit 1
fi

# Side A is expensive; reuse its captures when all are already present.
if [ "$(find "$ADIR" -path '*/vi_*.png' -type f 2>/dev/null | wc -l)" -ge 1 ] &&
   [ "$(ls -d "$ADIR"/cap_* 2>/dev/null | wc -l)" -ge "$NCAPS" ]; then
  SKIP_SIDE_A=1
else
  SKIP_SIDE_A=0
fi

mkdir -p "$BDIR"
: > "$LOG"

echo "== capture set: $CAPSET ($NCAPS captures), side-A frames $ADIR, side B $BDIR ==" | tee -a "$LOG"
echo "== side A: GLideN64 native replay (run_replay.sh -> docker bt-gl-native, nice -n 19, --cpus=6) ==" | tee -a "$LOG"
# run_replay.sh wraps itself in `nice -n 19 docker run --rm --cpus=6` with the
# bt-gl-native image and writes PNGs to $ADIR/cap_*/vi_*.png.
if [ "$SKIP_SIDE_A" -eq 1 ]; then
  rcA=0
  echo "side A reused: frames=$(find "$ADIR" -path '*/vi_*.png' -type f | wc -l)" | tee -a "$LOG"
else
  CAPDIR="$CAPROOT" bash "$REPLAY" "$NAME" >>"$LOG" 2>&1
  rcA=$?
  echo "side A exit=$rcA, frames=$(ls "$ADIR"/cap_*/vi_*.png 2>/dev/null | wc -l)" | tee -a "$LOG"
fi

echo "== side B: bt_replay ==" | tee -a "$LOG"
for c in "$CAPROOT"/cap_*; do
  b=$(basename "$c")
  "$BT" "$c" "$BDIR/$b.png" >>"$LOG" 2>&1
  echo "bt_replay $b exit=$?" >>"$LOG"
done

echo "== compare ==" | tee -a "$LOG"
CAPSET="$CAPSET" CAPROOT="$CAPROOT" ADIR="$ADIR" BDIR="$BDIR" TABLE="$TABLE" \
  python3 "$SP/compare.py" 2>&1 | tee -a "$LOG"
echo "done rc=$?" | tee -a "$LOG"
