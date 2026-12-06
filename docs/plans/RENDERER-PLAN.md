# Banjo-Tooie modern renderer: findings and phased plan

Date: 2026-12-05. Investigation only. No code changed.

Goal (Ward): the game code calls a modern renderer directly. No N64 display lists at run time in the end state.
One renderer API. Backends: native (OpenGL or Vulkan) and web (WebGL2 now, WebGPU later).

Sources read:
- Decomp C: `C:\Users\wardy\source\banjo-tooie\src`, `include`.
- Extracted asm and assets (WSL, read only): `/home/ward/source/bt-bench/workers/gate/{asm,assets}`.
- Scratch scripts (WSL): `/home/ward/source/bt-bench/tmp/render-plan/{opc.py,assets.py,models.py,calls.py}`. Run them again to refresh the counts.

Labels: "Fact" = checked in code or data. "Guess" = not checked. Every guess is labelled.

---

## 0. Summary

1. Rendering is very centralised. The engine emits GBI words in about 62 functions. Overlays emit almost none.
2. Most geometry is not built by code. It is in display lists inside 1,115 model assets (978,569 Gfx commands, about 500,000 triangles).
3. The microcode is stock F3DEX2 (NoN, fifo). No custom Rare graphics microcode. No S2DEX.
4. The RDP state set is very small. Models use 8 combiners, 2 othermode-L words, 2 othermode-H words and 6 geometry modes. One uber-shader covers them.
5. Framebuffer tricks are few and known: a frame copy (pause/freeze), a 160x128 render target (jiggy puzzle game), a frame-as-texture read (bubble), CPU pixel writes, and CPU depth reads (lens-flare occlusion).
6. Skeletal animation is on the CPU. The engine loads one matrix per bone into the display list. A "skinning" geo command uses the F3DEX2 vertex-cache trick across two matrices. Some models use a segment-5 bone-matrix palette.
7. Recommendation: one decoder for the F3DEX2 subset, used two ways. First as a run-time stepping stone (it replaces GLideN64 in the current port and gives a first picture). Then as the core of the offline model converter. Then replace the GBI emitters, function by function, with direct renderer calls.
8. Backend recommendation: a thin own API (`bt_gfx.h`) over sokol_gfx (zlib licence). sokol_gfx gives WebGL2, WebGPU, GL 3.3/GLES3, Metal and D3D11 from one C API. Keep the API thin so that wgpu-native or SDL_GPU (Vulkan) can replace it later.

---

## 1. Where display lists are built in code

### 1.1 Counts per area

GBI macro uses in C (`grep gSP*/gDP*` in `src/`):

| Area | gSP* | gDP* | Files with macros | `words.w0/w1` raw writes | Files that mention `Gfx` |
|---|---|---|---|---|---|
| boot | 0 | 0 | 0 | 0 | 0 |
| core1 | 1 | 1 | 1 | 40 | 6 |
| core2 | 68 | 70 | 10 | 225 | 17 |
| overlays | 9 | 11 | 2 | 68 | 5 |

GBI opcode constants built with `lui` in the asm of all functions (`asm/nonmatchings`, 9,328 functions; script `opc.py`):

| Area | Opcode `lui`s | Functions that emit GBI |
|---|---|---|
| core1 | 2 | 2 |
| core2 | 328 | 49 |
| overlays | 73 | 11 |

Note: `opc.py` counts opcodes 0xD6-0xFE only. G_VTX (0x01) and G_TRI1/2 (0x05/0x06) are not counted. Guess: they add fewer than 30 sites.

Most common opcodes in code: G_RDPPIPESYNC 41, G_SETTILE 39, G_RDPLOADSYNC 29, G_DL 29, G_SETTIMG 28, G_SETOTHERMODE_H 24, G_SETTILESIZE 24, G_MTX 20, G_MOVEWORD (segments) 19, G_LOADTILE 16, G_POPMTX 14, G_TEXRECT 12.

Static display lists in data: about 260 `G_ENDDL` words, all in core data. 247 are in `asm/data/core2/1EF5290.data.s`. Overlay data has no static display lists.

Conclusion (fact): the code-side GBI surface is small. About 62 functions emit GBI words. The asset display lists are the large part.

### 1.2 Top GBI-emitting functions (asm opcode count)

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

Actor draw callbacks (ActorData field `unk14_func`, `include/common.h:239`). Pointers in overlay data (fact, `asm/data/overlays`):
- `func_80101870` 366 times, `func_801018A4` 77 times (default model draw).
- `func_8010A730` 82 times (empty draw).
- Others: `func_80107C2C` 733, `func_80105834` 601, `func_80108ED0` 258. Guess: these are other callback fields, not draw.

Direct calls from overlays (asm `jal`): `func_800DE448` 41, `func_800DE498` 19, `func_800B8E28` 6, `graphics_drawChar` 3, `func_800AF614` 2. So overlays draw through core2.

---

## 2. Display lists inside assets

### 2.1 Asset table

- Table: 4-byte words at `D_8011B900` in ROM. Word = `offset << 6 | flags(2 bits) << 4 | type(4 bits)` (`src/core2/1EAED30.c:196-260`).
- Data base: `assets_ROM_START + 0xD9A4` (`1EAED30.c:354`). Entry count 0x3666 = 13,926 (`1EAED30.c:203-206`).
- Compression: raw deflate after a 2-byte header (fact: 2,330 of 2,375 test decompressions use a 2-byte skip; the rest are stored).
- Per-type counts (script `assets.py`; fact; first 2 entries are header words):

| Type | Count | Bytes (compressed) | Meaning |
|---|---|---|---|
| 0 | 1,145 (1,115 with magic 0x0000000B) | 14.7 MB | Models (`ModelBin`, `include/AssetStructs.h:22-37`). |
| 6 | 1,231 | 3.8 MB | Guess: ImageStruct sprites (they embed DLs, see 2.4). |
| 3 | 7,270 | 7.1 MB | Guess: animations or text. |
| 7, 9, 10, 2, 8 | 246, 145, 235, 59, 3 | | Not identified. Type 10 goes to `_gldbDll_entrypoint_0`. |
| empty | 3,594 | 0 | |

### 2.2 Model format (`ModelBin`, magic 0xB, close to Banjo-Kazooie)

Header offsets (fact, from `func_800DE498`, `1EB5E70.c:1156-1217`):
- 0x04 geo layout; 0x08 texture setup; 0x0A flags (`unkA`); 0x0C display-list setup; 0x10 vertex setup; 0x18 animation/bone data; 0x20 zone data; 0x28 `dbanim` data; 0x2C an extra block registered at load (`1EAF950.c:410-419`); 0x38 vertex-mod data.

Segments the engine sets before the model walk (fact):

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

Model flags `unkA` (fact, 1,115 models): 0x0 763; 0x100 127 (CI4 mip LOD set, also external textures via `dbtex`); 0x10 66 (vertex lighting callbacks); 0x40 41 (bone palette); 0x2 40 (RGBA16 mip LOD); 0x4 39 (env map, LookAt); others small. 0x80 = CI8 mip LOD.

Geo-layout commands (fact; table `D_8012306C`, 25 slots, 3 variants for unscaled, scaled, scaled+translated):
0x00 billboard, 0x01 sort (two children by plane), 0x02 bone, 0x03 load DL, 0x05 skinning, 0x06 branch, 0x07 load DL, 0x08 LOD by distance, 0x0A reference point, 0x0C selector, 0x0D box frustum test, 0x0E sphere frustum test, 0x0F zone visibility (`dbzone`), 0x10 mip-setup DL select, 0x11 load DL with vertex callbacks; the rest are no-ops.
Top-level command use over all models: 0x0D 6,512; 0x03 1,975; 0x11 1,200; 0x0F 355; 0x02 336; 0x0C 286; 0x0A 166; 0x00 49; 0x08 40; 0x01 33.

Model display-list census (script `models.py`, fact):
- 978,569 Gfx commands, about 499,797 triangles, 1,446,168 vertices. Largest model: 30,728 vertices (guess: a level map).
- Opcodes: G_TRI2 239,947; G_SETTIMG 124,867; G_SETTILE 97,113; G_VTX 80,397; G_LOADBLOCK 65,151; G_LOADTLUT 59,645; G_GEOMETRYMODE 52,112; G_SETOTHERMODE_H 41,164; G_RDPPIPESYNC 35,997; G_SETCOMBINE 30,566; G_TEXTURE 30,555; G_DL 28,718; G_ENDDL 26,830; G_SETTILESIZE 26,732; G_TRI1 19,903; G_RDPLOADSYNC 11,232; G_POPMTX 4,212; G_MTX 1,907; G_SETOTHERMODE_L 1,024; G_SETPRIMCOLOR 266; G_MOVEWORD 160; G_LOADTILE 71.
- G_DL targets: segment 3 (render mode) 27,060; segment 7 (culling) 1,658.
- G_SETTIMG formats: RGBA16 62,352 (includes TLUT loads), CI (as 16b block loads) 59,645, RGBA32 1,783, IA 1,087.
- Texture headers: 11,227 textures. Format field: CI4 dominant (4,663), then RGBA16, CI8, RGBA32, IA. Guess: some entries were misread (odd format values); check against the BK format.

### 2.3 Run-time patching of model data

- Segments are set per draw (table above). Animated textures switch segments 9-15 (`func_800DB9FC`).
- Vertex colours are written by the CPU every frame. `func_8010F070` (`src/core2/1EE8860.c:45`) lights vertices from normals and writes colours into a per-instance vertex copy. It runs from the vertex callbacks `D_8012CEC4` and the callback sets `D_80123030`.
- Vertex positions change on the CPU: `dbmorph` (`src/overlays/db/morph.c`), `dbvtxnormal`, the "trangler" callback (`_trangler_entrypoint_0`).
- A per-instance vertex set can replace the asset vertex set (`p->unk1C` in `func_800DE498`).
- Palettes change on the CPU: `dbpalette` (`src/overlays/db/palette.c`). Textures come from other assets: `dbtex` loads asset 0x1EF6+n (`src/overlays/db/tex.c`).

### 2.4 Sprites (ImageStruct, guess: asset type 6)

- Header `ImageStruct` (`include/AssetStructs.h:5-20`). Frames, palette offset, texture offset, DL offset.
- `func_800E2180` sets segment 2 (texture) and 1 (vertices), then calls a DL inside the asset (`1EBB4F0.c:253-271`). So sprites also embed display lists.

### 2.5 What an offline converter needs

1. Asset table reader and deflate (2-byte header). Big-endian reads.
2. ModelBin parser: geo layout (16 live commands), DL setup, vertex setup, texture setup, bone data, zone data, anim-texture data.
3. F3DEX2 subset decoder with a 32-entry vertex cache and a matrix stack. It must follow G_DL into segments 3, 6 and 7 and record which matrix was current at each G_VTX (for skinning, see 6).
4. Material key: combiner (8 values), render-mode slot (segment-3 index), texture tile setup (format, size, wrap/mirror/clamp, mask, shift, tile size), TLUT, geometry mode (6 values), mip set.
5. Texture decoder: CI4, CI8 with RGBA16 TLUT, RGBA16, RGBA32, IA8/IA16, I4/I8. Keep CI textures as index + palette when `dbpalette` or animated palettes touch them.
6. Output: one mesh per "load DL" geo node (indexed triangles, grouped by material), plus the geo tree with DL references replaced by submesh ids.
7. Format: a small own binary format for the game. Optional glTF export for viewing and testing.
8. Licence and ROM: the converter reads Ward's ROM at install time. Never ship converted assets.

---

## 3. Microcodes

Fact (`src/core1/1E2B840.c`):
- Graphics: `gspF3DEX2_NoN_fifo` for task type GFX_3D (`1E2B840.c:158-169`).
- Line microcode: `gspL3DEX2_fifo` for task type GFX_LINE (`1E2B840.c:176-187`). Guess: unused. The task queue (`src/core1/1E31B40.c:71-99`) only builds type 0 (audio), 1 (gfx) and 7 (disable).
- `gspF3DEX2_fifo` is linked (`symbol_addrs.us.txt:50`) but not used in C.
- Audio: `n_aspMain` (`1E2B840.c:145-156`).
- No S2DEX. 2D uses texture rectangles. No custom Rare graphics microcode.

Ucode address: the matching map puts `gspF3DEX2_NoN_fifoTextStart` at 0x80039120. The NM map in `workers/nmfix1/build/us-nm` puts it at 0x80034C80. Guess: 0x800333A0 in the earlier logs is the same symbol in another NM layout.

---

## 4. RDP state the game uses

### 4.1 Models (fact, all 1,115)

Combiners (2-cycle). All 8 values:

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

Cycle 2 is nearly always `COMBINED*SHADE`, alpha `COMBINED*ENV`. The engine sets PRIM (tint) and ENV (mix and fade alpha) per draw (`1EB5E70.c:1244-1245`). One uber-shader with a few switches covers all models.

- Othermode L in models: only `E2001E01` alpha compare on/off.
- Othermode H in models: only `E3001001` TLUT on/off (RGBA16 palette).
- Geometry modes: smooth+shade; +fog (0x10000); +lighting+texgen (env map); +linear texgen; cull clear. 6 values.
- Render modes come from the engine: 8 tables of 116 two-command DLs (`D_8011B9B0`..`D_80121F30`, `1EF5290.data.s:15-7455`). About 34 distinct `G_SETOTHERMODE_L` render-mode words: opaque, translucent, decal, alpha-test (coverage), each with and without fog (2-cycle `G_RM_FOG_SHADE_A` forms 0xC8xxxxxx).
- Mip-mapping: segment-6 DLs `D_80122DF0` (RGBA16), `D_80122EB0` (CI8), `D_80122F70` (CI4) set tiles 2-6 for a 32/16/8/4/2 mip chain and `G_TL_LOD` (`1EF5290.data.s:7477-7526`). Combiner `lerp(TEXEL0, TEXEL1, LOD_FRAC)` blends levels.
- Texture filter: bilinear (N64 3-point) assumed. Guess: no point-sampled models; check in the census.

### 4.2 Engine code (fact, partial)

- Model walk: 2-cycle, `G_PM_1PRIMITIVE`, blend colour alpha 0x80, Z on/off per draw (`1EB5E70.c:1240-1250`).
- Bubble: combiners `FC2219FF FFFFFE38` and `FC109804 3FFDFFF8`, render mode `0C184A50` (`src/overlays/ch/bubble.c:82-100`).
- Sprites and text use TLUT CI4/CI8, texture rectangles, scissor.
- Fog colour: 10 G_SETFOGCOLOR sites in code.

### 4.3 How to collect the full set

1. Run the model census again (`models.py`). It is offline and complete for models.
2. For engine code: log each distinct tuple (combiner, othermode H, othermode L, geometry mode, render mode, texture format, tile flags) at run time. Do it in the phase-A decoder (section 8). Write one JSON line per new tuple. Play through each world once.
3. A faster first look: add the same logging to the GLideN64 adapter in the current web port (`send_dl` path). Use it only for the census.

---

## 5. Framebuffer and depth tricks

| Trick | Where | What it needs |
|---|---|---|
| Frame copy to the depth-buffer memory and back (freeze frame for pause and scene change) | `func_800C0BC0` copy_framebuffer, `func_800C0F8C`, `func_800C0FD8` (`src/core2/1E99980.c:494-543`); callers via `func_800EA34C` in `1E80A70.c:693`, `gs/worldDll.c:229`, `gc/transitionDll.c:364,381` | Copy colour to a saved texture; draw it back. |
| Z clear by filling the depth buffer as a colour image | `func_800E7C28` (`src/core2/1EC1380.c:56-62`) | Normal depth clear. |
| Render to a 160x128 RGBA16 target | `func_800E80A0`..`func_800E81D0` (`src/core2/1EC1990.c`), `func_800A9828` (`src/core2/1E82660.c:413`) | Render target. Used by the jiggy puzzle game (`src/overlays/ch/jiggy/gamenew.c`). |
| CPU pixel writes into the framebuffer | `chjiggygamenew_entrypoint_2` (`gamenew.c:1345-1390`) copies left neighbour pixels | CPU access to a colour target, or replace the logic. |
| Previous frame as a texture (bubble lens) | `src/overlays/ch/bubble.c:84-87` reads 32x32 at (x,y) | Copy of the last frame as a texture. |
| CPU depth reads (lens flare / sun occlusion) | `func_800E81E0`, `func_800E82EC` (`src/core2/1EC1AD0.c:38-57,170`) via `func_8001A0C0` (`src/core1/1E31B40.c:59-61`); decodes N64 Z | Read a few depth samples, or an occlusion query. |
| Crash/debug screen writes to the framebuffer | `src/overlays/gz/public.c:60-91` | Debug text overlay only. |
| Depth buffer memory reused as overlay decompress scratch | `func_80019EC0` (`src/core1/1E319F0.c:31-36`) | Keep a CPU buffer of 0x21D80 bytes. Not graphics. |
| Transitions | `gc/transitionDll.c` draws models and uses `osViBlack` | Nothing special. |

VI and buffers (fact):
- Framebuffer 304x228 RGBA5551 (`include/gfx.h:6-7`). Two colour buffers of 0x21D80 and a third of 0x10EC0 (`src/core1/1E2C940.c:82-85`). Depth 0x21D80 (`1E31B40.c:47`).
- VI: custom LPN1-based 16-bit modes, gamma on, gamma dither on (`src/core1/1E2B840.c:383-420`). Special features: dither filter on, gamma off, divot off (`1E2C940.c:164-166`).
- Anamorphic widescreen flag `widescreen_enabled` (`include/gfx.h:13`).

---

## 6. Animation and skinning

Fact:
- The CPU computes bone matrices. `func_800ADCD0`/`func_800AE160` build the bone list; `func_800ADE2C(list, bone)` returns one bone matrix (`src/core2/1E875C0.c` and neighbours).
- Geo command 0x02 (bone, `func_800DCF48`, `1EB5E70.c:392-407`): multiply the bone matrix onto the float stack, `mlMtxApply`, `gSPMatrix(PUSH|LOAD)`, walk children, pop.
- Geo command 0x05 (skinning, `func_800DD07C`, `1EB5E70.c:438-455`; also `func_800DD728`, `func_800DD998`, `func_800DDB38`): draw the first DL with the current matrix, then load the parent matrix and draw more DLs. Triangles in the later DLs use vertex-cache entries from both matrices. This is the F3DEX2 vertex-cache skinning trick. The converter must record the matrix for each cached vertex.
- Flag 0x40 (47 models): `func_800AE598` writes all bone matrices into the Mtx buffer (`1E875C0.c:290`). Segment 5 points at them. The model DLs load G_MTX from segment 5 (1,907 G_MTX in model DLs).
- Vertex colours and some positions are also CPU work (section 2.3).

Consequence: the new renderer needs a matrix palette per draw (bone index per vertex), plus dynamic vertex streams for CPU-changed colours and positions. Later, GPU lighting and GPU morphing can replace the CPU work.

---

## 7. Renderer API proposal

### 7.1 Design rules

- Small C API. C99. No C++ in the game side.
- Game-level concepts only: meshes, materials, textures, matrices, draw calls, 2D quads, text, render targets.
- No GBI words in the API. Colours as RGBA8, matrices as float 4x4.
- Retained resources (meshes, textures) and an immediate per-frame command list.
- Sort and batch inside the backend, not in game code.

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

Size guess: 30-40 functions. The game's float matrix stack (`mlmtx.c`) feeds `bt_draw_mesh` directly. `mlMtxApply` (N64 fixed-point `Mtx`) is no longer needed on this path.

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

The 2-cycle combiner becomes a fixed formula in one fragment shader. The 8 model combiners are small cases. Engine-code combiners join after the census.

### 7.4 Backend layer: recommendation

| Option | Licence | Web | Native | Notes |
|---|---|---|---|---|
| **sokol_gfx** (recommended) | zlib | WebGL2, WebGPU | GL 3.3, GLES3, Metal, D3D11 | Header-only C. Emscripten first-class. `sokol-shdc` (MIT) compiles one GLSL source to GLSL ES, WGSL, MSL, HLSL. Guess: Vulkan backend not released yet; GL 3.3 is enough for this game. |
| bgfx | BSD-2 | WebGL2 (Emscripten) | GL, Vulkan, D3D, Metal | C++ core, large build, shaderc tool. WebGPU status uncertain (guess: not maintained). |
| wgpu-native | MIT / Apache-2.0 | Browser WebGPU only from C | Vulkan, Metal, D3D12, GL | No WebGL2 path from C/Emscripten. Good later target. |
| SDL3 GPU | zlib | none (guess: no web backend yet) | Vulkan, Metal, D3D12 | Good native Vulkan option later. |
| raw GL ES3 | n/a | WebGL2 | GL ES3 / GL 3.3 | Fewest deps; no WebGPU; more work later. |

Reasons for sokol_gfx:
1. It covers both web targets Ward named (WebGL2 now, WebGPU later) with the same C code.
2. It is C, header-only and small. It fits a C game.
3. zlib licence. It is compatible with GPL-3 (N64ModernRuntime). It removes the GLideN64 GPL-2-only conflict noted in `WASM-PLAN.md`.
4. Our own `bt_gfx.h` sits on top. A Vulkan backend (SDL3 GPU or wgpu-native) can be added later without game changes.

---

## 8. Phased plan

Each phase ends with a visible result. Sizes are guesses (LOC = new or changed lines; "agent-days" = one Sonnet/Opus worker day).

Where the code runs: phases A-C work in the current recomp web port (the decoder reads emulated RDRAM). Phases D-F also work in a native C port. Direct renderer calls from recompiled game code need a recomp import or patch hook per changed function. Guess: N64ModernRuntime's patch mechanism can do this; confirm in phase 0.

Keep renderer changes out of the matching decomp tree. Put them in a port tree or under `#ifdef PORT`, so that `make` still matches.

### Phase 0: foundations (about 3-5 agent-days, 2-3k LOC)

1. Write `bt_gfx.h` (section 7.2) and a sokol_gfx backend.
2. Write a test app that draws one decoded model with its textures, native and in the browser.
3. Write `gbi_decode` (C): F3DEX2 subset in section 2.2, 32-entry vertex cache, matrix stack, segment table, RDP tile and TMEM model for the load patterns in use (LOADBLOCK, LOADTILE, LOADTLUT).
4. Write the texture decoder (CI4, CI8, RGBA16, RGBA32, IA, I).
5. Write the state census logger (section 4.3).
6. Confirm how a recompiled function can call a host function (recomp import).

Result: a model viewer page. Use it as the test harness for all later phases.

### Phase A: first picture through the new renderer (stepping stone, about 4-6 agent-days, 2-3k LOC)

1. Replace GLideN64 in the web port. The ultramodern renderer `send_dl` hands the frame's top-level DL to `gbi_decode`.
2. The decoder emits `bt_gfx` calls: frame setup, matrices, meshes (built per draw from decoded triangles, cached by DL address), quads for TEXRECT, fills.
3. Handle the frame copy and render target by address: when G_SETCIMG targets the depth buffer or the 160x128 buffer, bind a `BtTarget`.
4. Run the census. Close the gaps it shows.

Why an interpreter here (evidence): the state set is tiny (section 4), so the decoder is small. The same decoder is the core of the offline converter (phase C), so the work is not lost. It removes GLideN64 and its licence conflict now. It gives an A/B oracle: each later phase can compare its picture with the phase-A picture.

Result: the whole game draws through `bt_gfx` on WebGL2. GLideN64 is gone.

### Phase B: 2D, HUD and frame paths call the API directly (about 4-6 agent-days; parallel)

Change these functions to call `bt_gfx` (about 25 functions):
- Frame setup and scissor: `src/core2/1EC1380.c` (all), viewport/camera `src/core2/1EBCFC0.c:374-514`.
- Fill rectangles: `src/core2/1E95650.c`.
- Text: `src/core2/1E91790.c` (`func_800B81CC`, `graphics_drawChar`, `func_800B8E28`, `func_800B7F14`, `func_800B97A4`).
- Sprites: `func_800AF614` (`1E88E90.c`), `func_800B62CC`, `func_800B71F4` (`1E8F430.c`), ImageStruct path `func_800E1DF4`..`func_800E23A4` (`1EBB4F0.c`).
- Radar overlay (`sc/radar`), crash screen (`gz/public.c`).

Sprites with embedded DLs (type 6 assets): convert at load time with `gbi_decode` until phase C converts them offline.

Result: HUD, text, menus and pause screen draw without GBI words. Toggle per subsystem to compare with phase A.

### Phase C: static models through converted meshes (about 8-12 agent-days, 4-6k LOC; parallel)

1. Offline converter: ModelBin to an own binary mesh format (section 2.5). Run it at install time on Ward's ROM. Write results under `/home/ward/source/` only.
2. Change the geo-layout handlers in `src/core2/1EB5E70.c` (16 live commands): "load DL n" becomes `bt_draw_mesh(model, n, ...)`. Keep the tree walk, LOD, sort, selector, frustum and zone logic as C.
3. Replace segment 3/6/7 DL calls by material fields (render-mode slot, mip set, cull).
4. Models with flags 0x0 first (763 models).

Result: levels and props draw from converted meshes. Phase-A path stays for the rest.

### Phase D: characters and animation (about 8-12 agent-days)

1. Bone command 0x02: push a matrix id, not an N64 Mtx.
2. Skinning command 0x05: the converter gives each vertex a bone index from the vertex-cache matrix record. Draw with a bone palette.
3. Flag 0x40 models: send the bone list from `func_800AE598` as the palette.
4. CPU vertex work (`func_8010F070` lighting, `dbmorph`, `dbvtxnormal`, trangler, per-instance vertex sets): first keep it on the CPU and stream colours and positions with `bt_mesh_update_vertices`. Later move lighting to the shader.
5. Animated textures (segments 9-15), `dbtex`, `dbpalette` (palette textures).
6. Env-mapped models (flag 0x4, texgen, LookAt) and mip-LOD models (flags 0x2, 0x80, 0x100).

Result: Banjo, Kazooie, enemies and NPCs animate through the API.

### Phase E: effects (about 6-10 agent-days; parallel items)

1. Freeze frame: `func_800C0BC0` becomes `bt_copy_screen_to_tex` and a draw.
2. Bubble lens: sample the copied frame.
3. Jiggy puzzle: 160x128 `BtTarget`; replace the CPU pixel patch with a shader or one `bt_read_color`.
4. Lens flare: `bt_read_depth` of a few points, one frame late. Keep the N64 Z decode out of the path.
5. Fog from render modes, alpha-test, decal, translucent sort.
6. Widescreen, gamma, optional N64 3-point filter and dither as shader options.
7. Particles and other engine-code draws found by the census.

Result: all effects match the phase-A picture.

### Phase F: remove the GBI path (about 4-6 agent-days)

1. Delete `gbi_decode` from the run-time build. Keep it in the converter.
2. Remove `GraphicsBuffers.gfx`, Gfx/Mtx/Vtx arenas, `osSpTask` graphics path (`src/core1/1E2B840.c:158-200`).
3. Add the WebGPU backend (sokol_gfx WebGPU + WGSL from `sokol-shdc`). Add a native GL build.
4. Later: a Vulkan backend behind `bt_gfx.h` (SDL3 GPU or wgpu-native).

Result: no N64 display lists at run time. Web on WebGL2 and WebGPU; native on GL.

### Parallel work for several agents

- After phase 0 (interfaces fixed): converter textures; converter geometry; geo handlers; 2D/text; sprites; effects; backend (WebGPU) can run at the same time.
- Phase A must finish before B-E start, because it is the comparison oracle.
- Max 3 subagents at a time (standing rule).

Total size guess: 37-57 agent-days, about 15-25k LOC.

---

## 9. Biggest risks

1. **Which port hosts it.** The recomp port runs game code on emulated big-endian RDRAM. Direct API calls need recomp imports for every changed function. A native C port needs asset byte-swapping, a fix for the 19 hand-written asm functions, and 32-bit pointer layouts (wasm32 is fine; 64-bit native is not, guess: use a 32-bit arena or offsets).
2. **NONMATCHING accuracy.** The renderer paths run our C. Wrong NM C shows as wrong pictures (example: the NM audio-zero bug in `wasm-handover-9.md`). Test each changed file against phase A.
3. **Skinning trick.** Command 0x05 depends on F3DEX2 vertex-cache behaviour. The converter must reproduce it exactly, or limbs tear.
4. **CPU vertex changes.** Lighting, morphs and per-instance vertex sets change vertex data every frame. Dynamic buffers can cost much on WebGL2. Plan to move lighting to the GPU.
5. **CPU access to pixels and depth.** WebGL2 cannot read depth directly. Reads stall the GPU. Use one-frame-late reads and small targets.
6. **Visual fidelity.** 2-cycle fog, coverage alpha, 3-point filter, dither, RGBA5551 banding and gamma differ from modern GPUs. Decide per item whether to match or improve.
7. **Unknown engine-code states.** The census of engine code is not done. Guess: under 40 extra combiner/render-mode tuples.
8. **Draw-call count.** Models call 28,718 DLs in total. Batch by material per model; WebGL2 draw overhead is the limit, not triangles.
9. **Asset types not identified** (types 3, 7, 9, 10). Guess: animations, maps or dialogue. Confirm before the converter covers sprites and maps.
10. **Licence.** sokol_gfx (zlib) and our code are GPL-3-compatible. Do not ship converted assets or the ROM.
