# A6 renderer oracle

`a6_run.sh` replays the matching captures with GLideN64 native replay and this worktree's `bt_replay`, then runs `compare.py` to write per-capture RGB mean absolute difference, pixels differing by more than 16, and coverage mismatch statistics for cropped and stretched variants.

Run from WSL with `bash tools/a6/a6_run.sh` from the repository root. Set `BT_REPLAY=$PWD/build/native/bt_replay` to measure this worktree's build. Side A is replayed only for the captures whose side-A folder holds no `vi_*.png` yet, so the existing frames are reused. `CAPSET=<dir under tmp/webnm/frames>` selects another capture set (default `cull/matching`; `play` is the DEC-99 gameplay set, writing to `frames/a6gl-play` and `tmp/render/t7/a3/a6-play`). Capture, replay, and output paths are constants near the top of the scripts and may need adjusting on another machine. Side A's VI rectangle is cropped and BOX-resized to 304x228; side B is compared both as a native 304x228 crop and resized from 320x240 to 304x228.

## Capture sets

| CAPSET | Captures | Side-A frames | Side B and table |
| --- | --- | --- | --- |
| `cull/matching` | 17 matching captures (DEC-85) | `frames/a6gl` | `tmp/render/t7/a3/a6` |
| `play` | 12 gameplay captures (DEC-99) | `frames/a6gl-play` | `tmp/render/t7/a3/a6-play` |
| `ward` | Ward's F9 captures from the web page (DEC-131) | `frames/a6gl-ward` | `tmp/render/t7/a3/a6-ward` |

The `ward` set (`frames/ward/`) holds symlinks to every `cap_*` in the webcap sessions `20261207-181423-nr01`, `20261208-071154-w10a` and `20261208-071238-popt` (under `tmp/webcap/`). To add a new F9 capture, add a symlink to it in `frames/ward/` and run `CAPSET=ward bash tools/a6/a6_run.sh`; side A is replayed only for the new capture.

## Region scores (DEC-131)

A whole-frame mean hides a small wrong region. The last four columns of the table give, for the Bcrop and the Bsrc alignment:

- `worst32`: the highest mean absolute difference of any 32x32 tile (tiles step by 16 px), with the tile's top-left corner.
- `band170`: the mean absolute difference of rows 170 to 227, where the title and file-select text is.

Text needs the two sides aligned to the pixel. Bcrop is a few pixels off, so read the Bsrc region scores. When a capture's Bsrc mean is far above its Bcrop mean, its VI source rect is wrong and its Bsrc scores do not mean anything. That happened for `cap_255` and `cap_1765` of the `ward` set: those captures alternate two colour images, and the source rect was taken from the last-written one, whose VI origin falls in its bottom row (Bsrc mean about 128 against Bcrop 5 and 16). `capture_color_image` now keeps only candidates whose VI origin lands on a row of the buffer, which gives both the same `(4, 1, 301, 227)` rect as the rest of the set.

The earlier columns keep their position and meaning, so old tables stay comparable.

## All checks

`bash tools/check_all.sh` runs ctest, the model oracle (the 34-model gate and the `--set ward` list), the `bt_view all` gate and A6 (`cull/matching`, `play`, `ward`), and prints one summary line for each. Its exit status is the number of gated checks that failed.
