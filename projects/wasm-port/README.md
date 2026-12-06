# WebAssembly port

This project runs Banjo-Tooie in a web browser.

This folder holds the hand-written files of the port harness. The harness
builds the game code into `bt.wasm` (Node) and `bt_web.wasm` (browser).
Only code that a person or an agent wrote comes into this folder.
Recompiled code, the ROM, RDRAM, third-party code and build output stay out
of git.

## Layout

| Folder | Contents |
|---|---|
| `harness/` | The C++ and JavaScript harness, the CMake file and the graphics adapter files. |
| `web/` | The page files: `index.html`, `audio_worklet.js` and `serve.py`. |
| `scripts/` | `build.sh` and the patch scripts for the third-party GLideN64 tree. |

## Build

The build needs the parts that stay outside the repository: the
N64ModernRuntime, the generated code of one variant, the GLideN64 tree and
emsdk. `scripts/build.sh` takes their paths as variables with today's paths
as defaults.

```sh
bash scripts/build.sh nm /home/ward/source/bt-bench/wasm/build-a0
```

The script writes `bt_web.wasm` and `bt.js` into the build folder that you
name. The default build folder is
`/home/ward/source/bt-bench/wasm/build-a0`.

**Caution:** the script only reads the old folders. Do not write into
`/home/ward/source/bt-bench/wasm/game` or into `wasm/game-build-nm`. The
owner's playable build comes from them.

## Documents

| Document | Contents |
|---|---|
| [docs/plans/WASM-PLAN.md](../../docs/plans/WASM-PLAN.md) | The plan for the port. |
| [docs/plans/RENDERER-PHASEA.md](../../docs/plans/RENDERER-PHASEA.md) | The Phase A plan that changes this harness. |
| [`docs/notes/wasm-port-status.md`](../../docs/notes/wasm-port-status.md) | The current status, the tools and the open items. |
| [`docs/decisions/0002-renderer-direction.md`](../../docs/decisions/0002-renderer-direction.md) | The decision about the renderer for the port. |

## Test

The Node build takes the ROM from `BT_ROM_HOST_DIR`. Run the 90 s capture
with `wasm/tmp/measure.sh` and read `docs/notes/wasm-port-status.md`,
section 5.
