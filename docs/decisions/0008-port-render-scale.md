# 0008: The port gives the bt renderer its internal resolution scale

- **Date:** 2026-12-07
- **Status:** accepted
- **Project:** WebAssembly port

## Decision

The page argument `?scale=N` and the Node variable `BT_SCALE` set the internal
resolution scale of the bt renderer. N is 1 to 4, and the default is 1.

The page turns `?scale=N` into the `--scale=N` argument, as it does for the
`?gl-*` settings. `main.cpp` reads the environment variable and the argument,
and stores the scale through `btweb::set_render_scale`. The definitions live in
`btweb_render.cpp`, because the Node target compiles that file but not
`web_io.cpp`. `btweb_render.cpp` passes the scale to `BtFrameDesc` and
`BtInitDesc`.

A value outside 1..4 clamps into the range, and a text that is not a number
never becomes an argument. A bad value does not stop the run.

## Why

- DEC-100 added the scale to the renderer, but the port passed no scale, so the
  bt renderer always drew at the N64 resolution.
- Ward asked for `?render=bt&scale=2` to draw at 640x480 inside.
- One switch serves the page and Node: the browser build has no environment,
  and Node has no page.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Store the scale in `web_io.cpp`, like the render mode. | The Node target does not compile `web_io.cpp`, so the Node path does not link. |
| Call `bt_gfx_set_scale` after the init. | `BtFrameDesc` and `BtInitDesc` both take the scale, and the frame path reads it at init. |

## Results

- `BT_SCALE=2` under Node prints `[bt-render] BT_SCALE=2 -> scale 2` and
  `[bt-render] internal resolution scale: 2`.
- With no setting, the scale is 1.
- `BT_SCALE=9` clamps to 4; `--scale=abc` stays at 1. Both runs finish without
  an error.
- The harness CMakeLists lists `src/bt_record.c` in `bt_renderer` now, and
  compiles it with `-matomics -mbulk-memory`: the record ring of DEC-110 and
  DEC-111 uses compiler atomics, which Emscripten lowers to wasm atomics.
