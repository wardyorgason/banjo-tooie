# Banjo-Tooie modern renderer: findings and phased plan

- **Date:** 2026-12-05
- **Type:** investigation only. The investigation did not change code.

## Goal

The goal comes from the owner:

- The game code calls a modern renderer directly.
- In the end state, the game uses no N64 display lists at run time.
- The renderer has one API.
- The renderer has two backends: native (OpenGL or Vulkan) and web (WebGL2 now, WebGPU later).

## Sources

The investigation read these sources:

- The decomp C: `C:\Users\wardy\source\banjo-tooie\src`, `include`.
- The extracted asm and assets (WSL, read only): `/home/ward/source/bt-bench/workers/gate/{asm,assets}`.
- The scratch scripts (WSL): `/home/ward/source/bt-bench/tmp/render-plan/{opc.py,assets.py,models.py,calls.py}`. To get the counts again, run these scripts again.

## Labels

| Label | Meaning |
|---|---|
| Fact | We checked it in the code or the data. |
| Guess | We did not check it. |

Each guess has the label "Guess".

---

## 0. Summary

1. The rendering code is very centralised. The engine writes GBI words in about 62 functions. Overlays write almost no GBI words.
2. Code does not build most of the geometry. The geometry is in display lists inside 1,115 model assets (978,569 Gfx commands, about 500,000 triangles).
3. The microcode is stock F3DEX2 (NoN, fifo). The game has no custom Rare graphics microcode. It has no S2DEX.
4. The set of RDP states is very small. Models use 8 combiners, 2 othermode-L words, 2 othermode-H words and 6 geometry modes. One uber-shader covers them.
5. The framebuffer tricks are few, and we know them all:
   - a frame copy (pause/freeze),
   - a 160x128 render target (jiggy puzzle game),
   - a read of the frame as a texture (bubble),
   - CPU pixel writes,
   - CPU depth reads (lens-flare occlusion).
6. Skeletal animation is on the CPU. The engine loads one matrix for each bone into the display list. A "skinning" geo command uses the F3DEX2 vertex-cache trick across two matrices. Some models use a palette of bone matrices in segment 5.
7. Recommendation: write one decoder for the F3DEX2 subset, and use it in two ways:
   - First as a run-time stepping stone. It replaces GLideN64 in the current port and gives a first picture.
   - Then as the core of the offline model converter.
   - Then replace the functions that write GBI words with direct renderer calls, one function at a time.
8. Backend recommendation: a thin API of our own (`bt_gfx.h`) over sokol_gfx (zlib licence).
   - sokol_gfx gives WebGL2, WebGPU, GL 3.3/GLES3, Metal and D3D11 from one C API.
   - Keep the API thin. Then wgpu-native or SDL_GPU (Vulkan) can replace sokol_gfx later.

---

## 1. Where code builds display lists

### 1.1 Counts for each area

This table gives the uses of GBI macros in C (`grep gSP*/gDP*` in `src/`):

| Area | gSP* | gDP* | Files with macros | `words.w0/w1` raw writes | Files that mention `Gfx` |
|---|---|---|---|---|---|
| boot | 0 | 0 | 0 | 0 | 0 |
| core1 | 1 | 1 | 1 | 40 | 6 |
| core2 | 68 | 70 | 10 | 225 | 17 |
| overlays | 9 | 11 | 2 | 68 | 5 |

This table gives the GBI opcode constants that `lui` builds in the asm of all functions (`asm/nonmatchings`, 9,328 functions; script `opc.py`):

| Area | Opcode `lui`s | Functions that emit GBI |
|---|---|---|
| core1 | 2 | 2 |
| core2 | 328 | 49 |
| overlays | 73 | 11 |

Note: `opc.py` counts only the opcodes 0xD6-0xFE. It does not count G_VTX (0x01) and G_TRI1/2 (0x05/0x06). Guess: they add fewer than 30 sites.

The most common opcodes in code:

| Opcode | Count |
|---|---|
| G_RDPPIPESYNC | 41 |
| G_SETTILE | 39 |
| G_RDPLOADSYNC | 29 |
| G_DL | 29 |
| G_SETTIMG | 28 |
| G_SETOTHERMODE_H | 24 |
| G_SETTILESIZE | 24 |
| G_MTX | 20 |
| G_MOVEWORD (segments) | 19 |
| G_LOADTILE | 16 |
| G_POPMTX | 14 |
| G_TEXRECT | 12 |

Static display lists in data:

- The data has about 260 `G_ENDDL` words. All of them are in core data.
- 247 of them are in `asm/data/core2/1EF5290.data.s`.
- Overlay data has no static display lists.

Conclusion (fact): the GBI surface on the code side is small. About 62 functions write GBI words. The asset display lists are the large part.

### 1.2 Top functions that write GBI words (asm opcode count)

| Function | File | Count | Purpose |
|---|---|---|---|
| `func_800AF614` | `src/core2/1E88E90.c` | 77 | Sprite texture load (ImageStruct frame, CI4/CI8 TLUT, RGBA). |
| `func_800B62CC` | `src/core2/1E8F430.c:340` | 46 | Sprite/glyph draw (texture rectangles). |
| `func_800B81CC` | `src/core2/1E91790.c:181` | 34 | Text: draw one character. |
| `func_80800000_scradar` | overlay sc/radar | 24 | Radar/minimap. |
| `func_800DE498` | `src/core2/1EB5E70.c:1131` | 22 | Model render entry (modelRender_draw). |
| `chbubble_entrypoint_0` | `src/overlays/ch/bubble.c` | 21 | Bubble lens: reads the framebuffer as a texture. |
| `func_800E1DF4` | `src/core2/1EBB4F0.c:189` | 13 | ImageStruct (billboard sprite) setup. |
| `func_800A5EC4` | `src/core2/1E7F6A0.c:93` | 12 | Actor-side draw helper. Guess: shadow. |
| `func_800C0BC0` | `src/core2/1E99980.c:494` | 11 | copy_framebuffer. |

### 1.3 Main graphics helpers

| Role | Functions | Evidence |
|---|---|---|
| Per-frame buffers | `GraphicsBuffers { Gfx* gfx; Mtx* mtx; }` | `include/common.h:226-229`. Used in 45 C files. |
| Buffer sizes | Gfx 0x76C0 (3,800 cmds), Mtx 0x12C00 (1,200 mtx), Vtx 0x1AE0 (430 vtx), each double-buffered | `src/core1/1E31B40.c` `func_8001A3A0` |
| Float matrix stack | `mlMtxApply` (to N64 Mtx), `mlMtxPop`, `mlMtx_push_translation`, `mlMtxRotYaw/Pitch/Roll`, `mlMtxScale`, `mlMtxGet` | `src/core1/mlmtx.c:14-398` |
| Camera / projection | `func_800E44FC` (perspective, view in G_MTX_PROJECTION), `func_800E42F0` (ortho for 2D), `func_800E4640` | `src/core2/1EBCFC0.c:374-501` |
| Frame setup | `func_800E7E70` (init DL `D_80123340`, depth image, Z clear by fill, colour image, scissor), `func_800E7EF4` (end DL) | `src/core2/1EC1380.c:33-145` |
| Scissor | `func_800E7A90`, `func_800E7DAC` | `src/core2/1EC1380.c:33,96` |
| Fill rectangles | `func_800BC580`, `func_800BC5B0` | `src/core2/1E95650.c` |
| Model draw | `func_800DE448` (wrapper) -> `func_800DE498` | `src/core2/1EB5E70.c:1030-1385` |
| Geo-layout walker | `func_800DE2A4` + 3 tables of 25 handlers | `1EB5E70.c:955`; tables `D_8012306C`, `D_801230D0`, `D_80123134` in `1EF5290.data.s` |
| Default actor draw | `func_80101870`, `func_801018A4` | `src/core2/1EDAEA0.c:137-145` |
| Sprites | `func_800AF614`, `func_800E1DF4`, `func_800E2180`, `func_800E204C`, `func_800E22F0` | `1E88E90.c`, `1EBB4F0.c` |
| Text | `func_800B81CC`, `graphics_drawChar`, `func_800B8E28`, `graphics_setText*` | `src/core2/1E91790.c:181-445` |
| Asset cache | `asset_load` | `src/core2/1EAF950.c:349` |

The actor draw callbacks are in the ActorData field `unk14_func` (`include/common.h:239`). The overlay data has these pointers (fact, `asm/data/overlays`):

- `func_80101870` 366 times, `func_801018A4` 77 times (default model draw).
- `func_8010A730` 82 times (empty draw).
- Others: `func_80107C2C` 733, `func_80105834` 601, `func_80108ED0` 258. Guess: these are other callback fields, not draw callbacks.

Overlays call these functions directly (asm `jal`):

| Function | Calls |
|---|---|
| `func_800DE448` | 41 |
| `func_800DE498` | 19 |
| `func_800B8E28` | 6 |
| `graphics_drawChar` | 3 |
| `func_800AF614` | 2 |

Thus the overlays draw through core2.

---

## 2. Display lists inside assets

### 2.1 Asset table

- The table is a set of 4-byte words at `D_8011B900` in the ROM.
- Each word is `offset << 6 | flags(2 bits) << 4 | type(4 bits)` (`src/core2/1EAED30.c:196-260`).
- The data starts at `assets_ROM_START + 0xD9A4` (`1EAED30.c:354`).
- The table has 0x3666 = 13,926 entries (`1EAED30.c:203-206`).
- The compression is raw deflate after a 2-byte header. Fact: 2,330 of 2,375 test decompressions skip 2 bytes. The rest are stored, with no compression.

This table gives the count for each type (script `assets.py`; fact). The first 2 entries are header words.

| Type | Count | Bytes (compressed) | Meaning |
|---|---|---|---|
| 0 | 1,145 (1,115 with magic 0x0000000B) | 14.7 MB | Models (`ModelBin`, `include/AssetStructs.h:22-37`). |
| 6 | 1,231 | 3.8 MB | Guess: ImageStruct sprites (they embed DLs, see 2.4). |
| 3 | 7,270 | 7.1 MB | Guess: animations or text. |
| 7, 9, 10, 2, 8 | 246, 145, 235, 59, 3 | | Not identified. Type 10 goes to `_gldbDll_entrypoint_0`. |
| empty | 3,594 | 0 | |

### 2.2 Model format (`ModelBin`, magic 0xB, close to Banjo-Kazooie)

The header offsets (fact, from `func_800DE498`, `1EB5E70.c:1156-1217`):

| Offset | Contents |
|---|---|
| 0x04 | geo layout |
| 0x08 | texture setup |
| 0x0A | flags (`unkA`) |
| 0x0C | display-list setup |
| 0x10 | vertex setup |
| 0x18 | animation/bone data |
| 0x20 | zone data |
| 0x28 | `dbanim` data |
| 0x2C | an extra block that the game registers at load (`1EAF950.c:410-419`) |
| 0x38 | vertex-mod data |

The engine sets these segments before the model walk (fact):

| Segment | Points to | Where |
|---|---|---|
| 1 | Vertex array (vertex setup + 0x18) | `1EB5E70.c:1225` |
| 2 | Texture data (texture setup + count*8 + 8) | `1EB5E70.c:1226` |
| 3 | Render-mode table (`D_80122DC8[zbuffer]`, opaque or translucent set) | `1EB5E70.c:1251-1255` |
| 5 | Bone matrix palette (flag 0x40) | `1EB5E70.c:1323-1330` |
| 6 | Mip tile setup DL (`D_80122DF0/EB0/F70`) | `1EB5E70.c:1256-1267,1331` |
| 7 | Face-culling DL (`RSPSegmentId`, `include/gfx.h:20`) | model DLs call it 1,658 times |
| 8 | Projection override DL | `1EBCFC0.c:496-514` |
| 9-15 | Animated texture frames | `1EB5E70.c:1227-1233` |

The model flags `unkA` (fact, 1,115 models):

| Flag | Models | Meaning |
|---|---|---|
| 0x0 | 763 | |
| 0x100 | 127 | CI4 mip LOD set, also external textures through `dbtex` |
| 0x10 | 66 | vertex lighting callbacks |
| 0x40 | 41 | bone palette |
| 0x2 | 40 | RGBA16 mip LOD |
| 0x4 | 39 | env map, LookAt |
| others | small | |
| 0x80 | | CI8 mip LOD |

The geo-layout commands (fact). The table `D_8012306C` has 25 slots. It has 3 variants: unscaled, scaled, and scaled+translated.

| Command | Meaning |
|---|---|
| 0x00 | billboard |
| 0x01 | sort (two children by plane) |
| 0x02 | bone |
| 0x03 | load DL |
| 0x05 | skinning |
| 0x06 | branch |
| 0x07 | load DL |
| 0x08 | LOD by distance |
| 0x0A | reference point |
| 0x0C | selector |
| 0x0D | box frustum test |
| 0x0E | sphere frustum test |
| 0x0F | zone visibility (`dbzone`) |
| 0x10 | mip-setup DL select |
| 0x11 | load DL with vertex callbacks |

The other commands are no-ops.

The use of top-level commands over all models:

| Command | Uses |
|---|---|
| 0x0D | 6,512 |
| 0x03 | 1,975 |
| 0x11 | 1,200 |
| 0x0F | 355 |
| 0x02 | 336 |
| 0x0C | 286 |
| 0x0A | 166 |
| 0x00 | 49 |
| 0x08 | 40 |
| 0x01 | 33 |

The census of the model display lists (script `models.py`, fact):

- 978,569 Gfx commands, about 499,797 triangles, 1,446,168 vertices.
- The largest model has 30,728 vertices. Guess: it is a level map.
- The G_DL targets: segment 3 (render mode) 27,060; segment 7 (culling) 1,658.
- The G_SETTIMG formats: RGBA16 62,352 (includes TLUT loads), CI (as 16b block loads) 59,645, RGBA32 1,783, IA 1,087.
- The texture headers give 11,227 textures. In the format field, CI4 is dominant (4,663). Then RGBA16, CI8, RGBA32, IA.
- Guess: the script read some entries incorrectly, because some format values are odd. Check them against the BK format.

The opcodes in the model display lists:

| Opcode | Count |
|---|---|
| G_TRI2 | 239,947 |
| G_SETTIMG | 124,867 |
| G_SETTILE | 97,113 |
| G_VTX | 80,397 |
| G_LOADBLOCK | 65,151 |
| G_LOADTLUT | 59,645 |
| G_GEOMETRYMODE | 52,112 |
| G_SETOTHERMODE_H | 41,164 |
| G_RDPPIPESYNC | 35,997 |
| G_SETCOMBINE | 30,566 |
| G_TEXTURE | 30,555 |
| G_DL | 28,718 |
| G_ENDDL | 26,830 |
| G_SETTILESIZE | 26,732 |
| G_TRI1 | 19,903 |
| G_RDPLOADSYNC | 11,232 |
| G_POPMTX | 4,212 |
| G_MTX | 1,907 |
| G_SETOTHERMODE_L | 1,024 |
| G_SETPRIMCOLOR | 266 |
| G_MOVEWORD | 160 |
| G_LOADTILE | 71 |

### 2.3 Changes to model data at run time

- The engine sets the segments for each draw (see the table above). Animated textures switch segments 9-15 (`func_800DB9FC`).
- The CPU writes the vertex colours every frame.
  - `func_8010F070` (`src/core2/1EE8860.c:45`) lights the vertices from the normals. It writes the colours into a copy of the vertices for each instance.
  - It runs from the vertex callbacks `D_8012CEC4` and from the callback sets `D_80123030`.
- The CPU changes the vertex positions: `dbmorph` (`src/overlays/db/morph.c`), `dbvtxnormal`, and the "trangler" callback (`_trangler_entrypoint_0`).
- A vertex set for one instance can replace the vertex set of the asset (`p->unk1C` in `func_800DE498`).
- The CPU changes the palettes: `dbpalette` (`src/overlays/db/palette.c`).
- Some textures come from other assets: `dbtex` loads asset 0x1EF6+n (`src/overlays/db/tex.c`).

### 2.4 Sprites (ImageStruct, guess: asset type 6)

- The header is `ImageStruct` (`include/AssetStructs.h:5-20`). It gives the frames, the palette offset, the texture offset and the DL offset.
- `func_800E2180` sets segment 2 (texture) and segment 1 (vertices). Then it calls a DL inside the asset (`1EBB4F0.c:253-271`). Thus sprites also have display lists inside them.

### 2.5 What an offline converter needs

1. A reader for the asset table, and deflate with the 2-byte header. All reads are big-endian.
2. A ModelBin parser for these parts:
   - the geo layout (16 live commands),
   - the DL setup, the vertex setup and the texture setup,
   - the bone data, the zone data and the anim-texture data.
3. A decoder for the F3DEX2 subset, with a 32-entry vertex cache and a matrix stack.
   - It must follow G_DL into segments 3, 6 and 7.
   - It must record the current matrix at each G_VTX, for skinning (see section 6).
4. A material key with these parts:
   - the combiner (8 values),
   - the render-mode slot (segment-3 index),
   - the texture tile setup (format, size, wrap/mirror/clamp, mask, shift, tile size),
   - the TLUT,
   - the geometry mode (6 values),
   - the mip set.
5. A texture decoder for CI4, CI8 with RGBA16 TLUT, RGBA16, RGBA32, IA8/IA16, I4/I8. If `dbpalette` or animated palettes change a CI texture, keep it as index + palette.
6. The output:
   - one mesh for each "load DL" geo node, with indexed triangles in groups by material,
   - the geo tree, with submesh ids in place of the DL references.
7. The format: a small binary format of our own for the game. An optional glTF export, for viewing and testing.
8. The licence and the ROM: the converter reads the owner's ROM at install time. Do not ship converted assets.

---

## 3. Microcodes

Facts (`src/core1/1E2B840.c`):

- Graphics: `gspF3DEX2_NoN_fifo` for task type GFX_3D (`1E2B840.c:158-169`).
- Line microcode: `gspL3DEX2_fifo` for task type GFX_LINE (`1E2B840.c:176-187`).
  - Guess: the game does not use it.
  - The task queue (`src/core1/1E31B40.c:71-99`) builds only type 0 (audio), 1 (gfx) and 7 (disable).
- The link includes `gspF3DEX2_fifo` (`symbol_addrs.us.txt:50`), but the C does not use it.
- Audio: `n_aspMain` (`1E2B840.c:145-156`).
- The game has no S2DEX. 2D uses texture rectangles. The game has no custom Rare graphics microcode.

The ucode address:

- The matching map puts `gspF3DEX2_NoN_fifoTextStart` at 0x80039120.
- The NM map in `workers/nmfix1/build/us-nm` puts it at 0x80034C80.
- Guess: 0x800333A0 in the earlier logs is the same symbol in a different NM layout.

---

## 4. The RDP state that the game uses

### 4.1 Models (fact, all 1,115)

The combiners (2-cycle). This table gives all 8 values:

| Words | Cycle 1 colour | Cycle 1 alpha | Uses |
|---|---|---|---|
| FC129804 3F15FFFF | lerp(PRIM, TEXEL0, ENV) | TEXEL0*SHADE | 21,309 |
| FC62FE04 3F15F9FF | lerp(PRIM, 1, ENV) | SHADE | 5,319 |
| FC269804 1F14FFFF | lerp(TEXEL0, TEXEL1, LOD_FRAC) | TEXEL0*SHADE | 3,449 |
| FC129604 3F15FFFF | lerp(PRIM, TEXEL0, ENV) | TEXEL0*PRIM | 258 |
| FC1299FF 3F15FE3F | lerp(PRIM, TEXEL0, ENV) | TEXEL0*SHADE | 160 |
| FC219804 1F14FFFF | lerp(TEXEL0, TEXEL1, PRIM) | TEXEL0*SHADE | 56 |
| FC62FE04 3F15F7FF | lerp(PRIM, 1, ENV) | PRIM | 10 |
| FC269604 1F14FFFF | lerp(TEXEL0, TEXEL1, LOD_FRAC) | TEXEL0*PRIM | 5 |

Cycle 2 is nearly always `COMBINED*SHADE`, with alpha `COMBINED*ENV`. The engine sets PRIM (tint) and ENV (mix and fade alpha) for each draw (`1EB5E70.c:1244-1245`). One uber-shader with a few switches covers all models.

- Othermode L in models: only `E2001E01` (alpha compare on/off).
- Othermode H in models: only `E3001001` (TLUT on/off, RGBA16 palette).
- Geometry modes (6 values): smooth+shade; +fog (0x10000); +lighting+texgen (env map); +linear texgen; cull clear.
- The render modes come from the engine.
  - The engine has 8 tables of 116 two-command DLs (`D_8011B9B0`..`D_80121F30`, `1EF5290.data.s:15-7455`).
  - They have about 34 distinct `G_SETOTHERMODE_L` render-mode words: opaque, translucent, decal, alpha-test (coverage).
  - Each has a form with fog and a form without fog. The fog forms are the 2-cycle `G_RM_FOG_SHADE_A` forms 0xC8xxxxxx.
- Mip-mapping:
  - The segment-6 DLs `D_80122DF0` (RGBA16), `D_80122EB0` (CI8) and `D_80122F70` (CI4) set tiles 2-6 for a 32/16/8/4/2 mip chain.
  - They also set `G_TL_LOD` (`1EF5290.data.s:7477-7526`).
  - The combiner `lerp(TEXEL0, TEXEL1, LOD_FRAC)` blends the levels.
- Texture filter: we assume bilinear (N64 3-point). Guess: no models use point sampling. Check this in the census.

### 4.2 Engine code (fact, partial)

- Model walk: 2-cycle, `G_PM_1PRIMITIVE`, blend colour alpha 0x80, Z on/off for each draw (`1EB5E70.c:1240-1250`).
- Bubble: the combiners `FC2219FF FFFFFE38` and `FC109804 3FFDFFF8`, and the render mode `0C184A50` (`src/overlays/ch/bubble.c:82-100`).
- Sprites and text use TLUT CI4/CI8, texture rectangles and scissor.
- Fog colour: 10 G_SETFOGCOLOR sites in code.

### 4.3 How to collect the full set

The model census is offline, and it is complete for models.

1. Run the model census again (`models.py`).
2. For engine code, log each distinct state tuple at run time.
   The tuple is (combiner, othermode H, othermode L, geometry mode, render mode, texture format, tile flags).
3. Do the logging in the phase-A decoder (section 8).
4. Write one JSON line for each new tuple.
5. Play each world completely, one time.

For a faster first look, use the current web port:

1. Add the same logging to the GLideN64 adapter in the current web port (`send_dl` path).
2. Use this logging only for the census.

---

## 5. Framebuffer and depth tricks

| Trick | Where | What it needs |
|---|---|---|
| Frame copy to the depth-buffer memory and back (freeze frame for pause and scene change) | `func_800C0BC0` copy_framebuffer, `func_800C0F8C`, `func_800C0FD8` (`src/core2/1E99980.c:494-543`); callers through `func_800EA34C` in `1E80A70.c:693`, `gs/worldDll.c:229`, `gc/transitionDll.c:364,381` | Copy colour to a saved texture; draw it back. |
| Z clear by filling the depth buffer as a colour image | `func_800E7C28` (`src/core2/1EC1380.c:56-62`) | Normal depth clear. |
| Render to a 160x128 RGBA16 target | `func_800E80A0`..`func_800E81D0` (`src/core2/1EC1990.c`), `func_800A9828` (`src/core2/1E82660.c:413`) | Render target. Used by the jiggy puzzle game (`src/overlays/ch/jiggy/gamenew.c`). |
| CPU pixel writes into the framebuffer | `chjiggygamenew_entrypoint_2` (`gamenew.c:1345-1390`) copies left neighbour pixels | CPU access to a colour target, or replace the logic. |
| Previous frame as a texture (bubble lens) | `src/overlays/ch/bubble.c:84-87` reads 32x32 at (x,y) | Copy of the last frame as a texture. |
| CPU depth reads (lens flare / sun occlusion) | `func_800E81E0`, `func_800E82EC` (`src/core2/1EC1AD0.c:38-57,170`) through `func_8001A0C0` (`src/core1/1E31B40.c:59-61`); decodes N64 Z | Read a few depth samples, or an occlusion query. |
| Crash/debug screen writes to the framebuffer | `src/overlays/gz/public.c:60-91` | Debug text overlay only. |
| Depth buffer memory reused as overlay decompress scratch | `func_80019EC0` (`src/core1/1E319F0.c:31-36`) | Keep a CPU buffer of 0x21D80 bytes. Not graphics. |
| Transitions | `gc/transitionDll.c` draws models and uses `osViBlack` | Nothing special. |

The VI and the buffers (fact):

- The framebuffer is 304x228 RGBA5551 (`include/gfx.h:6-7`).
- There are two colour buffers of 0x21D80 and a third of 0x10EC0 (`src/core1/1E2C940.c:82-85`).
- The depth buffer is 0x21D80 (`1E31B40.c:47`).
- VI: custom 16-bit modes based on LPN1, gamma on, gamma dither on (`src/core1/1E2B840.c:383-420`).
- VI special features: dither filter on, gamma off, divot off (`1E2C940.c:164-166`).
- The flag for anamorphic widescreen is `widescreen_enabled` (`include/gfx.h:13`).

---

## 6. Animation and skinning

Facts:

- The CPU calculates the bone matrices.
  - `func_800ADCD0`/`func_800AE160` build the bone list.
  - `func_800ADE2C(list, bone)` returns one bone matrix (`src/core2/1E875C0.c` and neighbours).
- Geo command 0x02 (bone, `func_800DCF48`, `1EB5E70.c:392-407`) does these actions:
  1. It multiplies the bone matrix onto the float stack.
  2. It calls `mlMtxApply`.
  3. It does `gSPMatrix(PUSH|LOAD)`.
  4. It walks the children.
  5. It pops.
- Geo command 0x05 (skinning, `func_800DD07C`, `1EB5E70.c:438-455`; also `func_800DD728`, `func_800DD998`, `func_800DDB38`):
  - It draws the first DL with the current matrix. Then it loads the parent matrix and draws more DLs.
  - The triangles in the later DLs use vertex-cache entries from both matrices. This is the F3DEX2 vertex-cache skinning trick.
  - The converter must record the matrix for each cached vertex.
- Flag 0x40 (47 models):
  - `func_800AE598` writes all bone matrices into the Mtx buffer (`1E875C0.c:290`). Segment 5 points at them.
  - The model DLs load G_MTX from segment 5 (1,907 G_MTX in model DLs).
- The vertex colours and some positions are also CPU work (section 2.3).

Consequence:

- The new renderer needs a matrix palette for each draw (a bone index for each vertex).
- It also needs dynamic vertex streams for the colours and positions that the CPU changes.
- Later, GPU lighting and GPU morphing can replace the CPU work.

---

## 7. Renderer API proposal

### 7.1 Design rules

- A small C API in C99. No C++ on the game side.
- Only game-level concepts: meshes, materials, textures, matrices, draw calls, 2D quads, text, render targets.
- No GBI words in the API. Colours are RGBA8. Matrices are float 4x4.
- Retained resources (meshes, textures) and an immediate command list for each frame.
- The backend sorts and batches. The game code does not.

### 7.2 Header sketch (`bt_gfx.h`)

```c
typedef struct { uint32_t id; } BtTex, BtMesh, BtTarget, BtMaterial;

typedef enum { BT_FMT_RGBA8, BT_FMT_R8_INDEX, BT_FMT_PALETTE_RGBA8 } BtTexFormat;
typedef enum { BT_WRAP_REPEAT, BT_WRAP_MIRROR, BT_WRAP_CLAMP } BtWrap;
typedef enum { BT_BLEND_OPAQUE, BT_BLEND_ALPHA, BT_BLEND_ADD, BT_BLEND_DECAL, BT_BLEND_ALPHATEST } BtBlend;
typedef enum { BT_CC_TEX_PRIM_ENV, BT_CC_SHADE_PRIM_ENV, BT_CC_MIP_LERP, BT_CC_TEX1_PRIM_LERP, BT_CC_CUSTOM } BtCombiner;

typedef struct {
    BtCombiner combiner;
    BtBlend blend;
    uint8_t zTest, zWrite, cull, fog, lighting, texgen, alphaRef;
    BtTex tex0, tex1, palette;
    BtWrap wrapS, wrapT;
    float uvScale[2], uvOffset[2];
} BtMaterialDesc;

typedef struct {               /* one vertex, host order */
    int16_t pos[3]; uint8_t bone; uint8_t pad;
    int16_t uv[2];
    uint8_t rgbaOrNormal[4];
} BtVertex;

/* resources */
BtTex      bt_tex_create(int w, int h, BtTexFormat fmt, const void *pixels, int mipLevels);
void       bt_tex_update(BtTex t, const void *pixels);           /* palette anims, dynamic textures */
BtMaterial bt_material_create(const BtMaterialDesc *d);
BtMesh     bt_mesh_create(const BtVertex *v, int nv, const uint16_t *idx, int ni,
                          const uint16_t *submeshFirst, const BtMaterial *submeshMat, int nsub);
void       bt_mesh_update_vertices(BtMesh m, int first, int count, const BtVertex *v); /* CPU vertex mods */
BtTarget   bt_target_create(int w, int h, int withDepth);

/* frame */
void bt_frame_begin(int width, int height, int widescreen);
void bt_frame_end(void);
void bt_target_bind(BtTarget t);                 /* 0 = screen */
void bt_clear(const uint8_t rgba[4], int color, int depth);
void bt_scissor(int x, int y, int w, int h);
void bt_viewport(int x, int y, int w, int h);
void bt_camera(const float viewProj[16], float perspNorm);
void bt_fog(const uint8_t rgba[4], float nearZ, float farZ);
void bt_light(const float dir[3], const uint8_t col[4], const uint8_t amb[4]);

/* 3D */
void bt_draw_mesh(BtMesh m, int submesh, const float model[16],
                  const float *bonePalette, int nBones,
                  const uint8_t prim[4], const uint8_t env[4]);
void bt_draw_mesh_override(BtMesh m, int submesh, const float model[16], const BtMaterialDesc *ovr,
                           const uint8_t prim[4], const uint8_t env[4]);

/* 2D */
void bt_draw_quad(BtTex t, BtTex palette, float x, float y, float w, float h,
                  float s0, float t0, float s1, float t1, const uint8_t rgba[4], BtBlend b);
void bt_draw_fill(int x, int y, int w, int h, const uint8_t rgba[4]);

/* effects */
void bt_copy_screen_to_tex(BtTex dst);           /* freeze frame, bubble lens */
int  bt_read_depth(int x, int y, float *depth01, int nPoints);  /* lens flare; may be one frame late */
void bt_read_color(BtTarget t, void *rgba5551);  /* jiggy game CPU patch; slow path */
```

- Size guess: 30-40 functions.
- The float matrix stack of the game (`mlmtx.c`) gives its matrices directly to `bt_draw_mesh`.
- This path does not need `mlMtxApply` (N64 fixed-point `Mtx`).

### 7.3 Mapping to backends

| API part | WebGL2 / GLES3 / GL3.3 | WebGPU | Vulkan |
|---|---|---|---|
| Mesh | VBO + IBO, VAO | GPUBuffer (vertex, index) | VkBuffer |
| Texture, palette | `TEXTURE_2D` RGBA8 / R8 + 256x1 palette | GPUTexture | VkImage |
| Material | uber-shader + uniform block | pipeline per (blend, depth, cull) + uniforms | pipeline cache |
| Bone palette | UBO array (max 64 bones) | uniform/storage buffer | UBO/SSBO |
| Render target | FBO | render pass with texture | render pass |
| Copy screen | `glBlitFramebuffer` / copy to texture | `copyTextureToTexture` | `vkCmdCopyImage` |
| Depth read | WebGL2 cannot read depth directly: write depth to an R32F colour target in a small pass, then `readPixels` | copy depth to buffer, map async | copy to buffer |

The 2-cycle combiner becomes a fixed formula in one fragment shader. The 8 model combiners are small cases. The combiners from the engine code join after the census.

### 7.4 Backend layer: recommendation

| Option | Licence | Web | Native | Notes |
|---|---|---|---|---|
| **sokol_gfx** (recommended) | zlib | WebGL2, WebGPU | GL 3.3, GLES3, Metal, D3D11 | Header-only C. Emscripten first-class. `sokol-shdc` (MIT) compiles one GLSL source to GLSL ES, WGSL, MSL, HLSL. Guess: Vulkan backend not released yet; GL 3.3 is enough for this game. |
| bgfx | BSD-2 | WebGL2 (Emscripten) | GL, Vulkan, D3D, Metal | C++ core, large build, shaderc tool. WebGPU status uncertain (guess: not maintained). |
| wgpu-native | MIT / Apache-2.0 | Browser WebGPU only from C | Vulkan, Metal, D3D12, GL | No WebGL2 path from C/Emscripten. Good later target. |
| SDL3 GPU | zlib | none (guess: no web backend yet) | Vulkan, Metal, D3D12 | Good native Vulkan option later. |
| raw GL ES3 | n/a | WebGL2 | GL ES3 / GL 3.3 | Fewest deps; no WebGPU; more work later. |

The reasons for sokol_gfx:

1. It covers both web targets that the owner named (WebGL2 now, WebGPU later) with the same C code.
2. It is C, header-only and small. It fits a C game.
3. It has the zlib licence.
   - The zlib licence is compatible with GPL-3 (N64ModernRuntime).
   - It removes the GLideN64 GPL-2-only conflict that `WASM-PLAN.md` records.
4. Our own `bt_gfx.h` is on top of it. We can add a Vulkan backend (SDL3 GPU or wgpu-native) later, with no changes to the game.

---

## 8. Phased plan

Each phase ends with a visible result. The sizes are guesses:

- LOC = new or changed lines.
- "agent-days" = one Sonnet/Opus worker day.

Where the code runs:

- Phases A-C work in the current recomp web port. The decoder reads emulated RDRAM.
- Phases D-F also work in a native C port.
- For direct renderer calls, recompiled game code needs a recomp import or a patch hook for each changed function.
- Guess: the patch mechanism of N64ModernRuntime can do this. Check this in phase 0.

Do not put renderer changes in the matching decomp tree. Put them in a port tree or under `#ifdef PORT`. Then `make` still gives a match.

### Phase 0: foundations (about 3-5 agent-days, 2-3k LOC)

1. Write `bt_gfx.h` (section 7.2) and a sokol_gfx backend.
2. Write a test app that draws one decoded model with its textures, natively and in the browser.
3. Write `gbi_decode` (C) for the F3DEX2 subset in section 2.2.
   - It has a 32-entry vertex cache, a matrix stack and a segment table.
   - It has a model of the RDP tile and TMEM for the load patterns in use (LOADBLOCK, LOADTILE, LOADTLUT).
4. Write the texture decoder (CI4, CI8, RGBA16, RGBA32, IA, I).
5. Write the state census logger (section 4.3).
6. Find how a recompiled function can call a host function (recomp import).

Result: a model viewer page. Use it as the test harness for all later phases.

### Phase A: first picture through the new renderer (stepping stone, about 4-6 agent-days, 2-3k LOC)

1. Replace GLideN64 in the web port.
   - The ultramodern renderer `send_dl` gives the top-level DL of the frame to `gbi_decode`.
2. Make the decoder call `bt_gfx` for these items:
   - frame setup,
   - matrices,
   - meshes (built for each draw from decoded triangles, cached by DL address),
   - quads for TEXRECT,
   - fills.
3. Handle the frame copy and the render target by address.
   If G_SETCIMG targets the depth buffer or the 160x128 buffer, bind a `BtTarget`.
4. Run the census.
5. Close the gaps that the census shows.

Why an interpreter here (evidence):

- The state set is tiny (section 4). Thus the decoder is small.
- The same decoder is the core of the offline converter (phase C). Thus we do not lose the work.
- It removes GLideN64 and its licence conflict now.
- It gives an A/B oracle: each later phase can compare its picture with the phase-A picture.

Result: the whole game draws through `bt_gfx` on WebGL2. GLideN64 is gone.

### Phase B: 2D, HUD and frame paths call the API directly (about 4-6 agent-days; parallel)

Change these functions to call `bt_gfx` (about 25 functions):

- Frame setup and scissor: `src/core2/1EC1380.c` (all), viewport/camera `src/core2/1EBCFC0.c:374-514`.
- Fill rectangles: `src/core2/1E95650.c`.
- Text: `src/core2/1E91790.c` (`func_800B81CC`, `graphics_drawChar`, `func_800B8E28`, `func_800B7F14`, `func_800B97A4`).
- Sprites: `func_800AF614` (`1E88E90.c`), `func_800B62CC`, `func_800B71F4` (`1E8F430.c`), the ImageStruct path `func_800E1DF4`..`func_800E23A4` (`1EBB4F0.c`).
- The radar overlay (`sc/radar`), the crash screen (`gz/public.c`).

The sprites with embedded DLs are type 6 assets. Convert them at load time with `gbi_decode`, until phase C converts them offline.

Result: the HUD, the text, the menus and the pause screen draw without GBI words. Use a toggle for each subsystem to compare with phase A.

### Phase C: static models through converted meshes (about 8-12 agent-days, 4-6k LOC; parallel)

1. Write the offline converter.
   - It changes ModelBin into a binary mesh format of our own (section 2.5).
2. Run the converter at install time on the owner's ROM.
3. Write the results only under `/home/ward/source/`.
4. Change the geo-layout handlers in `src/core2/1EB5E70.c` (16 live commands).
   "load DL n" becomes `bt_draw_mesh(model, n, ...)`.
5. Keep the tree walk, LOD, sort, selector, frustum and zone logic as C.
6. Replace the segment 3/6/7 DL calls with material fields (render-mode slot, mip set, cull).
7. Do the models with flags 0x0 first (763 models).

Result: levels and props draw from converted meshes. The phase-A path stays for the rest.

### Phase D: characters and animation (about 8-12 agent-days)

1. Bone command 0x02: push a matrix id, not an N64 Mtx.
2. Skinning command 0x05: the converter gives each vertex a bone index from the vertex-cache matrix record. Draw with a bone palette.
3. Flag 0x40 models: send the bone list from `func_800AE598` as the palette.
4. CPU vertex work (`func_8010F070` lighting, `dbmorph`, `dbvtxnormal`, trangler, per-instance vertex sets):
   - First, keep it on the CPU. Stream the colours and positions with `bt_mesh_update_vertices`.
   - Later, move the lighting to the shader.
5. Support the animated textures (segments 9-15), `dbtex` and `dbpalette` (palette textures).
6. Support the env-mapped models (flag 0x4, texgen, LookAt) and the mip-LOD models (flags 0x2, 0x80, 0x100).

Result: Banjo, Kazooie, enemies and NPCs animate through the API.

### Phase E: effects (about 6-10 agent-days; parallel items)

1. Freeze frame: `func_800C0BC0` becomes `bt_copy_screen_to_tex` and a draw.
2. Bubble lens: sample the copied frame.
3. Jiggy puzzle: use a 160x128 `BtTarget`. Replace the CPU pixel patch with a shader or one `bt_read_color`.
4. Lens flare: `bt_read_depth` of a few points, one frame late. Keep the N64 Z decode out of the path.
5. Add the fog from the render modes, alpha-test, decal and the translucent sort.
6. Add widescreen, gamma, and the optional N64 3-point filter and dither, as shader options.
7. Do the particles and the other engine-code draws that the census finds.

Result: all effects match the phase-A picture.

### Phase F: remove the GBI path (about 4-6 agent-days)

1. Delete `gbi_decode` from the run-time build.
   - Keep `gbi_decode` in the converter.
2. Remove `GraphicsBuffers.gfx`, the Gfx/Mtx/Vtx arenas and the `osSpTask` graphics path (`src/core1/1E2B840.c:158-200`).
3. Add the WebGPU backend (sokol_gfx WebGPU + WGSL from `sokol-shdc`).
4. Add a native GL build.
5. Later: add a Vulkan backend behind `bt_gfx.h` (SDL3 GPU or wgpu-native).

Result: no N64 display lists at run time. The web build runs on WebGL2 and WebGPU. The native build runs on GL.

### Parallel work for several agents

- After phase 0 fixes the interfaces, these items can run at the same time:
  - converter textures,
  - converter geometry,
  - geo handlers,
  - 2D/text,
  - sprites,
  - effects,
  - backend (WebGPU).
- Phase A must finish before B-E start, because it is the comparison oracle.
- Run a maximum of 3 subagents at a time (standing rule).

Total size guess: 37-57 agent-days, about 15-25k LOC.

---

## 9. Biggest risks

1. **Which port hosts it.**
   - The recomp port runs game code on emulated big-endian RDRAM. Direct API calls need recomp imports for every changed function.
   - A native C port needs asset byte-swapping, a fix for the 19 hand-written asm functions, and 32-bit pointer layouts.
   - wasm32 is fine. 64-bit native is not. Guess: use a 32-bit arena or offsets.
2. **NONMATCHING accuracy.** The renderer paths run our C. Incorrect NM C gives incorrect pictures (example: the NM audio-zero bug in `wasm-handover-9.md`). Test each changed file against phase A.
3. **Skinning trick.** Command 0x05 depends on the behaviour of the F3DEX2 vertex cache. The converter must reproduce it exactly, or limbs tear.
4. **CPU vertex changes.** Lighting, morphs and per-instance vertex sets change the vertex data every frame. Dynamic buffers can cost much on WebGL2. Plan to move the lighting to the GPU.
5. **CPU access to pixels and depth.** WebGL2 cannot read depth directly. Reads stall the GPU. Use reads that are one frame late, and small targets.
6. **Visual fidelity.** 2-cycle fog, coverage alpha, the 3-point filter, dither, RGBA5551 banding and gamma are different on modern GPUs. Decide for each item: match it or improve it.
7. **Unknown engine-code states.** The census of engine code is not done. Guess: under 40 extra combiner/render-mode tuples.
8. **Draw-call count.** Models call 28,718 DLs in total. Batch by material for each model. The limit is the WebGL2 draw overhead, not the triangles.
9. **Asset types not identified** (types 3, 7, 9, 10). Guess: animations, maps or dialogue. Check this before the converter covers sprites and maps.
10. **Licence.** sokol_gfx (zlib) and our code are compatible with GPL-3. Do not ship converted assets or the ROM.
