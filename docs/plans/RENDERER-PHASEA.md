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

## Done when

1. The A6 oracle shows that the new path and GLideN64 give the same frames on the test captures. The lead sets the threshold from A6.
2. The intro, the title screen and one world play in the browser with `?render=bt`. The owner checks this.
3. A7 removes GLideN64. The web build and the 90 s capture pass.
