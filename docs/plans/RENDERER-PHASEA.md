# Renderer Phase A: project plan

- **Lead:** plans, reviews and merges.
- **Workers:** CustomCode subagents, in the model rotation of Phase 0.
- **Source:** `RENDERER-PLAN.md`, section 8, "Phase A".
- **Decision:** the owner started Phase A on 2026-12-06, in parallel with the fix of DEC-72.

## Goal

Draw the whole game in the web port through `gbi_decode` and `bt_gfx`. Then remove GLideN64.

- The port gives the display list of each frame to the renderer through `send_dl` (`notes/recomp-host-calls.md`, section 7).
- The decoder reads the display list from RDRAM. It calls `bt_gfx` for each draw.
- GLideN64 stays as the default until the new path is equal to it on the test frames. A URL setting selects the new path.

## Rules for every task

1. The rules of `RENDERER-PHASE0.md` ("Rules for every task") apply.
2. The port harness is in `projects/wasm-port` after task A0. Do not edit the harness in `/home/ward/source/bt-bench/wasm/game`. The owner's playable build comes from it.
3. Each task that changes the port builds in its own copy: `/home/ward/source/bt-bench/wasm/build-<task>`. Do not write in `game-build-nm` or in `/home/ward/source/bt-web-local`.
4. Measure with RDRAM captures (`notes/wasm-port-status.md`, section 5). Do not look at frames. The lead or a Sonnet or Opus agent looks at a maximum of 4 frames for each change.
5. Do not commit recompiled code, RDRAM dumps or frames.

## Tasks

| Task | What | Depends on | First model | Turns | Status |
|---|---|---|---|---|---|
| A0 | Put the hand-written port harness in `projects/wasm-port`, with a build script | — | MiMo | 100 | to do |
| A1 | Frame census: the GBI commands, microcodes and RDP state that whole frames use (investigation) | — | Luna | 80 | to do |
| A2 | Interfaces and stubs: `bt_frame.h`, decoder callbacks for frame commands, the `?render=bt` switch | A0, A1 | lead plan, then DeepSeek | 100 | to do |
| A3 | Frame geometry: projection, viewport, scissor, lighting, fog, cull | A2 | MiMo | 120 | to do |
| A4 | RDP rectangles and targets: fill, TEXRECT, color and depth images, frame copies | A2 | Luna | 120 | to do |
| A5 | Combiner and blender modes that the census finds | A2 | DeepSeek | 120 | to do |
| A6 | A/B oracle: native replay draws the same capture with GLideN64 and with `bt_gfx`, and gives pixel differences | A2 | Ling | 80 | to do |
| A7 | Make `bt_gfx` the default and remove GLideN64 from the build | A3-A6 | next in rotation | 80 | to do |

Concurrency: a maximum of 3 workers at the same time, with the DEC-72 run.

1. Run A0 and A1 at the same time.
2. The lead writes the A2 interfaces from the A1 census. A worker builds the stubs.
3. Then run A3, A4, A5 and A6 at the same time.
4. Then run A7.

## Facts from the A1 census

- **Source:** 17 matching captures, VI 300 to 5100: 205 graphics tasks and 648,984 commands, with 0 unknown opcodes. The census is in `/home/ward/source/bt-bench/tmp/render/a1/`.
- **Microcode:** all tasks use F3DEX2 NoN FIFO (text 0x80039120). There is no S2DEX and no G_LOAD_UCODE.
- **Targets:** 562 G_SETCIMG with 4 distinct color targets, and one depth address.
- **Rectangles:** 3,225 TEXRECT, 486 FILLRECT and 405 SETSCISSOR.
- **State:** 93 distinct render modes and 8 combiner pairs.
- **MOVEMEM:** only index 0x08 (viewport).
- **MOVEWORD:** indexes 0x02 (NUMLIGHT), 0x04 (CLIP), 0x06 (SEGMENT) and 0x0E (PERSPNORM).
- **Not seen:** G_CULLDL and G_BRANCH_Z.

## Interfaces (task A2)

A2 adds one module, `bt_frame`, between `gbi_decode` and `bt_gfx`. The port calls only `bt_frame`.

```c
/* include/bt_frame.h, C99 */
typedef struct {
    const uint8_t *rdram;  /* byte 0 = 0x80000000 */
    uint32_t rdramSize;
    int wordSwapped;       /* 1 = recomp layout: each 32-bit word is little-endian */
    int width, height;     /* N64 frame size, for example 320x240 */
} BtFrameDesc;

typedef struct {
    uint32_t tasks, commands, tris, texrects, fillrects;
    uint32_t targetBinds, unknownOps, errors;
} BtFrameStats;

int  bt_frame_init(const BtFrameDesc *d);  /* after bt_init */
int  bt_frame_draw_task(uint32_t dlAddr, BtFrameStats *stats);  /* one graphics task */
void bt_frame_end_frame(void);             /* at VI: finish the frame */
void bt_frame_shutdown(void);
```

A2 also does these changes. Later tasks then work in separate files and do not conflict.

1. **Memory access.** `GbiMemory` gets a `wordSwapped` flag. `gbi_decode.h` exports `gbi_read8`, `gbi_read16` and `gbi_read32`. All readers of RAM use them, also the texture loads. The model viewer passes 0, and the port passes 1.
2. **Shared material code.** Move `resolve_tile`, `get_texture`, `render_class`, `texture_is_cutout_mask` and `build_material` from `tools/bt_view.c` to `src/material.c`, with `include/material.h`. The viewer and `bt_frame` both use them. The viewer output must not change.
3. **Stub files.** Each later task owns one file:
   - `src/frame_geom.c` (A3): triangles, matrices, viewport, perspective normalisation, lights and fog.
   - `src/frame_rdp.c` (A4): FILLRECT, TEXRECT, scissor, and color and depth targets by address.
   - `src/frame_material.c` (A5): the material cache, from `GbiState` to `BtMaterial`.
   - `src/frame.c` (A2): the `bt_frame_*` functions, which connect the decoder callbacks to the three files.
4. **Port switch.** After A0, the port reads `?render=bt`. With it, the port calls `bt_init`, `bt_frame_init` and `bt_frame_draw_task` in `send_dl`, and `bt_frame_end_frame` in `update_screen`. Without it, the port uses GLideN64 as before.

## Done when

1. The A6 oracle shows that the new path and GLideN64 give the same frames on the test captures. The lead sets the threshold from A6.
2. The intro, the title screen and one world play in the browser with `?render=bt`. The owner checks this.
3. A7 removes GLideN64. The web build and the 90 s capture pass.
