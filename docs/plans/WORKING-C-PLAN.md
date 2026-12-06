# Working-C plan

The owner, 2026-12-03: "Switch to working C + boot test".

## Goal

Build a ROM from the C that boots.

- Build with -DNONMATCHING, so that the build uses the `#else` bodies.
- A byte match is optional.

## Findings

The source of the findings: investigation 9702ac8d, the WSL copy `bt-bench/workers/shift`, the log `build_nm.log`.

- 1072 of 1108 .c files compile with -DNONMATCHING. 36 fail (prototype clashes, undeclared locals, struct types).
- The link/overlay/compress pipeline gets the sizes and the addresses from the ELF.
- `rom_compressor` built a ROM from a changed ELF.
- The linker script ends with `/DISCARD/ { *(*); }`. The linker discards new globals (.bss/.data). The result is a link error.
- Hard-coded VRAM arithmetic:
  - `src/core1/1E29B60.c:72` `0xFFF21DD0` (the original core2 end);
  - `include/buffers.h` COMPRESSION_BUFFER.
- Overlay sections must be multiples of 0x10 and <= 0xFFFF.
- The CRC byte counts come from `assets/build_data.bin` (original).
- Nothing patches `overlay_table_compressed_ROM_START`.

## Tools

`bt-nmcheck.sh <worker> src/a.c ...` compiles files with -DNONMATCHING into `build/nm`.

## Steps

1. Fix the 36 failing files.
   - nmfix1 (17) and nmfix2 (16) are running.
   - 3 files are left, because live units hold them: `src/overlays/ch/tiptup.c`, `src/overlays/ch/newfreezy.c`, `src/core2/1EE4270.c`.
   - `units/nmfix1.json` and `units/nmfix2.json` reserve their files from `next_units.py`.
   - Merge `bench/nmfix*` by hand (not with `recycle.sh`).
2. Emulator: a headless boot test in Docker (run a904adeb).
   - The work folder is `bt-bench/emu/`.
   - The screenshots go to `notes/emu/`.
3. Then do these items:
   - Add a `make NONMATCHING=1` switch, with a target that succeeds on link + compress (not `check`).
   - Add a linker catch-all for new sections.
   - Replace 0xFFF21DD0 with symbol arithmetic.
   - Do a full -DNONMATCHING link.
   - Run the boot test on it.
4. Workers continue to decompile under the WORKING C FIRST rule of `CHEAP.md`.
   - New NONMATCHING blocks must also pass bt-nmcheck.
   - When step 3 is complete, add this rule to the worker brief.
5. We still owe the owner a validation pass on NONMATCHING accuracy (`NONMATCHING-VALIDATION.md`).

## Status

### 2026-12-03 late

- nmfix1+nmfix2 merged (25 files fixed).
- bt-nmall.sh shift: 1095/1108 compile.
- nmfix1 round 2 (ced7e5b3) is on 11 more files. 1EE4270.c (ds5) and tiptup.c (dh1) wait.
- Emulator done (a904adeb):
  - The image is banjo-tooie-emu.
  - `/home/ward/source/bt-bench/emu/boot-test.sh <rom> [frames] [outdir]` -> BOOT: PASS/FAIL.
  - Original ROM: f300 Dolby, f1000 title, f3000 attract, f6000 PRESS START. The screens are in `notes/emu/`.
  - `frame-12000-scene.png` is really frame 6000.
- Build mode run (a13b26ae, worktree shift): `make NONMATCHING=1` + `nonmatching_exclude.txt`, linker catch-alls, the 0xFFF21DD0 fix, boot test, and bisect if it fails.
- Workers now run `bt-nmcheck.sh` before they commit a NONMATCHING block (`CHEAP.md`).

### 2026-12-04 ~03:00

- The queue of fresh functions is nearly empty. Fresh means: untried, <=300 instr, no jump table.
- Remaining plain asm: 1336.
  - 507 jump-table functions.
  - 52 over 300 instr.
  - ~69 small untried functions.
  - The rest are earlier give-ups (attempts backlog, `make_op_units.py`).
- `next_units.py` now takes `JUMP_TABLES=1` and `MAX_INSTR=<n>`. Use them for the next units. Jump-table C is fine for the working-C build.

### 2026-12-04 18:05

- 5-hour reset (weekly 41%).
- Sonnet: the boot-finish run. Its steps:
  1. Commit the wandglow fix.
  2. Exclude preload.c.
  3. Boot to 6000.
  4. Then debug preload through objdump.
- 6 workers (ds1, ds3, ds5, op2, op3, op4) are on the last give-ups, -O0 and large functions (`INCLUDE_O0=1 RETRY_GIVEUPS=1 MAX_INSTR=3000`).
- DeepSeek op1 is finishing.
- ~275 plain-asm left at 17:00.
- Reverted op2 1E44B60.c (pragma order swap).
- The watcher is armed again (weekly 50% or 5h 80%).

### 2026-12-04 15:02

- The 5-hour window hit 80%. Sonnet stopped and merged (2868 pragmas, MATCH).
- BOOT HANG:
  - The emulator, the matching ROM and the NONMATCHING pipeline are all fine. With all NM files excluded, the result is PASS.
  - fd9abc6a was never good (stale objects).
- Culprits found:
  - `ba/wandglow.c` `bawandglow_entrypoint_3`: it calls `func_8008F880` with 1 arg, but the asm passes 2. The fix is uncommitted in the worktree shift. The diff is in `notes/shift-wip-1502.patch`.
  - `ba/preload.c` `func_80800000_bapreload` (not fixed).
- Next at 18:01:
  1. Commit the wandglow fix.
  2. Exclude preload.c.
  3. Boot to 6000 with all else.
  4. Then objdump preload.
- DeepSeek on small old give-ups: ds1 84bffaaa, ds3 672b8589, op4 af57e9ef, op1 86c33b4c, op2 79b6e978, op3 c0f80b86, ds5 88a3b19d.
- The large-function queue (requeued) and the old give-ups (203) wait for Sonnet.

### 2026-12-04 ~14:45

- The attempts backlog is fully handed out (make_op_units: 0 open left).
- Next for freed slots, in this order:
  1. functions over 600 instructions (`MAX_INSTR=2000 next_units`);
  2. then the -O0 list (`o0_later.txt`);
  3. then the core jump-table functions (they need their jtbl moved out of asm/data);
  4. then the remaining give-ups without attempt files.
- Boot hang:
  - squash.c was a false lead.
  - Excluding all 222 changed files still hangs.
  - A Sonnet run checks the emulator/pipeline/commit bisect.

### 2026-12-04 13:05

- 5-hour reset.
- The bisect log (`wt/bisect.log`) had finished: FINAL `src/overlays/ba/squash.c` is the boot-hang file.
- A Sonnet run fixes it in the worktree shift (screens to `notes/emu/nm5`).
- Sonnet decomp:
  - ds1 and ds3 are on the last overlay jump-table units.
  - op1, op2, op3, op4 and ds5 are on the attempts backlog (`make_op_units.py 10`; 151 open attempt files).
- Stale units moved to `units/old`.
- DeepSeek ds2 (b49cbc6a) is finishing.
- The usage watcher is armed again.

### 2026-12-04 ~10:00

- The 5-hour window hit 82%. All Sonnet stopped and merged (2896 pragmas, MATCH).
- Six DeepSeek workers: ds1 b3a31086, ds2 fb58122f, ds5 59071ce8, op3 a32b9786, ds3 463af4fb, op4 ece9bcad.
- The boot-hang bisect stopped with no fix commits. The shift worktree has an uncommitted `nonmatching_exclude.txt` edit.
- Start it again with Sonnet after the 13:00 reset.
- Overlay jump-table queue: 24 left.

### 2026-12-04 ~09:50

- The 5-hour window is at 77%.
- The freed slots ds5 and ds2 go to DeepSeek CustomCode (59071ce8 ds5, fb58122f ds2), not to Sonnet.
- The rest stop at 80% (watcher). Reset at 13:00.

### 2026-12-04 ~08:30

- The owner: switch to CustomCode at 50% weekly usage. The watcher fires at weekly 50% or 5-hour 80%.
- Report the "still only assembly" counts (1092 at 08:30), not the pragma lines.

### 2026-12-04 ~05:00

N64Recomp test (Sonnet, `/home/ward/source/bt-bench/recomp/`):

- It recompiled core1/core2/boot + all 851 overlays from our ELF (overlays as relocatable sections, `overlays.us.txt`).
- 45,587 functions. 15 ignored:
  - 6 hand-written asm leaf routines with mid-function labels at 0x80013xxx;
  - 9 libultra cop0/cache functions that the runtime replaces.
- 376/417 files pass `clang -fsyntax-only`. Not linked or run.
- To a Windows build: N64ModernRuntime + RT64 exist. The game-specific needs:
  - a boot replacement,
  - overlay registration/defrag,
  - the custom n_aspMain audio ucode (RSPRecomp config),
  - libultra name mapping.
- Estimate (guess): linkable 2-4 days, first frame 3-6 weeks, playable 2-4 months.
- Browser: not soon (RT64 has no WebGPU).
- VS 2022 BuildTools are present. There is no clang-cl and no Vulkan SDK.

### 2026-12-04 ~04:30

- The owner's login expired during the run. All agents failed. Their commits are merged (2950 left).
- The boot-hang run fixed `func_800D6060` (1EAF950.c, which shifted table entries the wrong way).
- A verify run checks the boot with an empty exclude list.
- The owner asked if the game can run natively on Windows/browser.
  - The answer: it needs all-C plus a platform layer.
  - The quicker route is N64Recomp.
- The owner approved a side N64Recomp test (Sonnet agent, work in `/home/ward/source/bt-bench/recomp/`, report only).

### 2026-12-04 01:52

- 5-hour reset (0%, weekly 11%). The usage watcher is armed again.
- A Sonnet bisect run on 1EB5E70.c (the last excluded file) started.
- The DeepSeek workers finish their units. Each freed slot goes to Sonnet.

### 2026-12-04 ~00:30

- The 5-hour window hit 80%. All Claude agents stopped and merged (3030 pragmas, MATCH).
- 1E96E60.c fixed (`func_800BE444` returns the list pointer). It is off the exclude list.
- 1EB5E70.c is still excluded (hang f1000-3000). After the 01:50 reset, continue that bisect with Sonnet.
- DeepSeek workers on ds1-ds5, op3, op4 until the reset (timer running). Then back to Sonnet.

### 2026-12-04 ~00:00

- The fix run merged:
  - the 1E82660 loop + `func_800A9478`;
  - alienkids back to pragma;
  - the athlete return type;
  - the Makefile builds again when the exclude list changes.
- The true state with fresh objects: 1E96E60.c (hang < f300) and 1EB5E70.c (hang f1000-3000) are excluded. With them excluded: PASS to file select (`notes/emu/nm2`).
- A Sonnet run bisects to the function and fixes it.

### 2026-12-03 ~23:30

- WORKING-C ROM BOOTS.
- bench/shift merged into decomp. `make NONMATCHING=1` builds `build/us-nm/banjotooie.z64`. The normal build still gives MATCH.
- Bisect (Sonnet): only 2 files are excluded:
  - `src/core2/1E82660.c` (the `func_800A95C4` loop steps 0x78, not 4 -> hang);
  - `ch/alienkids.c` (inner label).
- Boot PASS to file select (screens in `notes/emu/nm/`).
- Fix run (Sonnet, worktree shift):
  - the 1E82660 loop;
  - alienkids back to pragma;
  - the athlete `func_80802950` return type;
  - a Makefile dependency on `nonmatching_exclude.txt`.
  - The goal: an empty exclude list + PASS.
- We asked Sonnet ds5 to fix `func_800E1C00` to 5 params.

### 2026-12-03 ~22:30 (the owner)

- Sonnet is the main worker (Agent tool, model sonnet).
  - `OPUS-ATTEMPTS.md` is for the attempts backlog.
  - `CLAUDE-FRESH.md` is for fresh units.
- Opus only for leftovers. No new Haiku. ~8 agents.
- The usage watcher runs as a background Bash loop.

The pause rule. If the 5-hour window reaches 80% (or weekly 91%), do these steps:

1. Stop all Claude agents (TaskStop).
2. Merge with `RETIRE=1 recycle.sh`.
3. SWITCH to CustomCode DeepSeek workers until the reset.
   - Use the standard working-C brief and the ds*/dh1/dl* worktrees.
   - Use a maximum of 10. OpenRouter credit was added on 2026-12-03.
   - Wait with a background sleep until the reset time.
4. At the reset, stop/merge the DeepSeek workers as they finish.
5. Return to Sonnet.

### 2026-12-03 ~22:00

- The owner stopped DeepSeek "until the claude code subagents finish".
- All ds*/dh1/dl2 merged and retired (3133 pragmas, MATCH).
- Claude tests running: Sonnet op1-op3, Haiku op4-op6 (`OPUS-ATTEMPTS.md`).
- The shift run ended on an OpenRouter 402.
  - It committed `make NONMATCHING=1` (bench/shift, not yet merged).
  - `build/us-nm/banjotooie.z64` links + compresses (33,443,664 bytes).
  - Exclude list = `ch/alienkids.c` (interior label).
- Boot test through `decomp-work/nm-boot.sh` running.

### RESUMED 2026-12-03 21:03

- The work resumed after the weekly reset. All 7 continued. We launched ds6 again.
- Before that, the owner PAUSED the work on 2026-12-03 20:47 ("pause all of the work until the weekly reset").
- We stopped the runs. You can resume them with CustomCodeSubagentContinue.

**Caution:** each worktree can hold uncommitted work. `recycle.sh` discards uncommitted leftovers when it merges.

- Merge with `recycle.sh`.

The stopped runs:

- a13b26ae shift (ROM build mode; Makefile + `tools/nm_ld_script.py` work in `banjo-tooie-wt/shift`)
- c623560d dl2, 4db305e7 ds5, 09523ffd ds2, b437fdcf ds3, 1d1fa61b ds1, fc102693 dh1 (decomp units)
- ds6 merged and got a new unit (`units/ds6.json`), but was not launched.

Merged tree: RESULT: MATCH, 3136 pragmas left.

## Concurrency

- A maximum of 10 runs.
- 10 decomp workers + 3 build-track runs started 2026-12-03 ~20:00.
- Retire the next 3 decomp workers that finish (`RETIRE=1 recycle.sh`).

## Risks

- **Link risk** (ds1, 2026-12-03):
  - Some functions have a .s that holds interior glabels that other functions use (force_migration:True in `symbol_addrs.us.txt`, for example `func_80804054_chintrochar`).
  - C cannot replace such a function without losing those symbols.
  - If such a function stays as NONMATCHING, it breaks the NONMATCHING link.
  - Put such blocks in `nonmatching_exclude.txt`, or return them to a plain pragma.
- **Jump tables** (2026-12-04, Sonnet op4):
  - Overlay jump-table functions work well (8 of 12 exact).
  - Core1/core2 jump-table functions have their jtbl in `asm/data/core2/*.rodata.s`.
  - If you change them into C (or NONMATCHING C), the .L labels are lost and the link breaks.
  - `next_units.py` now gives out only overlay jump-table functions.
  - The core ones (`func_8008E2AC`, `func_800D1ACC`, `func_800C6DA0` ...) need their jtbl moved out of the rodata .s first. This is a later build task.
