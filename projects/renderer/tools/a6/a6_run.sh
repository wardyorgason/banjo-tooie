#!/bin/bash
# A6 A/B oracle (DEC-85): run GLideN64's native replay (side A) and bt_replay
# (side B) on the 17 matching captures, then compare with compare.py.
#
# Run from WSL from the repository root: bash tools/a6/a6_run.sh
set -u
SP="$(cd "$(dirname "$0")" && pwd)"
# Side B defaults to the bt-render-vp worktree; point BT_REPLAY at another
# worktree's build/native/bt_replay to compare it instead (DEC-85: this
# worktree's vtx-matrix branch).
BT="${BT_REPLAY:-/mnt/c/Users/wardy/source/banjo-tooie-wt/bt-render-vp/build/native/bt_replay}"
CAPROOT=/home/ward/source/bt-bench/tmp/webnm/frames/cull/matching
ADIR=/home/ward/source/bt-bench/tmp/webnm/frames/a6gl
BDIR=/home/ward/source/bt-bench/tmp/render/t7/a3/a6
REPLAY=/home/ward/source/bt-bench/wasm/native/run_replay.sh
LOG="$BDIR/a6_run.log"
TABLE="$BDIR/table.txt"

# Side A is expensive; reuse its 17 captures when all are already present.
if [ "$(find "$ADIR" -path '*/vi_*.png' -type f 2>/dev/null | wc -l)" -ge 17 ]; then
  SKIP_SIDE_A=1
else
  SKIP_SIDE_A=0
fi

mkdir -p "$BDIR"
: > "$LOG"

echo "== side A: GLideN64 native replay (run_replay.sh -> docker bt-gl-native, nice -n 19, --cpus=6) ==" | tee -a "$LOG"
# run_replay.sh wraps itself in `nice -n 19 docker run --rm --cpus=6` with the
# bt-gl-native image and writes PNGs to $ADIR/cap_*/vi_*.png.
if [ "$SKIP_SIDE_A" -eq 1 ]; then
  rcA=0
  echo "side A reused: frames=$(find "$ADIR" -path '*/vi_*.png' -type f | wc -l)" | tee -a "$LOG"
else
  CAPDIR="$CAPROOT" bash "$REPLAY" a6gl >>"$LOG" 2>&1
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
python3 "$SP/compare.py" 2>&1 | tee -a "$LOG"
echo "done rc=$?" | tee -a "$LOG"