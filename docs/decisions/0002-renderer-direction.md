# 0002: A native renderer for the long term

- **Date:** 2026-12-05
- **Status:** accepted
- **Project:** renderer, WebAssembly port

## Decision

1. Now: fix the WebAssembly port with the GLideN64 renderer.
2. Long term: write a native renderer. The decomp calls it directly. It draws the game's models and scenes from their data, with a modern graphics API.

## Why

- GLideN64 emulates the N64 graphics hardware. In a web browser, this is slow and shows graphics errors.
- The decomp gives the C of the game. The C can give the models and the scenes directly to a native renderer. Then no emulation of the graphics hardware is necessary.
- A native renderer can use features that the N64 did not have, for example a higher resolution.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Use GLideN64 permanently. | The speed and the graphics errors in the browser stay. |
| Write a new emulator of the graphics hardware. | It has the same speed problem, and it is a large task. |

## Results

- Phase 0 of the renderer reads the assets, decodes the textures and the display lists, and draws models. See `docs/plans/RENDERER-PHASE0.md`.
- The renderer is in `projects/renderer`.
