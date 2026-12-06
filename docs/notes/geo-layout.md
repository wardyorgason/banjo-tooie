# Banjo-Tooie model geo-layout: byte layout

Renderer Phase 0, task T7. Investigation only; no viewer code.
Sources: the decomp C in `src/core2/1EB5E70.c` and the extracted assembly in
`decomp-work/asm-ref/nonmatchings/core2/1EB5E70/`. All field offsets were read
from the assembly (cited as `asm`) and cross-checked against the C where the C
exists. Handlers that are still `#pragma GLOBAL_ASM` only, so their layout comes
from the asm alone, are marked **asm only** below:

- 0x01 sort (`func_800DC958`, `func_800DCB58`, `func_800DCD10`)
- 0x03 load DL (`func_800DD024`)
- 0x05 skinning (`func_800DD07C`)
- 0x0C selector (`func_800DD56C`)
- 0x0D box, variant 0 (`func_800DDC28`)
- 0x0E sphere, variant 0 (`func_800DDDC4`)
- 0x12, 0x15, 0x16, 0x18 (`func_800DD728`, `func_800DE0D8`, `func_800DDB38`,
  `func_800DD998`)

Every other handler has C in `src/core2/1EB5E70.c` (some as a NONMATCHING block);
its offsets agree with the asm.

All offsets are from the start of the command (the pointer the walker passes in
`a1`). "child" means a signed byte offset relative to that command, to be added
to the command address.

## 1. The walker

`func_800DE2A4` (`src/core2/1EB5E70.c:955-963`;
`asm-ref/nonmatchings/core2/1EB5E70/func_800DE2A4.s:11-25`):

```c
while (TRUE) {
    table[cmd->unk0](ctx, cmd);       /* unk0 at +0x0, s32 */
    if (cmd->unk4 == 0) break;        /* unk4 at +0x4, s32 */
    cmd = (u8 *)cmd + cmd->unk4;
}
```

- `+0x0` s32: command id, scaled by 4 into the handler table (`func_800DE2A4.s:12-19`).
- `+0x4` s32: byte offset to the next command in this chain; 0 ends the chain
  (`func_800DE2A4.s:21-25`). This is a *flat* chain, not a tree: children are
  reached only by the handlers recursing into `func_800DE2A4`.
- The handler table is `D_8012CF8C`, loaded from `D_80123198[variant]` by
  `func_800DF4B0` (`src/core2/1EB5E70.c:1498-1500`;
  `func_800DF4B0.s:3-5`). `D_80123198` is at ROM 0x1EFCA88 and holds three
  addresses: 0x8012306C (unscaled), 0x801230D0 (scaled), 0x80123134
  (scaled+translated). The tables are 25 words each at ROM 0x1EFC95C, 0x1EFC9C0,
  0x1EFCA24 (verified by reading the ROM). Variant 0 is selected by
  `func_800DF4B0(0)` (the reset path, `1EB5E70.c:1015`); variants 1 and 2 are set
  from `1E97EF0.c:168` and `1E995C0.c:93` / `gc/mapsects.c:1028`.

### Handler table (fact, read from the ROM)

| id | variant 0 | variant 1 | variant 2 |
|---|---|---|---|
| 0x00 | func_800DC634 | func_800DC740 | func_800DC84C |
| 0x01 | func_800DC958 | func_800DCB58 | func_800DCD10 |
| 0x02 | func_800DCF48 | func_800DC628 (nop) | func_800DC628 (nop) |
| 0x03 | func_800DD024 | func_800DD024 | func_800DD024 |
| 0x04 | func_800DC61C (nop) | nop | nop |
| 0x05 | func_800DD07C | func_800DC628 | func_800DC628 |
| 0x06 | func_800DD19C | func_800DD19C | func_800DD19C |
| 0x07 | func_800DD1C0 | func_800DD1C0 | func_800DD1C0 |
| 0x08 | func_800DD214 | func_800DD2E8 | func_800DD37C |
| 0x09 | func_800DC61C (nop) | nop | nop |
| 0x0A | func_800DD410 | func_800DD4AC | func_800DD504 |
| 0x0B | func_800DC61C (nop) | nop | nop |
| 0x0C | func_800DD56C | func_800DD56C | func_800DD56C |
| 0x0D | func_800DDC28 | func_800DDD14 | func_800DDD14 |
| 0x0E | func_800DDDC4 | func_800DDF14 | func_800DDFA0 |
| 0x0F | func_800DE03C | func_800DE03C | func_800DC628 (nop) |
| 0x10 | func_800DCEC8 | func_800DCEC8 | func_800DCEC8 |
| 0x11 | func_800DD65C | func_800DD65C | func_800DD65C |
| 0x12 | func_800DD728 | nop | nop |
| 0x13 | func_800DC628 (nop) | nop | nop |
| 0x14 | func_800DC628 (nop) | nop | nop |
| 0x15 | func_800DE0D8 | nop | nop |
| 0x16 | func_800DDB38 | nop | nop |
| 0x17 | func_800DE1C4 | nop | nop |
| 0x18 | func_800DD998 | nop | nop |

`func_800DC61C` and `func_800DC628` are empty (`src/core2/1EB5E70.c:167-170`).
Commands 0x00-0x11 are the live ones the plan lists; 0x12-0x18 are extra
multi-DL / callback variants used by the model DLs, not the geo layout, so a
geo walker only needs 0x00-0x11.

## 2. Command fields

Every row is `asm`; the C in `1EB5E70.c` has the same offsets where it exists.

### 0x00 billboard — `func_800DC634` (asm: `func_800DC634.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x0 | s32 | s | command id | `func_800DE2A4.s:12` |
| 0x4 | s32 | s | next-command offset | `func_800DE2A4.s:21` |
| 0x8 | s16 | s | child offset; 0 = no child | `func_800DC634.s:6,52` |
| 0xA | s16 | s | pitch flag: 0 = apply camera pitch | `func_800DC634.s:20-22` |
| 0xC,0x10,0x14 | f32 x3 | | local position | `func_800DC634.s:30-37` |

Emits `G_MTX` (0xDA380002), recurses into the child, emits `G_POPMTX`
(0xD8380002) (`func_800DC634.s:41-64`). Variants 0x00 in table 1/2 scale the
position first (`func_800DC580` / `func_800DC5BC`).

### 0x01 sort — `func_800DC958` (asm: `func_800DC958.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8,0xC,0x10 | f32 x3 | | point A | `func_800DC958.s:22-23` |
| 0x14,0x18,0x1C | f32 x3 | | point B | `func_800DC958.s:26-27` |
| 0x20 | s8 | s | matrix index, used when 0x21 & 2 | `func_800DC958.s:14` |
| 0x21 | u8 | u | flags: 1 = cull side, 2 = has matrix | `func_800DC958.s:6,9,28-30,60` |
| 0x22 | s16 | s | child when dot < 0 | `func_800DC958.s:88-93,104-109` |
| 0x24 | s32 | s | child when dot >= 0 | `func_800DC958.s:72-79,110-116` |

The handler computes the side of the viewer plane and recurses into one child,
or both in the flag-0 path (`func_800DC958.s:96-133`).

### 0x02 bone — `func_800DCF48` (asm: `func_800DCF48.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | u8 | u | child offset; 0 = none | `func_800DCF48.s:33-38` |
| 0x9 | s8 | s | matrix index, only if `D_8012C968` set | `func_800DCF48.s:10-13` |

Emits `G_MTX`/`G_POPMTX` around the child (`func_800DCF48.s:20-53`).

### 0x03 load DL — `func_800DD024` (asm: `func_800DD024.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | display-list index into the DL block | `func_800DD024.s:6,12` |

Emits `G_DL` (0xDE000000) to `D_8012C960 + (index << 3) + 8`
(`func_800DD024.s:12-19`). See section 3.

### 0x05 skinning — `func_800DD07C` (asm: `func_800DD07C.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | first DL index | `func_800DD07C.s:18,22` |
| 0xA | s16 | s | number of DLs | `func_800DD07C.s:32,35` |
| 0xC.. | s16 x n | s | further DL indices | `func_800DD07C.s:46,54` |

Emits one `G_MTX` + `G_DL` pair per entry (`func_800DD07C.s:40-58`). The two
DL fields are 0x8 (first) and 0xA (count).

### 0x06 branch — `func_800DD19C` (asm: `func_800DD19C.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s32 | s | child offset (always recurses) | `func_800DD19C.s:4-6` |

### 0x07 load DL — `func_800DD1C0` (asm: `func_800DD1C0.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0xA | s16 | s | display-list index into the DL block | `func_800DD1C0.s:10,13` |

Note: the index is at **0xA**, not 0x8. `func_800DD1C0.s:10` loads 0xA; the
address is `D_8012C960 + (index << 3) + 8` (`func_800DD1C0.s:13-16`).

### 0x08 LOD — `func_800DD214` (asm: `func_800DD214.s`; scaled/translated variants read the same offsets)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | f32 | | far distance squared | `func_800DD214.s:42-43` |
| 0xC | f32 | | near distance squared | `func_800DD214.s:36-37` |
| 0x10,0x14,0x18 | f32 x3 | | centre | `func_800DD214.s:27` |
| 0x1C | s32 | s | child offset | `func_800DD214.s:5,48-51` |

Recurses into the child when `near² < d <= far²` (`func_800DD214.s:36-48`). If
`D_8012CA38.unk0` (set by `func_800DF574`, `1EB5E70.c:1521`) is nonzero, it
counts frames and fires once at that frame instead (`func_800DD214.s:10-23`).
A viewer that always picks the child matches the distance branch.

### 0x0A reference point — `func_800DD410` (asm: `func_800DD410.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | index passed to `func_800DC028` | `func_800DD410.s:38` |
| 0xA | s16 | s | matrix index (if `D_8012C968`) | `func_800DD410.s:14` |
| 0xC,0x10,0x14 | f32 x3 | | local point | `func_800DD410.s:22` |

### 0x0C selector — `func_800DD56C` (asm: `func_800DD56C.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | number of entries in the array | `func_800DD56C.s:23,26,38` |
| 0xA | s16 | s | state index into `D_8012C850` (60 entries) | `func_800DD56C.s:10-18` |
| 0xC.. | s32 x n | s | child offsets (or a bitmask array) | `func_800DD56C.s:29,37,44` |

State 0 or an empty table does nothing (`func_800DD56C.s:17-20`). State > 0:
takes entry `count-1` (`func_800DD56C.s:21-33`). State < 0: walks the 0xC array
for `count` iterations, taking every entry whose bit is set in `-state`
(`func_800DD56C.s:34-55`). `D_8012C850` is set by `func_800DF744` /
`func_800DF7C4` (`1EB5E70.c:1595,1628`) and `func_800DF33C` (`1EB5E70.c:1398`).
A viewer should default to state 0 = draw nothing, or pick state 1.

### 0x0D box frustum test — `func_800DDC28` (asm: `func_800DDC28.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8,0xA,0xC | s16 x3 | s | min corner | `func_800DDC28.s:14-21` |
| 0xE,0x10,0x12 | s16 x3 | s | max corner | `func_800DDC28.s:24-39` |
| 0x14 | s16 | s | child offset; 0 = none | `func_800DDC28.s:5,55-58` |

The child is at **0x14** (`func_800DDC28.s:55`), after both corners.

### 0x0E sphere frustum test — `func_800DDDC4` (asm: `func_800DDDC4.s`; `func_800DDF14`/`func_800DDFA0` are the scaled variants)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8,0xA,0xC | s16 x3 | s | centre | `func_800DDDC4.s:15,43-44` |
| 0xE | s16 | s | radius | `func_800DDDC4.s:20-27` |
| 0x10 | s16 | s | child offset; 0 = none | `func_800DDDC4.s:33,78-83` |
| 0x12 | s16 | s | matrix index; -1 = none | `func_800DDDC4.s:7,10` |

The child is at **0x10**; the scaled variants `func_800DDF14`/`func_800DDFA0`
read the same 0x8/0xE/0x10 (`src/core2/1EB5E70.c:841-870`).

### 0x0F zone visibility — `func_800DE03C` (asm: `func_800DE03C.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | child offset; 0 = none | `func_800DE03C.s:36-40` |
| 0xA | u8 | u | zone id passed to `_dbzone_entrypoint_0` | `func_800DE03C.s:6,10` |
| 0xB | u8 | u | flags: 1 = draw when outside, 2 = draw when inside | `func_800DE03C.s:14-16,21-23` |
| 0xC | u8 | u | zone slot passed to `_glzone_entrypoint_3` | `func_800DE03C.s:29-33` |
| 0xD.. | bytes | | zone key read by `_dbzone_entrypoint_0` | `func_800DE03C.s:11` |

The child is at **0x8** (`func_800DE03C.s:36`). The zone key starts at 0xD and
is handed straight to the zone manager; its length is the zone manager's.

### 0x10 mip-setup DL select — `func_800DCEC8` (asm: `func_800DCEC8.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s32 | s | 1 = mip DL at base+0x68, 2 = base+0 | `func_800DCEC8.s:2-8,23-33` |

Emits `G_DL` to `D_8012C820 + 0x68` (value 1) or `D_8012C820 + 0` (value 2).

### 0x11 load DL with vertex callbacks — `func_800DD65C` (asm: `func_800DD65C.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | display-list index into the DL block | `func_800DD65C.s:35,42` |
| 0xA | s16 | s | matrix index | `func_800DD65C.s:6,9` |
| 0xC | s16 | s | callback argument (vertex buffer) | `func_800DD65C.s:21,32` |
| 0xE | s16 | s | flags: bit 0 = run vertex lighting callback | `func_800DD65C.s:10-19` |

Emits `G_DL` to `D_8012C960 + (index << 3) + 8` (`func_800DD65C.s:42-49`).

### 0x12 / 0x18 multi-DL with callbacks — `func_800DD728` / `func_800DD998`

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | first DL index | `func_800DD728.s:72,81` |
| 0xA | s16 | s | count | `func_800DD728.s:84` |
| 0xC.. | s16 x2 | s | (DL index, callback arg) pairs | `func_800DD728.s:83-85,92-99` |
| 0x2C | s16 | s | callback arg (matrix) | `func_800DD728.s:14,18` |
| 0x2E | s16 | s | flags: bit 0 = vertex callbacks | `func_800DD728.s:25-28` |

0x18 is the same shape terminated by a 0 DL index instead of a count
(`func_800DD998.s:13-96`). Not part of the geo tree; a geo walker can skip them.

### 0x15 — `func_800DE0D8` (asm: `func_800DE0D8.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0xA | s16 | s | count | `func_800DE0D8.s:16,20` |
| 0xC.. | s16 x2 | s | (matrix index, callback arg) pairs, 4 bytes each | `func_800DE0D8.s:32,42` |

### 0x16 — `func_800DDB38` (asm: `func_800DDB38.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8.. | s16 | s | DL index list, terminated by 0 | `func_800DDB38.s:30,45` |

Each index addresses `D_8012C960 + (index << 3) + 8` (`func_800DDB38.s:31-36`).

### 0x17 — `func_800DE1C4` (asm: `func_800DE1C4.s`)

| off | width | sign | meaning | cite |
|---|---|---|---|---|
| 0x8 | s16 | s | matrix index | `func_800DE1C4.s:6,9` |
| 0xA | s16 | s | vertex callback arg A | `func_800DE1C4.s:22,25` |
| 0xC | s16 | s | vertex callback arg B | `func_800DE1C4.s:25,28` |
| 0xE | s16 | s | flags: bit 0 = run callbacks | `func_800DE1C4.s:13-20` |

Emits no `G_DL`; it only runs the lighting callbacks.

## 3. DL index to DL block address

The three DL commands (0x03, 0x07, 0x11) all compute the target the same way:

```
target = D_8012C960 + (index << 3) + 8
```

`func_800DD024.s:12-15`: `sll $t8, $t7, 3; addu $a0, $t6, $t8; addiu $a0, $a0, 8`.
`func_800DD1C0.s:13-16` and `func_800DD65C.s:42-46` are identical. So DL
*index* `n` starts at byte `8 + 8n` from `D_8012C960`, i.e. index 0 is at
`D_8012C960 + 8`. `D_8012C960` is the base of a Gfx array (8 bytes per command,
`Struct_8012C960` in `src/core2/1EB5E70.c:32-36`), set by `func_800DF4A4`
(`src/core2/1EB5E70.c:1492-1494`; `func_800DF4A4.s:2-4`).

**Confirmed against the ROM (was a guess):** `D_8012C960` is the display-list
block at `ModelBin + 0x0C`, and the `+8` skips the block's 8-byte header.
`func_800DF4A4` has no caller in the decomp, so the base could not be traced to
a `ModelBin` field from C alone; the ROM check below settles it:

- The word at `ModelBin+0x0C` is a **command count** (model 0x05DC: 0x18 = 24),
  followed by a zero word; the first G command is at `+0x0C+8`.
- Over all 1,145 models, every one of the 24,833 DL nodes (0x03/0x07/0x11) has
  `0x0C + 8 + 8n` inside the asset and starting with a valid F3DEX2 opcode
  (24,833/24,833). Without the `+8` only 23,753/24,833 do, so the `+8` is real.
- The mip selector 0x10 uses the same block with `+0` and `+0x68`
  (`func_800DCEC8.s:17-22,30-32`); `0x68 = 0x8 + 12*8` is 12 commands past the
  first DL, consistent with the same header.

So for a viewer: `first_gfx = model + *(u32 *)(model + 0x0C) + 8 + 8*index`.

## 4. Walk over every magic-0xB model

Script: `walk.py` (scratchpad), read from
`/home/ward/source/bt-bench/workers/gate/decompressed.us.z64` in place.
The walker used: geo layout at `ModelBin+0x04`; chain via `+0x4` until 0;
children per the field table above (0x0C handled as a `count` array at 0xC).

| measure | result |
|---|---|
| models with magic 0xB | 1,145 |
| walks that finished cleanly | **1,145** |
| walks that did not | **0** |
| geo commands walked in total | 50,236 |
| highest command id seen | 0x18 |

Failing ids: none. Every chain ended at `unk4 == 0` inside the asset, and every
child offset landed inside the asset.

Command id census over the whole walk (fact):

| id | count | id | count |
|---|---|---|---|
| 0x00 | 197 | 0x0A | 553 |
| 0x01 | 218 | 0x0C | 705 |
| 0x02 | 4,840 | 0x0D | 15,017 |
| 0x03 | 19,646 | 0x0F | 748 |
| 0x08 | 44 | 0x10 | 420 |
| 0x11 | 5,187 | 0x16 | 684 |
| | | 0x18 | 1,977 |

No 0x04/0x05/0x06/0x07/0x09/0x0B/0x12-0x15/0x17 appears in a geo tree in the
retail ROM. A walker therefore only needs 0x00, 0x01, 0x02, 0x03, 0x08, 0x0A,
0x0C, 0x0D, 0x0F, 0x10 and 0x11; the rest can be no-ops.

## 5. Worked example — model id 0x05DC

First DL node found by the walk:

```
model 0x05DC, asset size 0x59C
  ModelBin+0x04 geo layout = 0x590
  ModelBin+0x08 texture    = 0x50
  ModelBin+0x0C DL block   = 0x280   (word there = 0x00000018 = 24 commands)
  ModelBin+0x10 vertex     = 0x3F8
  geo command at asset+0x590: id 0x03 (load DL), index 0
  target = 0x280 + 8 + 8*0 = asset+0x288
```

The first 16 bytes at asset+0x280, which is the DL block start:

```
asset+0x280: 00000018 00000000    <- header: count 24, then 0
asset+0x288: D9C0FFFB 00000000    <- first G command (G_GEOMETRYMODE, op 0xD9)
```

`D9C0FFFB` is a valid F3DEX2 `G_GEOMETRYMODE` (opcode 0xD9). The rule
`0x0C + 8 + 8n` lands exactly on it; `0x0C + 8n` would land on the count word
`0x00000018`, which is not a G command. So the `+8` is confirmed, and with it
the guess that `D_8012C960` is the `ModelBin+0x0C` block.
