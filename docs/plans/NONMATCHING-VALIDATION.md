# Validate the NONMATCHING functions

- **Date:** 2026-12-02
- **Requested by:** the owner
- **Project:** decomp

## Goal

Measure how often a "functionally equivalent" NONMATCHING function really operates like the original. If it does not, fix the rule.

## Tasks

1. **Build check.**
   1. Build the tree with `-DNONMATCHING`.
   2. Make sure that each NONMATCHING block compiles and links.
2. **Mechanical difference check.** Do these steps for each block:
   1. Compile the C of the block.
   2. Normalise the register names with a consistent one-to-one renaming.
   3. Normalise the stack-slot offsets.
   4. Normalise the instruction order inside a basic block.
   5. Compare the result with the original `.s`.
   6. Put the block in one class: equivalent-by-renaming, or needs manual review.
3. **Differential test.** Do these steps for leaf and near-leaf functions:
   1. Run the original assembly and the compiled C side by side in a MIPS emulator, for example unicorn.
   2. Give both the same random inputs and memory.
   3. Compare the outputs, the memory writes and the calls.
4. **Spot audit.**
   1. Let Opus read a random sample of blocks by hand against the assembly (logic reading).
   2. Count the errors.
5. **Whole-game check.**
   1. Boot the NONMATCHING ROM in an emulator.
   2. Play a few areas.
   3. Compare the result with the original.

## Report

Report these items:

- the counts for each class;
- the error rate that tasks 3 and 4 find;
- each rule change.

## Flags for extra checks

The lead started this list on 2026-12-02. In each item, the text in parentheses gives the worker and the date, where the source gives them. "Kept" means that the worker kept the C as a NONMATCHING block.

- `core1/1E36640.c`: each NONMATCHING block. These are `func_80020B90`/`BB8`/`BE0`/`C74` by ds7, and `func_800200B8`, `80020738`, `80020760`, `80020C08`, `80020D80`, `80020DEC` by op1. The original is unoptimised code. The differences include spills, `nop` delay slots and dead branches. These differences are more than the register and slot rule permits.
- `func_800217F4` (core1): the original has different optimisation settings.
- `func_80800F40_chamazongoldhordeofficial` and `chswitch_entrypoint_10`: a constant is in a different rodata section. `chswitch` also does not have a dead block.
- `func_80800000_suexpressmorph`: the NONMATCHING note says that the returns of the unrolled loop are different ("counter increments only three of four"). Check that the return values are equal for each index.
- `func_80802844_changlerboss` (ds7): `0.4f` is in `.rodata` and not in late_rodata `R_80802D88`. The value is the same. Check the placement.
- op2 NONMATCHING blocks with constants in rodata and not in late_rodata: `func_80800D90_chcoderoombits` (`0.6f`/`0.2f`), `func_80801420_chpiranha` (`2500.0f`).
- ds6 `gc/mapDll.c`: the worker kept `func_80800000_gcmapDll` and `gcmapDll_entrypoint_0` as NONMATCHING. Their loop and branch shapes are different, and they have a CSE of a table address. The worker said that they are not true near-misses. Check the logic.
- ds7 `su/mumbofx.c` `func_808003E4_sumumbofx`: kept as NONMATCHING with a loop guard pre-test against a do-while (a shape difference). Check the logic.
- `include/core1/1E2B200.h` declares `ml_cos2f` without parameters (`f32 ml_cos2f();`). The call sites promote floats to double.
- ds4 `ch/chuffycont` `func_808002C4_chchuffycont`: kept as NONMATCHING. Two if-chain tails are in a different order. Check the logic.
- `func_80800078_chhotwaterpoolbits` (ds2): kept with a different tail block order and a `v1`/`v0` result. Check the equivalence.
- `func_80800718_chhotwaterpoolbits` (ds2): two `0.04f` constants merge into `.rodata`, against `R_80800920`/`R_80800924`. Kept for float order.
- `vpflicker_entrypoint_2` (dh1): the float `R_` labels are in `.rodata`, and the `add.s` order is different. Kept for float order.
- `func_8010D490` (dh1): `100000000.0f` is `.late_rodata` `D_80126530`. The locals are skewed. Kept for rodata.
- `func_808069FC_bsfirstp` (ds4): the kept C does not have an `addiu v1,v0,0x180` base. It has `bc1tl` against `bc1fl`. Check the equivalence.
- `func_80800000_chtoxicroomprops` (ds1): the kept C lists block order among the differences. Check the equivalence.
- `func_80801F30_chfactoryempspell` (ds5): the kept C passes floats as int bit patterns (`0x3F000000` and others) through guessed `s32` prototypes. Fix the types before you use it.
- `vplight_entrypoint_3` (ds1): kept, but the id-scan loop has a different shape. Check the equivalence, or restore the pragma.
- `func_808001F0_chfishshootgame`, `func_808015DC_chfishshootgame` (dl1): reported as IDENTICAL. But the worker tested them only inside `#ifndef NONMATCHING`, with the pragma active. They are not verified, and the comment says "attempt below". Test them again as plain C, or remove them.
- `func_80800068_chfactorybtwmdoor` (ds4): the text is identical, but the branch offsets are different (block layout). Kept as NONMATCHING. Check it.
- `func_8080068C_chmonsterinterior` (ds4): the kept C folds an int 60 to a float literal (`lui 0x4270`). The original converts the value at run time (`li`/`mtc1`/`cvt.s.w`). Check it.
- `sutempleboss_entrypoint_0` (ds2, 2026-12-03): kept as NONMATCHING with a different order of the switch case blocks. Check the equivalence in the validation pass.
- `func_80801714_chtntmineshoot` (ds5, 2026-12-03): the original has a trailing dead block that the C does not have. Check it in the validation pass.
- `func_80806068_chgameselect` (dl2, 2026-12-03): kept with "compares arg2+1 instead of raw arg2". Check that it is the same condition.
- `func_8080041C_chfactorytrashbelt` (dh1, 2026-12-03): kept with a block-order difference. Check the equivalence.
- `idwave_entrypoint_0` (ds2, 2026-12-03): kept with a different "call order". Check that the calls are independent.
- `func_808011E0_sumultiscore` (Haiku op6, 2026-12-03): kept with a different branch layout for alpha and halving. Check the equivalence.
- `func_80801C20_chjiggygamenew` (Sonnet op2, 2026-12-03): the loop counter steps from 1 to 5. The original steps from `0x60` to `0x1E0`. Check that the indexing is equivalent.
- `func_800BDD24`, `func_800BE09C` (Sonnet op3, 2026-12-03): the loop exit is `bne` against `sltu` (`i != n` against `i < n`). Check that the loop cannot skip `n`.
- `func_80802730_chfantasyathlete` (Haiku ds3, 2026-12-03): uses the return value of `func_80802950`, which is `void` in C. If `func_80802950` is C in the NONMATCHING build, the value is garbage. Fix the return type of `func_80802950`.
- The NONMATCHING blocks in `ch/banjocurrent.c` and `gc/zoombox.c` (Haiku ds2, 2026-12-03): the worker kept some with "branch shape" differences. Check the equivalence.
- `func_800E1C00` (`core2/1EBB4F0.c`, NONMATCHING C by DeepSeek ds1): its C takes 4 params. The original and its callers use 5 (img, pos, wScale, hScale, out). It is incorrect in the NONMATCHING build: fix the signature. It blocks `func_800E28A4`/`2720`/`2AA4`/`2C54`.
- `ch/factory/magnet.c` (Haiku ds1, 2026-12-03): the worker kept these functions on reading only. Check them.
  - `func_80800000`: sort loop shape.
  - `func_808025B4`: loop layout, and dead float stores dropped.
  - `func_80800B20`: case-dispatch layout.
- FIXED 2026-12-03 by Sonnet ds5: `func_800E1C00` now has 5 params. Its four callers then matched exactly. To do: `func_80801108` (`core2/1EDAEA0.c` and its header) is `void` in C, but its caller uses the value. The correct return type is `s32`.
- `func_800DDDC4` (Sonnet op4, 2026-12-03): kept as NONMATCHING from the attempt file. Nobody checked its difference again. Verify it.
- `func_808005D0_chnutsnbolts` (Sonnet ds1, 2026-12-04): `slti` against `sltiu` (a signed against an unsigned compare). Check that the value cannot be negative.
- `func_80804810_chstoneballcontrol` (Sonnet ds3, 2026-12-04): reads an uninitialised `v1` in the default case, as the original does. This has no effect on N64, but a port may want the value zeroed.
- `func_808010C4_chmusicmenu` (Sonnet op2, 2026-12-04): nobody rebuilt or compared the last edit (count==0 reorder). Verify it.
- `func_808003D8_chnicecavemen`, `func_80800624_chnicecavemen` (Sonnet op2): kept with block order and branch shape differences. Check the equivalence.
- `func_800A6B24` (Sonnet op3, 2026-12-04): the worker committed the last edit without a build. Verify that it compiles and that it agrees with the logic of the `.s` (constant `2000.0f`).
- `func_808007A4_chhoopswoop`, `func_80801838_chhoopswoop` (Sonnet op3): kept with block and branch layout differences. Check the equivalence.
- `func_8080595C_chgameselect`, `func_8080714C_chgameselect` (Sonnet ds5, 2026-12-04): block layout, and a loop approximation. Check the equivalence.
- `func_808039D4_chquiz` (Sonnet ds2, 2026-12-04): the `arg2 == 2` block is in a different location. Check the equivalence.
- `func_8080160C_subaddierouteDll` (Sonnet ds5, 2026-12-04): has a 6th unused `s32*` param, so that `subaddierouteDll_entrypoint_7` can pass it. Check it against the `.s`.
- `func_80800A4C_chevilspirit` (Sonnet op3, 2026-12-04): calls `ml_cos2f(x)`, but the header declares `f32 ml_cos2f()` with no params. Thus the `f32` goes as a double, which is probably incorrect in the NONMATCHING build. Check the callers. Then change the prototype to `f32 ml_cos2f(f32)`.
- `chfirefx_entrypoint_3` (Sonnet ds5, 2026-12-04): computes `lim` before the `func_800EFC7C` call. The original computes it after the call. Check that the call cannot change its inputs.
- `func_80800FD4_chlagoonufoint` (DeepSeek ds3, 2026-12-04): kept with a different loop shape (`bnel` against a computed end pointer). Check the equivalence.
- `func_80802CF0_chflysaucer`, `func_808009DC_chflysaucer` (DeepSeek op3, 2026-12-04): kept with the switch case bodies in a different order. Check the equivalence.
- `func_808026D0_chdinoboss` (DeepSeek ds4, 2026-12-04): kept with a different compare order in the inner switch, and a different block layout. Check the equivalence.
- `func_800D7948` (DeepSeek ds1, 2026-12-04): committed, but nobody rebuilt or compared its last constant fix. Verify it.
- `core1/1E2F380.c` (Sonnet ds1, 2026-12-04): the worker changed the prototype of `func_800260B0` to the unprototyped `s32 func_800260B0();`. Check that it takes no float args. If it takes float args, they go as double in the NONMATCHING build.
- `func_8080451C_chcollballcontrol` (Sonnet ds2, 2026-12-04): reads an uninitialised stack slot in its default case, as the original does.
- `func_808008D8_gcboundDll` (Sonnet ds5, 2026-12-04): the original zero-initialises four `f32[2]` locals. The C leaves them uninitialised, because ds5 says that they are dead. Verify that the function never reads them.
- `func_80800F6C_gcboundDll` (Sonnet ds5): divides by a constant 28. The original divides by a variable that holds 28. The two are equivalent unless the variable can change.
- `mlspline_entrypoint_4/5` (Sonnet ds5): the C does not reproduce the loop rotation. Check the equivalence.
- `func_80800000_bainvisible` (Sonnet op4, 2026-12-04): the constant changed from `748.0f` to `750.0f` after its last difference. Verify it.
- `func_80800028_chamazonstadiumguard` (Sonnet op4, 2026-12-04): the tail bit test is in each case arm on one side, against one test on the other side. Also `sltiu` against `slti` on a 6-bit field. Check the equivalence.
- `func_808000EC_charmouredcaveman`, `func_80800298_chbadbeehive` (Sonnet ds5, 2026-12-04): kept with a branch shape difference. Check the equivalence. `func_80800644_chfootwear` must return `s32`, because its caller `func_808000B8` uses the value.
- `func_8009370C` (core2, declared `void`) really returns `Unkfunc_800E0960_1*`. `func_80800F14_bsfirstp` declares it locally (Sonnet ds1, 2026-12-04). Fix the core2 definition.
- The code declares `func_80803378_chweldarboss` as `void`, but the function returns `f32`. Its caller `func_80801AA0_chweldarboss` casts the call (Sonnet ds3, 2026-12-04). Fix the declaration.
- `func_80800348_chflysaucercrate` (Sonnet ds1, 2026-12-04): the worker kept `sra` against `srl` as a near-miss. This is a signed against an unsigned shift. Check that the value cannot be negative.
- `func_80801268_gcdialogexec` (Sonnet ds1, 2026-12-04): compares type against `0x1D`/`0x78`. The original compares type+`0xC` against `0x29`/`0x84`. The two are the same unless the add wraps. Check the width of type.
- `func_8080059C_chbadjinjo` (Sonnet ds3, 2026-12-04): passes arg 3 of `_subaddierouteDll_entrypoint_5` as `lhu 0xE`. The original passes `lw 0xC`. `su/baddierouteDll.h` declares it `u16`, but beehive and bkcart declare `s32`/`u32`. Fix the header type.
- `func_808005C4_chterryegg`: the draft C (`notes/attempts`) uses a rodata byte table inside the jump-table rodata. The function stays pragma-only until the table is separate from the jump-table rodata. The lead reverted the unverified block.
- `func_80801AD8_chinflatableboss`: the prototype takes a float, but `func_80800A98` passes an `s16` in `a2`. The call goes through a cast (Sonnet ds2, 2026-12-04). Fix the prototype.
- `func_808006F8_chamazongoldhordeofficial` (Sonnet op3, 2026-12-04): kept with a branch shape difference (`arg0` in `a3` against `s0`). Check the equivalence.
- `func_80802A2C_chquiz` (Sonnet ds5, 2026-12-04): the placement of the loop init is different in the `0x1F` case. Check the equivalence.
- `func_80800C88_chlakemonster` (Sonnet ds2, 2026-12-04): the branch sense is different on a couple of tests. Check the equivalence.
- The code defines `func_80801AF0_changlerboss` as `void`, but the function returns a value (tail call). `func_808002E0_changlerboss` calls it through a cast (Sonnet ds1, 2026-12-04). Fix the definition.
- `func_80800224_chfactorymagnet` (Sonnet ds1): the last local-order change got only an nmcheck compile, and no difference. Compare it again in the validation pass.
- `func_800FB968` (DeepSeek ds1, 2026-12-04): the committed C dropped the calls to `func_80017070`/`func_800177C4`/`func_80017EC0` and used `mask=0`. The lead reverted it to the pragma. The draft in the ds1 report is NOT usable as it is.
- `func_8001608C`, `func_808000BC_chswampplatform` (DeepSeek ds1, 2026-12-04): kept as near-misses by a run that also kept `func_800FB968` falsely. Compare both again in the validation pass.
- `bsfirstp_entrypoint_26` (DeepSeek op3, 2026-12-04): the case bodies are in value order, not in `.text` order. Several branches are inverted, and the frame is `0xC0` against `0xF8`. Check the case mapping and the equivalence.
- `func_800FB968` (DeepSeek ds1 rerun, 2026-12-04): now has the full call list and the mask from `func_80017070`. The worker says that only branch-likely differences remain. But this function had a false keep before: compare it again in the validation pass.
- `include/ch/bounce.h` declares the first parameter of `_chbounce_entrypoint_5` as `u16`. But the original passes a full word (no `andi`) from `func_80800294_sucoasterhit`. Fix the header type (DeepSeek op4, 2026-12-04).
- `func_800ED964` (`core2/1EC6180.c`) has a K&R-style definition, and its header prototype is incorrect. `func_800ED9B4`/`func_800EDBA0` (Sonnet op2, 2026-12-04) call it with one argument. Fix the header and the definition.
- `chbounce_entrypoint_8` (Sonnet ds1, 2026-12-04): kept with a different layout of the dispatch branch. Check the equivalence.
- `func_80116914` (Sonnet ds3, 2026-12-04): written as `void` (huft_build-like). Check that no caller uses a return value.
- `func_80800298_chstatueboss`, `dbmorph_entrypoint_3` (Sonnet ds3, 2026-12-04): kept with a different branch sense in a final if/else. Check the equivalence.
- `func_808002FC_chfpsgame` (Sonnet op4, 2026-12-04): calls `func_808003D0` through a K&R (unprototyped) forward declaration, to get a one-argument call. Give `func_808003D0` its real prototype in the validation pass.
- `func_800EAA2C` (Sonnet op1, 2026-12-04): the C declares `arg5`/`arg6` as `volatile` only to force stack use. Remove `volatile` in the validation pass. The operation does not change.
- `func_80801058_chquiz` (Sonnet ds5, 2026-12-04): has a K&R definition (a float word passed as `s32`) and an unused `s32 pad[2]` to fix the frame. Give it a real prototype in the validation pass.
- `gcdialogexec_entrypoint_0` (Sonnet ds5, 2026-12-04): the weakest near-miss of that unit. A store is duplicated in both arms, and the return is placed inline. Check the equivalence again.
- `func_80800338_ncpoddialog`, `func_808015CC_ncpoddialog`, `func_80801B98_ncpoddialog` (Sonnet op3, 2026-12-04): kept with a different tail/case block order and a different loop pointer base. Check the equivalence. At one time, `80801B98` had incorrect store offsets from DeepSeek.
- `func_808000C0_chprisonbits` (Sonnet op2, 2026-12-04): a 15-byte struct copy as `lwl`/`lwr` and a byte tail, against `lw,lw,lw,lwr`. The bytes are the same. `func_80800644_chfootwear` now returns `s32`. This resolves the earlier flag.
- `func_800AC978`, `func_800AD2C8` (Sonnet ds3, 2026-12-04): the worker did not read the difference line by line. `func_80800000_scradar`: frame 40 against 176 (the original uses `ra` as a temp). Compare all three again in the validation pass.
- `func_80800554_chseaweedbaddy` (Sonnet op1, 2026-12-04): the branch shape of the shared return in case 2 is different. Check the equivalence.
- `func_80801164_chfactorytoxiccloud` (Sonnet ds1, 2026-12-04): now declared `s32`, but it still gets to the end with no return. The value is the result of `func_8010BA80` in `v0`. Add an explicit return in the validation pass, because in a port this is undefined behaviour.
- `include/core2/1EAB8B0.h` declares `func_800D2054` as `void`. But callers use its `s32` result, and several files declare it again locally (Sonnet op3, 2026-12-04). Fix the header.
- `sucoaster_entrypoint_17` (Sonnet op4, 2026-12-04): the shape of the guard branch is different. Check the equivalence.
- `include/ch/bounce.h`: `_chbounce_entrypoint_5` is now `(s32, s32)` (Sonnet ds1, 2026-12-04). This resolves the earlier flag.
- `func_8080027C_sucoaster` and `func_80800A1C_chcaptainblubber` (Sonnet op2, 2026-12-04): compare both again in the validation pass.
  - `func_8080027C_sucoaster`: the worker listed the case 18 test of `mem[0x16]==0` as a difference.
  - `func_80800A1C_chcaptainblubber`: nobody read 4 KB of the difference.
- `gcdialogexec_entrypoint_10` (Sonnet op3, 2026-12-04): nobody read ~350 lines of the difference (cases -4..-6, and the start of default). Compare it again in the validation pass.
- `chdinofamilyfx_entrypoint_0`, `func_80800220_chdinoboss`, `func_8080031C_cheel` (Sonnet ds5, 2026-12-04): nobody read the middles of the differences, because the output was cut. Compare them again in the validation pass.
- `sucoasterfly_entrypoint_4` (Sonnet op4, 2026-12-04): the worker kept `andi 0xF0` against `0xFFF0` as a near-miss. The two are the same only if the game stores the value as a byte. Check it.
- `func_800D36A8` (Sonnet ds1, 2026-12-04): committed as NONMATCHING without a difference run (only nmcheck). Compare it again in the validation pass.
- `func_80116898`/`801168AC`/`80116850` are 64-bit hand-written assembly (`handwritten_asm.txt`).
- `gctransitionDll_entrypoint_4` (DeepSeek ds5, 2026-12-04): the C declares `unk4` as `f32`, but the original compares it as an integer (`lw`/`slti`). Check that the C really does an integer compare. Fix the field type.
- `func_800D2054` is now `s32` in `include/core2/1EAB8B0.h` (DeepSeek ds5). This resolves the earlier flag.
- `func_80800FEC_chwumbawigwam` (DeepSeek ds5, 2026-12-04): the default body is inline against out-of-line. Check the equivalence of the block layout.
- `chmoley_entrypoint_1` (DeepSeek op2, 2026-12-04): kept with a changed block order. The default continues into the case-1 body that clears the flag. Make sure that the default of the original also gets to that body.
- `func_801164E0` (DeepSeek op1, 2026-12-04): defined as `(f32*, u8*, f32*, f32*, s32)`, but declared as `(f32*, s32, s32*, s32*, s32)` in `src/core2/1EE8860.c:16`. Make the two prototypes the same.
- `func_800CE1A8` (DeepSeek op3, 2026-12-04): the shape of the tail branch block is different. `func_800CF190` uses inverted float compares (`c.le` against `c.lt`). These are equivalent except for NaN. Check both functions.
- `func_80802AA8_bsfirstp` takes `FirstpPair` by value, but the original passes the word in `a1`. Change its second parameter to `s32`. This blocks `func_808078F4_bsfirstp` (DeepSeek ds5, 2026-12-04).
- `func_80800B80_chfactorytwinklies` (DeepSeek ds1, 2026-12-04): evaluates `c1||c2` in the other order, and nobody read the tail of the difference. Check that the conditions have no side effects. Then compare the function again.
- `func_800F43A8` calls `bzero` with no prototype in scope (implicit int). Add the prototype.
- `func_80801080_chsilo` and `func_80800F34_subaddierouteDll` (DeepSeek op3, 2026-12-04): check the equivalence.
  - `func_80801080_chsilo`: the dispatch is `beq` against `bne`, and the `unk6C_0` field is a guess.
  - `func_80800F34_subaddierouteDll`: the position of one store is different.
- `func_800D56C4` (DeepSeek ds3, 2026-12-04): the original has an extra `andi 0xff` intermediate that the C does not have. Check that the original truncates no value to `u8` that the C keeps wide.
- `func_80012BB4` (DeepSeek op3, 2026-12-04): an earlier give-up incremented `D_8006A14C` after `osPiStartDma`, but the original increments it before. This keep says that there is no real difference. Verify the increment order (PI DMA path).
- `func_800D2CD0` (DeepSeek op1, 2026-12-04): the worker refined the index formula late, with only nmcheck. Compare the committed version again.
- The draft of `func_800A235C` (uncommitted, discarded) had these fixes: `d` is `f32` at `0x18`. The inner clamp is `if (min > v) { v += 0x28; if (v > min) v = min; } else if (v < min) { v -= 0x28; ... }`.
- `func_80801568_chflysaucer` (DeepSeek ds5, 2026-12-04): the block order of the case-4/6 tails is different. Check that each path gets to the same bodies.
- `func_8002D328`, `func_8002D030` (`core1/1E44B60.c`): the lead reverted the C of DeepSeek op2 (commit `83ad2639`). That C moved the two pragmas into a different order and broke the matching build. Use that C again at the pragma position of each function.
- `func_80800228_chmayafarmer` (DeepSeek op1, 2026-12-04): kept with a different block layout. In the original, the `0x95` arm is first. The worker said that the call order on each path is identical. Verify each path.
- `func_80028DF0` (Sonnet ds5, 2026-12-04): nobody read the tail of the original side of the difference, after ~line 400. Compare it again in the validation pass.
- `func_80802574_chdragonbrothers` (Sonnet op2, 2026-12-04): the worker checked the difference of the second build only at the fixed locations. Compare it again in the validation pass.
- `func_8080185C_chflysaucer` (Sonnet op3, 2026-12-04): the original passes `a0 = arg0` to `func_808004F0_chflysaucer`. The file declares that function as `void(void)`. Check whether the callee uses `a0`, and fix its prototype.
- `func_80108F08` (Sonnet op3, 2026-12-04): the worker inferred the tail of the last difference and did not read it. Compare it again in the validation pass.
- `src/overlays/gc/zoombox.c`: `func_80015E80`/`F28`/`ECC`/`F5C` have implicit declarations (no prototypes). Add correct prototypes in the validation pass (Sonnet op1, 2026-12-04).
- `func_8008E2AC` (Sonnet coreJT proof, 2026-12-04): kept as NONMATCHING without a byte difference against the `.s`. Compare it in the validation pass.
- `func_8080071C_chintrochar` (2843 instr, Sonnet op2, 2026-12-04): the worker wrote the C. 250 calls are identical, and all dispatch nodes match.
  - The worker did not compare the `lui`/`ori` `a1` constant sequences and the stack args. The lead reverted the unverified commit.
  - The patch with the C is `notes/attempts/func_8080071C_chintrochar.patch`. It also changes the prototype of `func_8080071C` to `(Actor*, s32)`, and its call in `func_808034C4`.
- `func_8080030C_chweldarboss`, `glsplinecs_entrypoint_1` (Sonnet op4, 2026-12-04): the worker read only part of the final differences. Compare them again in the validation pass.
- Nobody worked on `func_800AF614` (1466 instr GBI builder).
- `func_800B62CC` (Sonnet ds1, 2026-12-04): the C folds the signed-clamp branches for the texture-rectangle s/t into plain shifts. Check that the clamp really does nothing. The worker only previewed the first 100 lines of the difference.
- `func_80804170_chquiz`, `func_808058F0_chquiz` (Sonnet ds1, 2026-12-04): nobody read the first 56-85 lines of the final differences again. `func_808058F0` leaves the local `v` uninitialised in cases `0x1493`-`0x1495`, as the original does.
- `func_800D6378` (Sonnet op3, 2026-12-04): returns an uninitialised local in the default case, as the original does. Decide a defined value for a port.
- `func_800D5034` (Sonnet op3, 2026-12-04): the worker read only the last difference.
- `func_800A2848` (Sonnet ds5, 2026-12-04): the original normalises `a2` to 0/1 (`sltu t6,zero,a2`), and the C does not. Check whether the function stores or compares the normalised value. If it does, this is a real difference.
- `func_800FD2A0`, `func_8008EF3C`, `func_80099B94` (Sonnet ds1, 2026-12-04): check the equivalence.
  - `func_800FD2A0`: in case 1, the `==2` body is before the `==3` body.
  - `func_8008EF3C`: the branch layout of case 11.
  - `func_80099B94`: the branch layout of case 21.
- `func_80026BE0` and `func_80027090` (DeepSeek op1, 2026-12-04, `core1/1E3E710.c`, `1E3E910.c`): stores possibly moved across calls. Check them against the `.s`. If a callee can read the field, fix the function.
  - `func_80026BE0`: the `unk0` store is after a call.
  - `func_80027090`: the order of the `unk4` stores.
- `gzreg_entrypoint_1` (DeepSeek ds3, 2026-12-04, `overlays/gz/reg.c`): reads the hardware registers `0xA4100004`/`0xA4100008` (DPC). Check that the C does the same number of reads in the same order. Hardware reads can have side effects.
- `func_80021884` / `func_80021928` / `func_80021794` / `func_8002B684` (core1, 2026-12-04): DeepSeek op4 defined them in `1E38AA0.c`. op1 gave them file-local prototypes from guesses in `1E3E710.c`/`1E3E910.c`/`1E42660.c`. Check that all the prototypes agree with the definitions. `func_80021928` returns a value that the caller stores at obj+`0x10`.
- `func_80023008` (Opus ds6, 2026-12-04, `core1/1E39CE0.c`, `__handleMIDIMsg`): a core JT function.
  - The worker did not run the full NONMATCHING link. Verify it through the NONMATCHING build and boot.
  - The original reads uninitialised `cs`/`vs` locals in controller `0x40` (state 4). The C keeps this as it is.
  - The C drops one dead stack store in case `0xFE`.
- `func_800AF614` (Opus ds7, 2026-12-04): the `0x1` flag loads 4-bit with format RGBA (the words of the original). Kept as it is.
- `func_80800020_inantab` (Opus ds3, 2026-12-04): a script generated it from the `.s`. A script checked the calls, the loops and the returns. The worker read the difference by eye only in parts. An exact match probably needs `-Olimit` for `antab.c`.
- `func_80092E5C` / `func_80092DC0` / `func_80092D9C` (2026-12-04): declared as `(PlayerState*, f32*)` in `core2/1ECD170.c` (DeepSeek op1, `func_800F3BD0`). But `core2/1E6B900.c` defines them with an `s32` 2nd param. Make the two agree. The worker checked the jump-table case mapping of `func_800F3BD0` by hand only.
- `func_800BABB8` (DeepSeek op3, 2026-12-04, `core2/1E93440.c`, core JT, 1088 instr): nobody EVER read an instruction difference, because plain C cannot link.
  - The worker checked only the call list, the constants and the store offsets from the `.s`.
  - Verify it: disassemble the NONMATCHING object (`objdump`) and compare it with the `.s`. Opus did this for `func_80023008`.
- `func_8002A318` (DeepSeek ds5, 2026-12-04, `core1/1E411A0.c`): the original does four byte stores BEFORE the `func_800E9054` call and test. The build does them after: a store moved across a call. Fix it, unless `func_800E9054` cannot read those fields.
- `func_80029BA0` (DeepSeek ds5, 2026-12-04): the worker derived the binary-search branch tree late, from `slt` tests. Check it against the `.s` again.
- `func_8002AD60` (DeepSeek op2, 2026-12-04, `core1/1E42810.c`, core JT): nobody compared it, because plain C cannot link. Verify it with `objdump` of the NONMATCHING object against the `.s`. The worker also changed the `func_8002B684` prototypes in 5 files to an `s32` return.
- Boot (Sonnet shift, 2026-12-04): the NONMATCHING ROM gets to frame 1000, then it hangs before 3000.
  - The bisect suspects change with the code layout (`func_80015670` `1E2C940.c`, `1EE9AB0.c`). The worker found no semantic bug.
  - Lead: raw core2 data addresses (for example `0x8011A220`) in overlay data become stale when core2 grows.
  - Fixed: the missing arg in `bawandglow_entrypoint_3`, and the `unk161` `u16` read in `gcdialogDll_entrypoint_0`.
- `func_80021AD0` / `func_80021A00` (DeepSeek ds1, 2026-12-04, `core1/1E38AA0.c`):
  - The code defines AD0 as `(s32 index, s32 value)`. But its matched caller `func_80012F34` (`1E2A0E0.c`) calls it with no args. Thus the original passes the values that are in `a0`/`a1`. Check what the original caller leaves there.
  - The code defines A00 as `u8`, but the header says `s32`. This cannot change without breaking 500+ matched callers.
- `func_8002BD40` (DeepSeek op2, 2026-12-04, `core1/1E42810.c`): the original computes `65536.0f/(f32)n` and truncates. The C uses the integer `0x10000/n`. The result is the same for n=2..6, which the guards allow. The C replaces a float operation: verify the range of n.
- `func_8002241C` (DeepSeek op2, 2026-12-04, `core1/1E39CE0.c`, core JT): the final report of the worker was missing. There is no evidence of a check beyond nmcheck. Verify it with `objdump` against the `.s`.
- `func_800221B0` (DeepSeek op2, 2026-12-04): the final report is missing. Check the difference again.

## Validation results

- 2026-12-04, Opus boot fix (`bench/nmfix1`): the NONMATCHING ROM boots past frame 3000 with an EMPTY exclude list. These are the bugs that the fix found:
  - `glsplineDll_entrypoint_0` passed a scalar where the callee writes 3 words.
  - The `sc/infobar` `.float` callback pointers. The filter now writes them again as symbols.
  - `func_8001EE34`: the -O0 delay-slot loop end (`cur = next` unconditionally).

  VALIDATION PATTERNS to check everywhere: arrays passed as scalars, and -O0 delay-slot assignments lost in loop ends.
- 2026-12-05, lead: the "store in the jal delay slot" of `func_80026BE0` is NOT a bug. A delay-slot instruction executes before the callee starts. The function is EQUIVALENT unless `arg0->unk8` can change between the cached load and the call.
- Validation still open (op2 list): items 14 (`func_80804170`/`func_808058F0_chquiz`), 15 (`func_800D6378`/`func_800D5034` uninitialised default), 19 (`gzreg_entrypoint_1` hardware reads), 23 (`func_80800020_inantab` full difference), 24 (`func_80092E5C`/`DC0`/`D9C` signature), 29.
- 2026-12-05, op1 leftovers still open:
  - `gcdialogexec_entrypoint_0`: REAL (third store to `+0x19C`; the fix is not applied).
  - `dbmorph_entrypoint_3`: UNSURE.
  - `gcdialogexec_entrypoint_10` (`xori` count), `func_80801B98`, `chprisonbits`, `seaweedbaddy`, `sucoaster` 17/18, `captainblubber`, `chdinofamilyfx`, `chdinoboss` 0220, `cheel`, `sucoasterfly_4`.
  - Tools: `/home/ward/valop1/v.sh`.
- 2026-12-05, Claude Sonnet op2 (val-c2 list, merged): all items are EQUIVALENT, except two FIXED items.
  - FIXED `func_800D6378`: defined return 0 in case-1/default (`e3af7892`).
  - FIXED `func_80092D9C`/`DC0`/`DE4`/`E5C`: second param `f32*` (`f5b39ce0`).
  - Note: `func_800CF190` is different only for NaN.
  - Note: `gzreg_entrypoint_1` reads each DPC register one time, where the original reads it two times (debug print only).
  - Note: the worker checked `func_80800020_inantab` by call-trace emulation of each switch value (no difference).
  - Note: the worker mapped the jump tables of the `chquiz` pair and of `func_800F3BD0`/`func_800D5034` in full.
- 2026-12-05, Claude Sonnet op1 (val-op1 list, 11 items): all items are EQUIVALENT, with no commits.
  - `gcdialogexec_entrypoint_0`: the earlier "third store to +0x19C" claim was INCORRECT. The lead verified that the `.s` has exactly two `sw 0x19C`, one in each arm.
  - EQUIVALENT with evidence: `dbmorph_entrypoint_3`, `gcdialogexec_entrypoint_10` (full 1318-line difference), `ncpoddialog` 80801B98, `chprisonbits`, `seaweedbaddy`, `sucoaster` 17/0x27C, `captainblubber`, `chdinofamilyfx`, `chdinoboss` 0220, `cheel`, `sucoasterfly_4`.
  - `zoombox.c`: the prototypes are already present (`94eb3644`). The worker swept 28 NONMATCHING blocks and hand-traced 24. `func_80801C0C`/`80802C80`/`entrypoint_24`/`25` got the sweep only.
- 2026-12-05, Claude Sonnet audit (op1): the audit of the open flags is in `units/open-flags.md`.
  - FIXED `func_808001D0_chbanjocurrent`: it passed the result of `func_8008FF94` instead of `character_getActiveIndex()` to three calls (`86d2ea74`).
  - FIXED `func_80800B20_chfactorymagnet`: the case `0x95` lookup used id 0 instead of `0x3F6` from a branch delay slot (`b44040f0`).
  - ~45 val-ds1/ds3 items are EQUIVALENT. These are sweep-only, with lower confidence: `func_8010D490`, `chtoxicroomprops` 0000, `chfactorybtwmdoor` 0068, `func_800DDDC4`, `func_800BE09C`.
  - New pattern: C loses a delay-slot `addiu a0, N` that the compiler hoisted from a branch target. The sweep shows "li N: original k, C k-1".
  - Still open: ~26 val-ds3 items; val-left-op1 (`func_80116914`, `chstatueboss` 0298, `func_800AC978`/`AD2C8`, `scradar` 0000, `func_800D36A8`); `scradar` 808007D4 `ml_cos2f`.
- 2026-12-05, Claude Sonnet op2 (open flags and pattern sweeps, 34 commits, merged):
  - All the remaining val-ds3 and val-left-op1 items are EQUIVALENT, except two FIXED items: `chnicecavemen` 808003D8 (missing prototype, doubles) and `chflysaucer` 80802CF0 (stack-arg slots).
  - The sweeps (`decomp-work/sweeps/`: `liSweep`, `jalArgs2`, `stackSweep`, `constSweep`, `cvtSweep`, `callSweep`, `brSweep`) found and fixed ~30 more real bugs:
    - incorrect constants: `lavagargoyle` 7 against 28, `chchuffyglow` 90/180, `sumultiscore` 720, `stoneballcontrol` 470, `empspell` 4000, `ufoint` divisor 4, `monsterinterior` 0.0, `quizremotectrl` 1.0, `dragonbrothers` 0.999;
    - swapped or rotated args: `taxi` 11, `dinofamilysmall`, `dragonbrothers` rand bounds;
    - incorrect callee: `fantasycannon` set against get coords;
    - lost calls: `swampplatform` 9 calls, `chrainbow`;
    - a dropped branch: `sucoaster` 80802760;
    - unrolled ids: `chquiz` 80801794;
    - float to double through missing prototypes (4);
    - 12 one-ulp float literals.
  - Lower-confidence EQUIVALENT: `chquiz` 80802A2C, `func_800D7948`, `nicecavemen` 80800624, `ufoint` 80800FD4, `flysaucer` 808009DC, `amazonstadiumguard`, `chbadbeehive`, `goldhordeofficial`.
  - Nobody fully traced the `callSweep` output. The sweeps use block-local constant propagation only.
- 2026-12-05, Claude Sonnet op1 (sweeps over all 2680 NONMATCHING functions, merged): the worker fixed a `.L`-label parser bug in `sweeps/v2`. The outputs are in WSL `/home/ward/source/bt-bench/tmp/op1-sweeps/*.out`.
  - FIXED: `chtoxicroomprops` 80800390 (`ml_remainder_f` 45 against 90), `func_8002BAAC` (scale 2 against 8, missing n-1).
  - FIXED: six store-across-call cases (`bsfirstp` 80801D70, `func_80105010`, `dragonbrothers` 80801C44, `chhoney` 80800244, `fantasylakebits` 80800344, `toxicroomprops` 80800758).
  - Fully triaged: `callSweep` (20 hits) and `brSweep` (18). False positives: `jalArgs2` and `stackSweep`. `cvtSweep`: 0.
  - NOT triaged: `constSweep` 37 (spot-checked), `liSweep` 222 beyond the filter, `storeSweep` STMOVE2 40 and STMISS 126, `bitsweep` 59.
- 2026-12-05, Claude Sonnet op2 (sweep triage round 2, merged; scripts `sweeps/v3`, outputs WSL `tmp/op2-sweeps`):
  - FIXED: `chfantasyeyeball` 808000D8 (0.2 against 0.4), `func_800EE108` (one-ulp 0.15), `lagoonufoint` 80800294 (20000 against 12000), `chtransparentfish` 80800B60 (store +8 against +4), `dragonbrothers` 80803F4C (bitfield `unk7A_8`).
  - FIXED: `chintrochar` 80803A78 (bit 31 against 30), `glsplinenode_entrypoint_1` (bitfield order), `chfactorytwinklies` 808014B0 (slot base), `chcoderoombits` 808004B8 (extra store), `chfactorysparkroom` 80800DC8 (delay-slot store only when the loop continues).
  - Fully triaged: `bitsweep`, STMISS, STMOVE/2.
  - Sampled only: `constAll` and `liSweep`. Not reached: most `liSweep` hits, including antab, and ~20 unresolved `constAll` hits.
  - UNSURE: `func_8002AD60` (-O0 JT stores in each case).
  - Least certain EQUIVALENT: `gcboundDll` 808008D8, `func_8001608C`.
- 2026-12-05, Claude Opus op1 (differential emulator, merged): the tools are in WSL `/home/ward/source/bt-bench/tmp/diffemu/`: `diffemu.py`, `jtcheck.py`, `protos.py`. The list is `differ_final.tsv`.
  - Method: the tool runs the original and the NONMATCHING function on 24 shared inputs. It compares the calls and args, the memory deltas between calls, and the return.
  - Validation of the tool: it flags 25/30 known pre-fix bugs. It missed `func_800EE108`, `fantasylakebits`, `dinofamilysmall`, `collballcontrol` 451C and `chbounce_8`. For 998/1000 exact-match functions, the result is the same.
  - Full run: 2438 same, 218 differ, 24 unsupported (reloc type 10, step limit).
  - FIXED 38 functions (31 commits): 14 jump-table case labels off by one (a new class, `jtcheck`), 13 incorrect arg/offset, 5 call missing/extra/order, 4 condition/constant.
  - NOT reached: ~190 differ entries. Most are probably artefacts, and some are probably real.
  - NOT reached: unconfirmed `jtcheck` hits (`dragonbrothers` 1D40/2574, `kingjinjo` 0634, `lighthalo` 0448, `glsplinecs_1`, core1/core2 JT functions).
  - Weak spot: float-range conditions.
- 2026-12-05, Claude Opus ds3 (long play test of the attract demo, mupen64plus):
  - FIXED `ncpod_entrypoint_20`/`26`: lost arg1 to `_ncpoducam_entrypoint_3`, with a TLB miss at ~frame 5000 (`67c8e750`, merge pending).
  - A second fault occurs only in the NONMATCHING ROM, after frame 12,500, on the pre-fix tree. The bisect is not finished.
- 2026-12-05, Claude Opus op1 (diffemu triage of all 218 differ entries, and a new run; merged at `94eba484`; table WSL `tmp/diffemu/triage2.tsv`):
  - FIXED 148 functions in 132 commits. The bugs were these:
    - delay-slot values lost;
    - inverted conditions;
    - `bc1fl` select arms swapped;
    - incorrect arg/field/offset/stride;
    - missing args or incorrect prototypes;
    - lost returns;
    - incorrect constants/loop counts.
  - `func_80116684` is back to `GLOBAL_ASM` only (hand-written).
  - 83 ARTEFACT, with reasons: callee-written stack, aliasing, junk arg regs, callee truncation, NaN-only, unused returns.
  - Not reached: 8 functions whose original times out in the emulator.
  - `func_8002AD60`: only case `0xB` is fixed. Nobody reviewed the rest.
  - The NONMATCHING ROM builds and boots (frame 6000).
- 2026-12-05, bisect of the web port: if the port builds `src/core1/1E42810.c` or `1E39CE0.c` from NONMATCHING C, the game audio is all zeros (Node check). An audio agent has the task. Until the fix, the port excludes both files.
- 2026-12-05, Claude Opus ds2 (NONMATCHING audio silence, merged `bcff975f`):
  - FIXED `func_80022D1C`: it passed `&s16` to `func_80025084`, which writes a 16-byte event. The handlers read garbage, and no sequence played. diffemu did not see this bug, because its stubs never write through pointers.
  - FIXED `func_8002AD60` case `0xD`: volume `unk10/2` against `(unk10*2)/2`, so the voices were at half volume.
  - The second-loop and case `0xB` fixes of `func_8002BD40` were already in decomp from op1.
  - The Node audio peaks/RMS now agree with the matching build.
  - Lesson: callee writes through pointer args are a blind spot of diffemu.
