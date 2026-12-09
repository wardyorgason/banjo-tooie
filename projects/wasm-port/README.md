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
| `config/` | The N64Recomp configs for the NM and matching variants. |
| `harness/` | The C++ and JavaScript harness, the CMake file and the graphics adapter files. |
| `web/` | The page files: `index.html`, `audio_worklet.js` and `serve.py`. |
| `scripts/` | `build.sh` and the patch scripts for the third-party GLideN64 tree. |

## Config

`config/` holds the N64Recomp config files for the NM variant and for the
matching variant. Each config has a hook on `func_800C2AB8`. The hook calls
`yield_self_1ms` in the busy-wait loop of that function, so the audio thread
and the scheduler thread can run (DEC-83).

`tools/gen_variant.sh` and `tools/gen_bt_config.py` write `bt.us.toml` again
and drop the hook. Copy the hook back from `config/` after each run of those
tools.

The NM variant comes from the `workers/webplay` ELF. The matching variant
comes from the `workers/gate` ELF.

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

The Node build reads the ROM from `BT_ROM_HOST_DIR`. Run the 90 s capture
with `wasm/tmp/measure.sh`. Read section 5 of
`docs/notes/wasm-port-status.md` for the test details.

## Pad script

The Node build reads `BT_PAD_SCRIPT` when the run has the `--pad` argument.
The value is a comma list of `ms:buttons` entries. `ms` is the time in
milliseconds from the first input poll. `buttons` is the N64 button bits in
decimal.

Each entry presses its buttons from its time until the time of the next entry.
For example, `Start` is bit 0x1000 and `A` is bit 0x8000. This script presses
Start at 2 seconds, releases it at 2.5 seconds and presses A at 3 seconds:

```sh
BT_PAD_SCRIPT="2000:4096,2500:0,3000:32768" node bt.js --pad
```

The harness reports the number of entries when it reads the value:

```
bt-wasm: pad script with 3 steps
```

If you set `BT_PAD_FRAMES`, the step times are frames instead of milliseconds.
A slow build then presses the same buttons at the same game frame.

The harness skips an entry that is not of the form `ms:buttons`. It reports
the byte offset of the entry and continues with the other entries. It does
not stop the run.

With no `BT_PAD_SCRIPT`, the pad reports no button pressed, as before.

## Skip the intros

The page has a key help table. Two intros play before the game starts:

| Intro | Key | What occurs |
|---|---|---|
| The title intro (map 0x18B) | `Enter` (Start) | The game goes to the file select. |
| The new-game intro (maps 0xA1 to 0xAC) | `F8` | The game goes to Spiral Mountain (map 0xAF). |

`F8` presses B for 200 ms. The original game skips the new-game intro when
B goes down (`func_808005AC_chintroticker` reads pad button index 1, B).
Thus `C`, the B key of the page, also skips the intro. `F8` does not change
the game code.

Node check: a pad script presses B at 55 s (`55000:16384,55100:0`, with
`BT_PAD_FRAMES`). The map then changes from 0xA1 to 0xAF. The matching build
and the NONMATCHING build give the same result.

## Settings panel

The page reads no URL parameters. The Settings panel in the top panel holds
the renderer options in one object in `localStorage` under the key
`bt-settings`. The panel is the only way to change them.

| Control | Field | Default |
|---|---|---|
| Renderer | `render` | `main` (GLideN64) |
| Phase B groups | `phaseb` | no group |
| Converted models (phase C) | `phasec` | off |
| Scale | `scale` | 1 |
| Texture pack | `texpack` | none |
| Sound at start | `sound` | on |
| Log every console line | `log` | off |

The Phase B groups and the scale show only when the renderer is the new one.
"Apply and restart" saves the object and reloads the page, because the game
must restart for a change to take effect. The server log and the gamepads are
always on.

## Renderer choice

The page uses GLideN64 by default. The Settings panel selects the bt renderer
or the proxied-GL fallback. The bt renderer needs a WebGL2 browser context.
The Node build has no GL and uses `BT_RENDER=bt` to decode tasks and report
task, triangle and error counts.

The bt page can run from a separate site directory. Copy the files from
`web/`, `bt_web.js`, `bt_web.wasm`, `rom.z64` and `rom.json` into that directory.
Serve it on loopback, for example with `python3 -m http.server 8082 --bind 127.0.0.1`.

## Replacement textures (DEC-115)

The bt renderer loads a replacement texture pack (DEC-107): a folder with
`manifest.json` and the `tex/` PNGs it names. Both builds take it before the
game starts, and both ignore it when it is not there.

Node sets `BT_TEXPACK_HOST_DIR`; `pre.js` mounts that folder on the host at
`/texpack`, the same way it mounts the ROM at `/rom`, and sets `BT_TEXPACK`.
The renderer then reads `BT_TEXPACK`:

```sh
BT_RENDER=bt BT_TEXPACK_HOST_DIR=/path/to/pack timeout 20 node bt.js
```

One warning names a pack that will not load, and the run draws the originals:

```
[bt-render] warning: texpack /texpack: cannot open /texpack/manifest.json (using the original textures)
```

On the page, the Settings panel takes a site-relative path in its texture
pack field. The page fetches `manifest.json` and the PNGs it names,
8 at a time, with progress in the status line. It writes them into MEMFS at `/texpack` and passes
`--texpack=/texpack`. The path allows only letters, digits, `_`, `.`, `-` and
`/`, and never `..`. A rejected path, a missing pack or a fetch error logs one
warning and the game starts with the original textures. Only the new renderer
uses the pack.

With a pack loaded, the frame line carries its counters and the exit prints one
totals line:

```
[bt-render] frame=600 ... texpack-hits=412 texpack-misses=98 texpack-decoded=57
[bt-render] texpack entries=10568 hits=412 misses=98 decoded=57 bad-png=0
```

Without a pack, neither line appears and the run is as it was before.

## Converted-model pack (phase C)

The Settings panel loads the converted-model pack from the site folder
`meshpack/` after you tick its Converted models box.
`tools/meshpack_manifest.py <dir>` writes the pack's `manifest.json` from its
`.btm` files. The page fetches the manifest and its files, writes them into
MEMFS at `/meshpack`, and passes `--phasec` and `--meshpack=/meshpack`. A
missing pack or a fetch error logs one `[page] meshpack:` warning, and the
game starts without the pack and without `--phasec`.

## Server log (DEC-120)

The page sends its log to the server that serves it (port 8082). Ward does not
copy the console output. The log also survives a frozen main thread.

1. Open the page.
2. Find the session id in the status panel, for example
   `20261207-142012-a4f2`.
3. Read the log in `/home/ward/source/bt-bench/tmp/weblog/<session>.log`.

The server writes a timestamp before each line. The log has four parts:

| Prefix | Source |
|---|---|
| (none) | A line from the page or from the game, through `Module.print`/`printErr`. |
| `[page]` | A status line from the page, every 2 seconds. |
| `[ring]` | A line from the wasm log ring (`harness/btlog.cpp`). |
| `[worker]` | A stall record from the page's worker. |

The game writes its `[bt-render] frame=` and `[renderer] VI frame` lines into
the ring, and so into the log. A plain Web Worker reads the ring out of the
shared wasm memory and POSTs the new lines every 500 ms. The worker is not an
Emscripten pthread, so it keeps running while the browser main thread is busy
or frozen.

The page increments a heartbeat once for each animation frame. If the heartbeat
does not change for more than 2 seconds, the worker writes one line:

```
[worker] MAIN STALLED phase=SEND_DL_BEGIN arg=0 set 2345 ms ago, no heartbeat for 2100 ms
```

The phase names the main-thread task that was running: `SEND_DL_BEGIN`,
`UPDATE_SCREEN_BEGIN`, `FRAME_END_FRAME`, `PRESENT_BEGIN`, `TEXPACK_LOAD` or
`IDLE`. The worker writes the line again every 5 seconds until the heartbeat
moves.

A failed POST drops its lines and the page continues.

**Caution:** the log holds text from the game. Keep it in
`bt-bench/tmp/weblog/`, and do not send it to an external service.

## Internal resolution scale

The Scale select in the Settings panel (1..4) and `BT_SCALE=N` set the internal
resolution scale of the bt renderer (DEC-100, DEC-114). The bt renderer draws
at N times the N64 size, and reads back at N64 size. The default is 1. A value
outside 1..4 clamps into the range, so a bad value never stops the run.
