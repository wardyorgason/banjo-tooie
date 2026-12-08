#!/bin/bash
# A6 A/B oracle (DEC-85): run GLideN64's native replay (side A) and bt_replay
# (side B) on the matching captures, then compare with compare.py.
#
# Run from WSL from the repository root: bash tools/a6/a6_run.sh
# DEC-99: CAPSET selects the capture set under tmp/webnm/frames
# (default cull/matching; play = the gameplay captures; DEC-131: ward = Ward's
# own F9 captures from the web page).  Each set gets its own side-A frames,
# side-B PNGs and table.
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

# Side A is expensive; reuse its frames per capture (DEC-131: a capture whose
# $ADIR/cap_* already holds vi_*.png is not replayed again, so adding one
# capture to a set replays only that one).
MISSING=""
for c in "$CAPROOT"/cap_*; do
  b=$(basename "$c")
  if ! ls "$ADIR/$b"/vi_*.png >/dev/null 2>&1; then
    MISSING="$MISSING $b"
  fi
done
if [ -z "$MISSING" ]; then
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
  # run_replay.sh replays every cap_* in CAPDIR, so hand it a directory
  # holding only the captures side A lacks.
  ONLY="$BDIR/side-a-missing"
  rm -rf "$ONLY"
  mkdir -p "$ONLY"
  for b in $MISSING; do
    ln -s "$(readlink -f "$CAPROOT/$b")" "$ONLY/$b"
  done
  echo "side A replays:$MISSING" | tee -a "$LOG"
  CAPDIR="$ONLY" bash "$REPLAY" "$NAME" >>"$LOG" 2>&1
  rcA=$?
  rm -rf "$ONLY"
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
