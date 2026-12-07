# A6 renderer oracle

`a6_run.sh` replays the matching captures with GLideN64 native replay and this worktree's `bt_replay`, then runs `compare.py` to write per-capture RGB mean absolute difference, pixels differing by more than 16, and coverage mismatch statistics for cropped and stretched variants.

Run from WSL with `bash tools/a6/a6_run.sh` from the repository root. It reuses the 17 existing side-A PNGs when present. Capture, replay, and output paths are constants near the top of the scripts and may need adjusting on another machine. Side A's VI rectangle is cropped and BOX-resized to 304x228; side B is compared both as a native 304x228 crop and resized from 320x240 to 304x228.
