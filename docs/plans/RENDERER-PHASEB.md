# Renderer Phase B: project plan

- **Lead:** plans, reviews and merges.
- **Workers:** CustomCode subagents, the cheapest model first.
- **Source:** `RENDERER-PLAN.md`, section 8, "Phase B" (the function list), and section 2.4 (sprites).
- **Decision:** DEC-101 allows a host replacement with the recompiled name. The owner accepted this plan on 2026-12-07.

## Goal

Draw the HUD, the text, the menus, the pause screen and the radar through `bt_gfx`. A host function replaces each selected game function. The game keeps its display-list build.

- The replacement runs on the game thread, while the game builds the display list.
- The decoder reads that list later, when the port decodes the task.
- The two moments are different. The plan keeps the draw order between them.
- The A6 oracle compares the result with phase A. The numbers are the gate.

## Rules for every task

1. The rules of `RENDERER-PHASE0.md` ("Rules for every task") and of `RENDERER-PHASEA.md` ("Rules for every task") apply.
2. The harness is `projects/wasm-port`. Do not edit the harness in `/home/ward/source/bt-bench/wasm/game`.
3. Each task builds in its own copy: `/home/ward/source/bt-bench/wasm/build-<step>`.
4. Measure with the A6 oracle (`projects/renderer/tools/a6/a6_run.sh`). Do not look at frames.
5. Do not commit recompiled code, RDRAM dumps, images or the ROM.
6. With GLideN64 selected, the game output must not change.

## The ordering design

The plan uses option (b): a marker command that gives an index into a host buffer of `bt_gfx` calls.

The order is already deterministic in both halves:

- The decoder walks each display list in address order (`gbi_decode.c:129-243`).
- The port calls `bt_frame_draw_task` once for each task, in the order the game sends them (`btweb_render.cpp:64-82`).
- The decode is synchronous with the submit: the port proxies the work and waits (`btweb_render.cpp:172-175`).
- Thus the host buffer cannot be overwritten before the decoder reads it.

The other options are worse:

- Option (a) gives no gain: the replacement still writes GBI words.
- Option (c) moves the HUD to a later pass. The frame path has no state for such a pass, and it draws the target in one pass (`frame_rdp.c:422-472`).

### The marker command

| Word | Contents |
|---|---|
| `w0` | opcode `0x00` (`G_NOOP`), with `0x42` in the low 8 bits to mark a record |
| `w1` | the low 16 bits of the sequence number (high half), and the slot (low half) |

- A `G_NOOP` without `0x42` in `w0` is a bare no-op.
- The slot selects one record. The handler draws it only if the sequence number in the slot and in the marker agree. Otherwise `bt_record_errors()` grows and nothing is drawn.
- If a push fails, the replacement writes the original GBI words for that call.

`G_NOOP` is `0x00` (`bk-decomp/include/2.0L/PR/gbi.h:94`). The decoder already skips it (`gbi_decode.c:239`). Every command reaches `cb->command` (`gbi_decode.c:242`, `frame.c:104-116`). B0 adds only the handler. The F3DEX2 `G_NOOP` ignores `w1`, so a GLideN64 build tolerates a stray marker. Label: guess, from the microcode list and not from a test.

### The record

The values in each record are plain. A record never holds a game pointer:

```c
/* include/bt_record.h */
typedef enum {
    BT_REC_FILL,      /* x, y, w, h, rgba8 */
    BT_REC_QUAD,      /* x, y, w, h, tex, uv[4], rgba8, blend */
    BT_REC_SCISSOR,   /* x, y, w, h */
    BT_REC_TARGET,    /* target id, from the game address */
    BT_REC_STATE      /* cull, viewport, camera, persp norm */
} BtRecKind;

typedef struct {
    uint8_t kind;
    uint8_t blend;
    int16_t pad;
    int32_t a[4];        /* x, y, w, h, or the group fields */
    uint32_t tex;        /* BtTex.id */
    uint32_t target;
    uint32_t rgba;       /* 0xRRGGBBAA */
    float uv[4];
} BtRecord;              /* 64 bytes */

void bt_record_reset(void);                    /* at boot and in tests only */
int  bt_record_push(const BtRecord *r);        /* the index (1 or more), or 0 on overflow */
int  bt_record_count(void);                    /* records in the buffer */
uint32_t bt_record_errors(void);               /* overflow and bad-index count */
uint32_t bt_record_skipped(void);              /* records kept on the GBI path */
void bt_record_draw(uint32_t index);           /* the handler's one call */
```

`BT_REC_MAX` is 8192 slots. Label: guess. The largest screen that the text path draws is under 2000 quads, so the ring holds more than two frames. The test writes the ring past one full turn and checks that an old marker gives an error.

### GLideN64

GLideN64 stays the default renderer (`main.cpp:270-294`). Each replacement checks the render mode through one helper, `bt_phaseb_enabled(group)`.

- With GLideN64, the helper returns 0 and the replacement writes the original GBI words.
- With `BT_RENDER=bt` or `?render=bt`, the helper returns 1 and the replacement writes the marker.
- The port tears down and creates one renderer for the whole run, so the mode is constant.

### The per-subsystem toggle

`BT_PHASEB` (Node) and `?phaseb=` (page) take a comma list: `fills`, `text`, `sprites`, `frame`, `radar`.

- A group that is absent stays on the GBI path.
- The A6 oracle runs each group alone, then all groups together.
- Compare each result with the phase-A median of 17.61 (DEC-95).

## Interfaces (step B0)

B0 adds one module. It is C99 and uses no C++.

- `include/bt_record.h`: the record, the calls above and the group flags.
- `src/bt_record.c`: the buffer, the bounds check, `bt_record_draw` and the group flags.
- `src/frame.c`: one case in `cb_command` for opcode `0x00` with a nonzero index.
- `btweb_render.cpp`: no reset for each task. See "The record lifetime".

### The record lifetime

The game writes the records while it builds a display list. The renderer reads them later, when it decodes that list. The game can build the next list before the renderer decodes the current one. Thus a reset at the start of a decode removes records that a later list needs.

- The buffer is a ring of `BT_REC_MAX` slots. `bt_record_push` writes at the next slot and returns its index. It never clears the ring.
- Each slot holds a sequence number. The marker holds the low 16 bits of that number, so a slot that the ring wrote again gives an error, not a wrong draw.
- Make `BT_REC_MAX` larger than the records of two frames. The game builds at most two lists before a decode.
- The ring has one writer, the game thread, and one reader, the decode. Use a release store for the write position and an acquire load in the reader.

## Tasks

| Step | What | Depends on | Size guess |
|---|---|---|---|
| B0 | Marker command and host buffer, with tests | phase A | 120 lines |
| B1 | Fill rectangles | B0 | 100 lines |
| B2 | Text | B0 | 300 lines |
| B3 | 2D sprites (ImageStruct) | B2 | 400 lines |
| B4 | Frame setup, scissor and camera | B0 | 300 lines |
| B5 | Radar | B3 | 120 lines |
| B6 | Crash screen check | B4 | 0 lines |
| B7 | Default and the A6 gate | B1-B6 | 40 lines |

Run B1 and B4 together after B0. Run B2 and B3 in order. Run B5 and B6 after B3.

## Steps

### B0 Marker command and host buffer

Inputs:

- `src/frame.c:104-116` (the `command` callback).
- `src/gbi_decode.c:239` (G_NOOP is a no-op).
- `btweb_render.cpp:64-82` (`send_dl` and the runner).

Do these steps:

1. Add `include/bt_record.h` with the record and the calls above.
2. Add `src/bt_record.c` with the buffer and the overflow count.
3. Add the opcode `0x00` case in `cb_command`.
4. Do not reset the ring for each task.
5. Add `tests/test_marker.c` and register it in `projects/renderer/CMakeLists.txt`.

The handler checks the slot against `BT_REC_MAX` and the sequence number. A bad marker increments `bt_record_errors()` and draws nothing. A bare `G_NOOP` draws nothing and counts nothing.

Each record occupies a fixed 64-byte slot. A copy is one `memcpy`, and a host call needs no allocation. `bt_record_push` copies the values and returns the slot number. `bt_record_draw` reads the slot, switches on `kind`, and calls `bt_draw_fill`, `bt_draw_material_quad`, `bt_scissor`, `bt_target_bind` or `bt_camera` (`bt_gfx.h:87-126`).

Done when:

- `build/native/test_marker` passes and prints `0 errors`.
- Three markers reach three handler calls, in the same order.
- A marker with a slot of 100000 gives 1 error and no call.
- A marker whose slot the ring wrote again gives 1 error and no call.
- A list with markers gives `st.unknownOps == 0`.
- The word-swapped image gives the same order.
- `ctest --test-dir build/native` shows 0 failures.
- The A6 median is 17.61, because B0 changes no pixel.

### B1 Fill rectangles

Inputs: `src/core2/1E95650.c` and `src/frame_rdp.c:129-164` (the FILLRECT path).

| Function | File:line | What it writes |
|---|---|---|
| `func_800BC474` | `1E95650.c:250` | G_DL `D_8011A730`, `gDPSetFillColor`, `gDPScisFillRectangle` |
| `func_800BC580` | `1E95650.c:260` | the same, with colour (0,0,0) |
| `func_800BC5B0` | `1E95650.c:264` | the same, with colour 0xFFFCFFFC |
| `func_800BC410` | `1E95650.c:239` | the current scissor, then `func_800BC474` |

Replace `func_800BC474` and `func_800BC5B0` first. Keep `func_800BC410` and `func_800BC580` as game C that calls them.

- Read arguments 1 to 8 from `ctx->r4` to `ctx->r7` and from `ctx->r29` at 0x10 to 0x1C (`notes/recomp-host-calls.md`, section 6.2).
- Expand the colour with `frame_rdp_fill_color`, which GLideN64 also uses (`frame_rdp.c:111-127`).
- Push one `BT_REC_FILL` record and write the marker at `arg0`'s current `gfx` pointer.

Done when:

- With `fills` on, `BtFrameStats.fillrects` is 0 for the converted frame sets.
- The count of host fills equals the count of phase-A fillrects on the 17 captures. The test prints both sums, and they are equal.
- With `fills` off, the capture is byte-identical to phase A.
- With `fills` on, the A6 per-capture mean difference is not higher than phase A by more than 1.0.

### B2 Text

Inputs: `src/core2/1E91790.c`, `src/core2/1EC0F10.c` (the RDP state cache) and the glyph reader in `src/core2/1E8A640.c`.

| Function | File:line | What it writes |
|---|---|---|
| `func_800B81CC` | `1E91790.c:181` | SETTIMG, SETTILE, LOADBLOCK, SETTILESIZE, a TEXRECT pair and `F1000000` for each glyph |
| `func_800B8E28` | `1E91790.c:412` | a loop that calls `func_800B81CC` and moves x |
| `func_800B7F14` | `1E91790.c:80` | G_DL `D_8011A630`, prim colour and one of two combiner pairs |
| `func_800B80D0` | `1E91790.c:128` | the prim colour only |
| `func_800B811C` | `1E91790.c:139` | G_DL `D_8011A668` and a flag write |

The host reads the glyph table with `func_800B8148` and `func_800B0D60` (`1E91790.c:149,216-217`). It creates one `BtTex` for each glyph tile through `texdec` and `bt_tex_create`. The record is a `BT_REC_QUAD` with the screen rect, the glyph UVs, the prim colour and `BT_BLEND_ALPHA`.

Edge case: a text pattern (`D_801282C0.pattern != 0`) loads a TLUT through `func_800B7EA0` and `func_800AF614` (`1E91790.c:107`). The host cannot see that list. Keep the whole text of that frame on the GBI path and count it in `bt_record_skipped()`.

Keep `func_800B956C` and `func_800B97A4` (`1E91790.c:629,686`) on the GBI path in B2. They draw the rain from `D_80127128` with their own matrix and asset.

Done when:

- With `text` on, the decoder's glyph TEXRECT count is 0.
- The number of host quads plus the number of skipped quads equals the count of phase-A TEXRECTs on the 17 captures.
- With `text` off, the capture is byte-identical to phase A.
- With `text` on, the A6 per-capture mean difference is not higher than phase A by more than 1.0.

### B3 2D sprites (ImageStruct)

Inputs: `src/core2/1EBB4F0.c` and `src/core2/1E8F430.c`, with `RENDERER-PLAN.md` section 2.4.

| Function | File:line | What it writes |
|---|---|---|
| `func_800E1DF4` | `1EBB4F0.c:130` | G_DL `D_801231B0`, prim and env colour, one of 6 render modes |
| `func_800E204C` | `1EBB4F0.c:180` | one `G_MTX` for the size scale |
| `func_800E2180` | `1EBB4F0.c:207` | segments 2 and 1, then a G_DL inside the asset (GBI path) |
| `func_800E2260` | `1EBB4F0.c:228` | `G_POPMTX` |
| `func_800E22F0` | `1EBB4F0.c:242` | pipe sync, render-mode resets and the cull DL |
| `func_800E2594` | `1EBB4F0.c:377` | `func_800E1DF4` and the two segment writes |
| `func_800E2630` | `1EBB4F0.c:396` | prim colour, the asset G_DL and the matrix pop |
| `func_800E2720` | `1EBB4F0.c:418` | `G_MTX`, `func_800E2630`, `G_POPMTX` |
| `func_800E28A4` | `1EBB4F0.c:460` | the same, with the PYR rotation |
| `func_800E2A3C` | `1EBB4F0.c:507` | the 2D wrapper: setup, draw and reset |
| `func_800E2AA4` | `1EBB4F0.c:515` | the 3D wrapper with `func_800E2180` |
| `func_800E2C54` | `1EBB4F0.c:561` | the 3D wrapper with the PYR rotation |
| `func_800E2E48` | `1EBB4F0.c:623` | the screen-space image draw |
| `draw_2D_Image` | `1EBB4F0.c:677` | the centring, then `func_800E2E48` |
| `func_800E3220` | `1EBB4F0.c:717` | setup and the ortho matrix |
| `func_800E32CC` | `1EBB4F0.c:736` | prim colour, the asset G_DL and the matrix pop (GBI path) |
| `func_800E35E0` | `1EBB4F0.c:803` | the centring, then `func_800E32CC` |
| `func_800E368C` | `1EBB4F0.c:823` | the resets and `func_800E4640` |
| `func_800B60C0` | `1E8F430.c:293` | the screen-space image of the button text |
| `func_800B62CC` | `1E8F430.c:340` | the texture tile, a TEXRECT and the coverage tiles |
| `func_800B71F4` | `1E8F430.c:480` | the LUT, the filter and the colour |
| `func_800B7448` | `1E8F430.c:544` | a shadow FILLRECT, then a loop over `func_800B62CC` |

Edge case: `func_800E2180` and `func_800E32CC` follow a display list inside the asset (`func_800AF5F0` plus a frame offset, `1EBB4F0.c:216-225,795-798`). The host cannot see that list. Keep those two calls, and the sprite frames behind them, on the GBI path until phase C converts the assets.

Done when:

- The sprite records from the host, plus the decoder TEXRECTs that remain, equal the phase-A TEXRECT total on the 17 captures.
- With `sprites` off, the capture is byte-identical to phase A.
- With `sprites` on, the A6 per-capture mean difference is not higher than phase A by more than 1.0.
- A record with a destroyed texture handle draws nothing and adds 1 error.

### B4 Frame setup, scissor and camera

Inputs: `src/core2/1EC1380.c` and `src/core2/1EBCFC0.c:374-514`.

| Function | File:line | What it writes |
|---|---|---|
| `func_800E7A90` | `1EC1380.c:33` | `G_SETSCISSOR`, only when the value changed |
| `func_800E7B88` | `1EC1380.c:43` | G_DL of the init list and the cull mode |
| `func_800E7BC8` | `1EC1380.c:48` | `G_SETZIMG` |
| `func_800E7C28` | `1EC1380.c:55` | `G_SETCIMG`, scissor and a fill |
| `func_800E7CF4` | `1EC1380.c:64` | `G_SETCIMG` of the frame buffer |
| `func_800E7D4C` | `1EC1380.c:68` | scissor and a black fill |
| `func_800E7DAC` | `1EC1380.c:74` | the frame scissor |
| `func_800E7DE4` | `1EC1380.c:78` | depth image, fill, frame buffer |
| `func_800E7E70` | `1EC1380.c:87` | all of the above, in order |
| `func_800E7EC0` | `1EC1380.c:97` | pipe sync and the frame scissor |
| `func_800E7EF4` | `1EC1380.c:103` | `G_RDPFULLSYNC` and `G_ENDDL` |
| `func_800E7FF8` | `1EC1380.c:144` | geometry mode and segment 7 |
| `func_800E8078` | `1EC1380.c:151` | G_DL of segment 7 |
| `func_800E42F0` | `1EBCFC0.c:374` | the ortho projection and an identity model matrix |
| `func_800E44FC` | `1EBCFC0.c:453` | the persp norm, the view-projection and an identity |
| `func_800E4640` | `1EBCFC0.c:496` | the projection reload, or segment 8 |
| `func_800E46E0` | `1EBCFC0.c:512` | segment 8 |

- Read the camera state from `D_8012D500` with `MEM_W` and `MEM_B`. The state is visible in RDRAM.
- The float stack is `D_8007B4F0` in `src/core1/mlmtx.c:3-120`. The host gets the same floats.
- Convert each record into `bt_target_bind`, `bt_scissor`, `bt_viewport` or `bt_camera`.

The marker for a target bind must come at the `gfx` pointer of the `G_SETCIMG` word, not at the end of the function.

Done when:

- With `frame` on, the decoder's `BtFrameStats.targetBinds` is 0, because no `G_SETCIMG` word remains.
- The new host target count is 1 for each task that the phase-A stats show.
- With `frame` off, the capture is byte-identical to phase A.
- The A6 per-capture mean difference is not higher than phase A by more than 1.0.

### B5 Radar

Inputs: `src/overlays/sc/radar.c` and `src/core2/1E93280.c:6`.

- `scradar_entrypoint_1` (`radar.c:289`) already draws its images through `draw_2D_Image`. B3 converts those calls; check the radar tab in the capture.
- Keep `func_80800000_scradar` (`radar.c:58`) on the GBI path. It writes a fog colour and `E4/E1/F1` pairs whose tile state comes from the static list `D_8011A6E0` (`1E93280.c:11`), which the host does not decode.
- Keep the final sync writes at `radar.c:324-329` on the GBI path.
- Convert `func_800B9990` (`1E93280.c:6`) only if its list resolves to a static decode. Otherwise keep it.

Done when:

- With `radar` on, the radar images come from the host and the icons stay on the GBI path.
- Use `bt_read_screen_rgba8` on the radar rows: the number of icon pixels does not change.
- The A6 per-capture mean difference is not higher than phase A by more than 1.0.
- The overlay writes no new GBI word: `git diff --stat` on `radar.c` is empty.

### B6 Crash screen check

Inputs: `src/overlays/gz/public.c`, `src/core1/1E34E70.c:25` and `src/core1/1E34F80.c`.

`gz/public.c` writes no display list. It sends text to the CPU console:

- `func_8001D3D8` (`1E34E70.c:25`) sets the cursor through `func_8001D9CC` (`1E34F80.c:174`).
- `func_8001D800` (`1E34F80.c:101`) stores the character in the 30x56 buffer.
- `func_8001DA60` (`1E34F80.c:203`) blits the 5x7 font from `D_8003F778` (`1E34F80.c:60-86`).

The VI present path already shows a buffer that the RDP did not draw (`frame_rdp.c:394-472`). Do not convert this path. A `bt_draw_quad` for each glyph is a phase E option.

Done when:

- `grep -c "Gfx\|gDP\|gSP" src/overlays/gz/public.c` prints 0.
- A capture of the crash screen shows the console text through `bt_present_rgba8`.
- The A6 median does not change, because B6 changes no pixel.

### B7 Default and the A6 gate

1. Make each group default on with `?render=bt`.
2. Run the 17 captures with each group alone and with all groups on.
3. Write the table of results to `/home/ward/source/bt-bench/tmp/render/b7/`.
4. Keep `BT_PHASEB` and `?phaseb=` for one release.

Done when:

- The all-groups A6 median is not higher than 17.61 by more than 1.0.
- Each group alone is not higher than phase A by more than 1.0.
- The 90 s Node capture shows 0 lookup failures, 0 unknown opcodes and 0 renderer errors.
- The host record count is greater than 0 for each group.
- `?render=bt&phaseb=` (empty list) gives the phase-A frames byte for byte.

## Not in phase B

These stay on the GBI path until phase C converts the assets:

- The display lists inside the type-6 sprite assets (`func_800E2180`, `func_800E32CC`).
- The text pattern TLUT list (`func_800B7EA0`).
- The radar icon list (`D_8011A6E0`).
- The rain (`func_800B956C`, `func_800B97A4`).
- The model draws, the geo walk and the segment 3, 6 and 7 lists.

## Risks

1. **The weak-symbol override.** The mechanism needs clang (`notes/recomp-host-calls.md`, section 2). The web build uses Emscripten. A native GCC port must change the config.
2. **The record buffer and a re-sent task.** The port can send a yielded task again (`src/core1/1E2B840.c:331,374`). A second decode of the same list reads the same slots again. That is correct while the ring has not written them again, and the sequence check catches the other case. Label: guess, not yet measured.
3. **The marker size.** One byte of the opcode carries the low index bits. A record past 4096 is lost with one error. Label: guess that 4096 is enough.
4. **The text pattern frame.** It falls back to the GBI path. The A6 number must count those frames as a skipped group.
5. **The A6 threshold.** A 1.0 rise allows small rounding changes in the 5551 fills. The lead sets the final number.
