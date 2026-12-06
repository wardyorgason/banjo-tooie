# WebAssembly port: current status

- **Date:** 2026-12-05
- **Project:** WebAssembly port
- **Earlier status:** `wasm-handover-8.md`. Read it before this note.

## Summary

- The NONMATCHING web build uses the latest decomp tree.
- A separate local page loads the ROM by itself.
- These problems have fixes: WebGL2 buffer maps, no sound (a workaround), a black picture in proxy mode, an intro that never started, and `glEnable`/`glDisable`.
- Nobody has checked a frame in a real browser yet. Section 9 lists the open items.

## 1. NONMATCHING web build

### Source and script

- Decomp source: the Windows worktree `banjo-tooie-wt/gate` at `a8d91130` (not changed).
- Sync and full pipeline script: `/home/ward/source/bt-bench/tmp/webnm/syncbuild.sh`. Its log is `tmp/webnm/syncbuild.log`.

The script does these steps:

1. It runs `rsync` on `src/` and `include/` with `--delete` into `workers/wasmnm`.
2. It copies `Makefile`, `tools/nm_*.py` and `nonmatching_exclude.txt` into `workers/wasmnm`.
3. It appends `tmp/webnm/port_nm_exclude.txt` to the `nonmatching_exclude.txt` of wasmnm, after the copy from gate (section 3.2).
4. If the headers changed, it deletes `build/us-nm/src` with `rm`.
5. It runs `tmp/wasmnm/build.sh`.
6. It runs `gen_variant.sh nm`.
7. It runs `make bt bt_web` in `game-build-nm`.

### First rebuild of this session

- The headers did not change this time.
- Matching build: OK.
- NONMATCHING ROM: 35086768 bytes (0x21760B0). Runtime hash `BT_ROM_HASH` 0x4098D1A88363988E.
- NONMATCHING N64Recomp: Function count 42441, no warnings.
- Node, 90 s (`wasm/tmp/nmlatest.log`):
  - 60.00 VI/s and 20.00 DL/s (also in the second half);
  - first DL at 2.1 s, 1757 DLs;
  - ~4.2 M audio samples (real time);
  - core2 is now 0xA6780 bytes at 0x8007D4E0;
  - no error, abort or lookup-fail lines.

The build changed again after the sound workaround (section 3.2).

## 2. Local page: `/home/ward/source/bt-web-local`

- The repository is a git repository on branch `main`. The first commit was `d313246`. The page and worklet commit is `8fc667b` (section 3.3). Nobody pushed.
- Tracked files: `.gitignore`, `README.md`, `audio_worklet.js`, `index.html`, `prepare.sh`, `serve.py`, `tools/prepare_rom.py`.
- `site/` is git-ignored.

### `./prepare.sh`

1. It copies `bt_web.js`/`.wasm` (and `.wasm.map`/`.worker.js` if they are present) from `wasm/game-build-nm` into `site/`.
2. It runs `tools/prepare_rom.py` on `variants/nm/rom/banjotooie_decompressed.z64`.

`tools/prepare_rom.py` does these actions:

- It converts `.v64`/`.n64` to `.z64`.
- It checks the header name and the size (>32 MB). It refuses the compressed retail ROM.
- It writes `site/rom.z64` and `site/rom.json`. `rom.json` holds the size, the sha256, the runtime hash from `variants/nm/bt_config.h`, and a timestamp.

The old page did no ROM processing. It passed the bytes from the picker or the fetch to `Module.romData`, and `web_pre.js` writes them to `/rom`. The runtime checks the XXH3 hash. Thus `rom.z64` is now a checked copy of the NONMATCHING ROM.

### The page

1. On load, the page fetches `rom.json`.
2. It fetches `rom.z64`. It shows the progress in %, and it checks the size against `rom.json`.
3. It runs the old header check.
4. It starts `bt_web.js`.

- The page has no file picker and no button.
- The copy diagnostics stay. They add a "prepared" row.
- Sound starts on the first click or key (the gesture rule of the browser).

### The server

```
python3 /home/ward/source/bt-web-local/serve.py --port 8081
```

- It listens on 127.0.0.1 only, with COOP/COEP.
- It serves only `/`, `index.html`, `audio_worklet.js` and the `site/` files.
- curl check: all 200, `rom.z64` 35086768 bytes, other paths 404.

## 3. Fixes

### 3.1 WebGL2 buffer maps

Symptom (the owner's browser test): the picture froze on an early frame. Chrome logged "glMapBufferRange access does not support MAP_READ or MAP_UNSYNCHRONIZED". The `FULL_ES3` `glMapBufferRange` of Emscripten supports only write maps.

The changes are in `wasm/gfx/GLideN64/src/Graphics/OpenGLContext/`, all under `__EMSCRIPTEN__`. `wasm/gfx/fix_map_webgl.py` applies them (backups `*.bak10`).

- `opengl_GLInfo.cpp`: `bufferStorage = false`.
- `opengl_ContextImpl.cpp`:
  - It always uses the UnbufferedDrawer. The port already selected it, because `bufferStorage` was false.
  - `createColorBufferReader` returns `ColorBufferReaderWithReadPixels`.
  - Before, it returned `ColorBufferReaderWithPixelBuffer` (`!isGLES2`). That reader maps the `PIXEL_PACK` buffer with `GL_MAP_READ_BIT`. This was the failing map: the map returned null, and the copy from the color buffer to RDRAM read null.
- `opengl_BufferManipulationObjectFactory.cpp`: `PBOReadBuffer` (depth buffer to RDRAM) reads with `glReadPixels` into a client `std::vector`, with no PBO bound and no map.
- `opengl_BufferedDrawer.cpp`: no buffer storage and no persistent map. `_updateBuffer` uses `glBufferSubData` (the code does not get there now).
- `opengl_ColorBufferReaderWithPixelBuffer.cpp`: `glReadPixels` into `m_pixelData` (the code does not get there now).
- Grep result: each remaining `glMapBufferRange`/`glBufferStorage` call is in a non-Emscripten branch, or in a class that the code no longer creates (`ColorBufferReaderWithBufferStorage`). The `ThreadedOpenGl` wrappers only pass calls through.

Rebuilt: `gfx/build/libgliden64.a`, and `bt_web` in `game-build-nm` and `game-build` (10:16). `prepare.sh` refreshed `bt-web-local/site`.

### 3.2 Sound: found and fixed (workaround)

Symptom (the owner's browser test, 2026-12-05, later): there was no sound. The game ran at 60 VI/s and 20 DL/s.

Investigation:

- Node probe: the Node renderer and audio in `main.cpp`. In `pre.js`, `BT_DUMP_HOST_DIR` mounts `/dump` and sets `BT_WAV_PATH`.
- The NONMATCHING game audio was all zeros: peak 0 for 42 s (WAV `tmp/webnm/nm-audio.wav`). The matching build had a peak of 4000-22000. Thus the page and the worklet were correct, and the NONMATCHING C was the cause.
- `tmp/webnm/bisect/bisect_audio.py` did a prefix search. It used its own folders `variants/nmb` and `game-build-nmb`, and the log `bisect/bisect.log`.
- Result: if the build uses the NONMATCHING C of **src/core1/1E42810.c** or of **src/core1/1E39CE0.c**, the audio is silent. If you exclude both files, the audio returns.
- `1E42810` holds -O0 audio functions: the `func_8002AD60` jump table, and `func_8002B7C8` / `func_8002BD40`, which build the command list. `1E39CE0` has the sequence player.
- The cause at function level is a decomp task. The gate tree did not change.

Port workaround:

- `tmp/webnm/port_nm_exclude.txt` lists the two files. `syncbuild.sh` appends it (section 1). The backup is `syncbuild.sh.bak1`.
- New NONMATCHING ROM: 35090768 bytes, `BT_ROM_HASH` 0xF01EC887CB6330B2.
- Node, 90 s (`wasm/tmp/nmlatest2.log`): 60 VI/s, 20 DL/s, audio not zero in each second (max peak 26036), no errors.

Drops: the worklet set `consumer_active` in its constructor. Thus, while the AudioContext was still suspended (before the click), the ring filled and dropped about 2.4 s. The worklet now sets it on the first `process()` call.

### 3.3 Picture: proxy fixed, main thread instrumented

Symptoms (the same browser test): the main-thread renderer showed one frame, then froze. `?render=proxy` was black. Reasoning did not find the cause of the freeze.

Proxy (black):

- The proxied context renders into the offscreen back buffer of Emscripten.
- Emscripten copies that buffer to the canvas only in `emscripten_webgl_commit_frame()`, or after an `emscripten_set_main_loop` iteration. This build has no main loop.
- Fix: when proxied, `gliden64_context.cpp` calls `emscripten_webgl_commit_frame()` after each `gln64UpdateScreen`. The Emscripten source shows that `commit_frame` blits `defaultFbo`.

Main thread (one frame). The investigation checked and excluded these causes:

- VI origin: it alternates 0x3BC6E0 / 0x3DE4A0 every 3 VI (Node probe).
- Swap mode: `bsOnVerticalInterrupt`, so `renderBuffer` runs every VI.
- Default framebuffer: 0, set by `DisplayWindowMupen64plus`.
- Overscan: off, and `activate()` binds framebuffer 0.
- The GLideN64 swap is a no-op for the libretro branch. Thus the browser composites after the task.
- The proxied calls are short sync tasks, so the main thread yields.

Not proven: an early exit from `renderBuffer`, or a copy from RDRAM over the rendered frame buffer (`FrameBuffer_CopyFromRDRAM` when `isValid()` fails).

Section 4 lists the new diagnostics.

Rebuilt: `libgliden64.a`, `bt_web` in `game-build-nm` and `game-build`, and `bt` (Node) in both. `bt-web-local` commit `8fc667b` (page and worklet). `prepare.sh` refreshed the site.

### 3.4 The intro never started: the copy protection saw a "tampered" console

Symptom (the owner, browser, both variants): a fixed background scene, no Dolby or Rare logos, and no title. Display lists ran at 20/s.

Investigation (matching variant, Node against mupen64plus on the same matching ROM):

- The map id `D_80132DC2` was 0x18B (startup intro) in both.
- The intro clock (`glintrosyncDll` state `D_80127194+0x444`, NONMATCHING 0x801249C8) advanced in the emulator, but stayed 0 in the port. The intro ticker actor never ran.
- RAM difference of 0x80100000-0x80300000. Port: `BT_RAM_DUMP`. Emulator: `dbgp.sh` `mem` dumps, `tmp/webnm/emu/m3`, `m4`. Compared with `tmp/webnm/peek.py` and scratch scripts.
  - The emulator had about 30 loaded overlays, including `gemarkersDll`, `chintrocam`, `chintrochar`, `gcintrotext` and `chbaddiesetup`.
  - The port spawned the player and unloaded all overlays at about 3.5 s. Then it kept only 9 utility overlays.

Cause: the copy protection of the game.

- Thread 3 (core1 `func_8001DE64`, `asm/core1/1E35920.s`) XORs two uncached RDRAM words (0xA02FB1F4, 0xA02FE1C0) with 0xAD090010 / 0xAD170014. On a console, the boot loader left exactly those values, so the result is 0. The thread stores the OR in `D_8007DB79`: port 0x14, emulator 0.
- `D_8007DA60` is the odd-FPR save area of thread 3. On the console, `D_8007DB50` / `D_8007DB54` (+0xF0 / +0xF4) hold 0xAD170014 / 0xAD090010 (read in mupen64plus). The port leaves them at 0, because it has no console exception handler.
- `gleeprom_entrypoint_0` / `glreflight_entrypoint_0` XOR those words with keys, and `gldbDll` changes them into flags (0x9C4+, 0x648+). With the zeros of the port, the game set its tamper flags, and it never prepared the intro scene.
- `func_80015D60` also builds the analog stick scale from `D_8007DB54` (0xE955CCDD - 0xAD090010 = 0.0125f). With 0, the scale was about -1.6e25.

Fix: `game/stubs.cpp` replaces `func_8001DE64`.

- The replacement keeps the PAL priority step and the 0x28 frame of the original.
- It writes `D_8007DB79` = 0, `D_8007DB50` = 0xAD170014 and `D_8007DB54` = 0xAD090010.
- Then it runs `func_8001DEE8` (the loop of the thread) as before.
- It logs `[protect] thread 3: ...`.
- The addresses come from `bt_config.h`: new `REF_ADDRS` 0x8007DB50, 0x8007DB54 and 0x8007DB79 in `tools/gen_bt_config.py`.
- The port regenerated the `bt_config.h` of both variants (NONMATCHING: 0x80079AA0 / AA4 / AC9; backups `bt_config.h.bak13`).
- The N64Recomp output did not change.

Result under Node:

- Matching: the intro clock runs in real time, and the game loads about 30 overlays (as in the emulator).
- NONMATCHING, 60 s: the same clock. At about 54 s, the map changes 0x18B -> 0x14F (the next intro scene).
- NONMATCHING, 90 s: 60 VI/s, 19.8 DL/s, audio peak 29948, no errors.

Rebuilt: `bt` and `bt_web` in `game-build-nm`, and `bt` and `bt_web` in `game-build`. `prepare.sh` refreshed the `bt-web-local` site (no page change).

### 3.5 `glEnable`/`glDisable` never operated in the port

Symptom (the owner): the browser picture was "really bad".

Cause:

- The `GLFunctions.h` of the libretro GLideN64 fork has `#define glEnable(T) wrEnable(S##T)`.
- This changes `GL_DEPTH_TEST`, `GL_BLEND`, `GL_CULL_FACE`, `GL_SCISSOR_TEST` and `GL_POLYGON_OFFSET_FILL` into the `SGL_*` indices of libretro glsm (0, 1, 4, 6, 2).
- The glsm state machine that translates them back is not in this build: `ptrEnable` is the real `glEnable`.
- Thus each `glEnable`/`glDisable` failed with `GL_INVALID_ENUM`. In the browser, the depth test, blending, face culling, scissor and polygon offset never became active. WebGL has no `glEnablei`, so blending was off too.

Fix:

- Under `__EMSCRIPTEN__`, `GLFunctions.h` passes the GL enum unchanged (backup `GLFunctions.h.bak15`).
- Rebuilt: `libgliden64.a` from clean, and `bt_web` in `game-build` and `game-build-nm`.

**Caution:** the Makefile has no header dependencies. After an edit of a header, run `rm -rf gfx/build/obj`.

Also: under `__EMSCRIPTEN__`, GLInfo forces `eglImage`/`eglImageFramebuffer` off. WebGL already reported no EGL extensions. This is important only for the native replay, where these settings made `GL_TEXTURE_EXTERNAL_OES` frame buffer textures and incomplete FBOs.

## 4. Diagnostics and URL settings on the page

New diagnostics (page rows):

- presents/s (`renderBuffer` got to the swap);
- `renderBuffer` outcomes (black / no buffer at the origin / removed);
- the drawn origin and size;
- canvas hash of framebuffer 0 every 30 VI (changes count, non-black %);
- GL errors (count, last);
- VI origin changes/s;
- canvas commits (proxy);
- game audio peak, worklet output peak, AudioContext state.

Code of the diagnostics:

- counters in GLideN64 `FrameBuffer.cpp` (`bt_gln64_counters`);
- the probe in `gliden64_context.cpp` (`gliden64_get_frame_stats`);
- Stats fields 13-27 in `web_io.hpp`;
- the copy in `main.cpp` `CountingGLideN64`.

URL settings for quick tests without a rebuild:

- `?gl-fbemu=0|1`
- `?gl-copy=0..3` (copy to RDRAM)
- `?gl-swap=0..2`
- `?gl-depth=0..2`
- `?gl-set=section.name=value,...`: about 35 GLideN64 settings (section 7)

How the settings get to GLideN64:

1. The page passes `--gl-*` arguments to `web_io.cpp` `parse_args`.
2. `parse_args` sets globals.
3. `gliden64_glue.cpp` `bt_gliden64_config_overrides()` applies them.
4. The `Config_LoadConfig` of the shim calls it.

If the picture still freezes, the suggested order is: `?gl-copy=0`, then `?gl-fbemu=0`.

## 5. Tools

### 5.1 Capture (Node, any variant)

```
BT_DUMP_HOST_DIR=<dir> BT_CAPTURE=vi:count[,vi:count] measure.sh bt.js <s> <log> [--pad]
```

For each window, the capture writes `cap_<vi>/events.bin` (display-list task headers and VI registers). It also writes an 8 MB RDRAM snapshot for each display list (`main.cpp`, namespace `capture`).

### 5.2 Native replay: see frames without a browser

- Location: `wasm/native` (docker image `bt-gl-native`, Dockerfile in `native/docker`).
- It builds the same GLideN64 sources natively, with the same defines (`__EMSCRIPTEN__`, GLES3, the same `#if` paths).
- It runs them on Mesa EGL + GLES 3 (llvmpipe, surfaceless pbuffer). `BT_GLES_VERSION=3.0` makes GLInfo select the feature level of WebGL 2.
- It replays a capture and writes each screen update as an image.
- The replay applies RDRAM between snapshots as a difference, so the RDRAM writes of GLideN64 stay.

Commands:

- `native/build.sh` builds the lib and the replay.
- `native/run_replay.sh <name>` (env `CAPDIR`) writes `tmp/webnm/frames/<name>/cap_<vi>/vi_*.png`.
- `native/experiments.sh` compares settings side by side.

Debug switches:

| Switch | What it shows |
|---|---|
| `BT_GL_DEBUG=1` | KHR_debug messages |
| `BT_ENABLE_CHECK=1` | invalid `glEnable` caps, with call sites |
| `BT_FEEDBACK_CHECK=1` | draws whose sampled texture is the bound FBO attachment, which WebGL rejects (0 found) |
| `BT_SIM_BEFORE_ENABLE_FIX=1` | the old browser behaviour, for before and after images |

### 5.3 References

- `native/emu_shots.sh <rice|glide64mk2> <dir> <frames>` (mupen64plus testshots).
- Glide64mk2 screenshots are blank under Xvfb/llvmpipe. Rice operates correctly.
- Timing: mupen frame k ~ port VI 3k (the game renders at 20 fps).
- Rice and the native replay were sufficient to find the bug in section 3.5.

### 5.4 Node-only probes in the harness

- `BT_PROBE_ADDRS`: words every 30 gfx iterations.
- `BT_TRACE_OVLS`: logs each entry call of those overlays.
- `BT_RAM_DUMP=start,len,n1,...`: writes to `BT_DUMP_HOST_DIR`.
- `BT_WAV_*`: audio.

## 6. Frames

The frames are in `tmp/webnm/frames`. They show game content: keep them there.

- `sheet-emu-rice*.png`: references.
- `replay0/1/2`: native replay before and after the EGL-image fix.
- `sheet-before-after-rice.png`, `sheet-pad-before-after-rice.png`: row 1 = the old browser behaviour (simulated), row 2 = fixed, row 3 = Rice.
  - The title scene gets the background fence (depth test). The attract scenes change blending.
  - The intro logo animations (the translucent N64 logo, the green Rare glow card) are correct. They agree with Rice at the same moment.

## 7. GLideN64 settings

- The `GLideN64.custom.ini` and `GLideN64.ini` of this fork have no Banjo-Tooie entry. The port never loaded the ini (`Config_LoadConfig` = defaults).
- The port keeps these GLideN64 defaults:
  - fb emulation on;
  - copyToRDRAM double buffer;
  - depth to RDRAM software;
  - LOD on;
  - N64 depth compare off;
  - native res factor 0.
- New: `?gl-set=section.name=value,...` (page) and `--gl-set=` (replay) set about 35 GLideN64 settings (the table in `gliden64_glue.cpp`).
- `BT_GL_DEFAULTS` (a compile-time string) is the location for port defaults. It is empty now.
- `?gl-fbemu/copy/swap/depth` still operate.

## 8. Backups and leftovers

- `*.bak10`: the WebGL2 buffer map fix (section 3.1), and the Node probes (`main.cpp`, `pre.js`).
- `*.bak11`: GLideN64 `FrameBuffer.cpp`, `gfx/src`, `gfx/shim`, `game/main.cpp`, `web_io.*`, `gliden64_glue.cpp`, and the `wasm/web` files.
- `*.bak12` / `*.bak13`: the copy-protection fix (section 3.4).
- `GLFunctions.h.bak15`: the `glEnable` fix (section 3.5).
- `syncbuild.sh.bak1`: the sound workaround (section 3.2).
- Leftovers from the bisect: `wasm/variants/nmb` and `wasm/game-build-nmb`. You can delete them.

## 9. Open items

- **No real-browser check.** Nobody tested the local page in a browser. Nobody checked a real-browser frame. Node has no renderer.
- **The cause of the frozen picture is not proven.** The proof does not show that the WebGL2 buffer map is the cause. The proof shows only the logged error.
- **Depth buffer to RDRAM.** WebGL2 does not permit `glReadPixels` of `GL_DEPTH_COMPONENT`. Thus the copy from the depth buffer to RDRAM probably gets a GL error and zeros. If the game needs it, use a depth-to-color shader pass.
- **Low audio levels at the start.** In the first seconds, the NONMATCHING RMS is lower than the matching RMS. Example: 186 against 963 in second 2.
  - The bisect run with files 1-35 excluded gave peak 4597. With 1-71 excluded, it gave 8565.
  - Thus another file in list positions 36-71 (core1/core2) possibly changes the levels. Nobody checked this. Timing is also a possible cause.
- **Input.** The GameCube adapter of the owner shows C-up held all the time. The page maps `axes[3] < -0.5` to C-up, and the axes of that adapter are different. Not changed.
- **Other copy-protection checks.** Nobody checked the odd-FPR areas of the other threads (`D_80045BA8`, `D_80078E48`, `D_8007E938`). Nobody checked other protection checks that possibly read console-only state. If later scenes break in unusual ways, compare the RAM with the emulator in the same way (section 3.4).
- **Other references not done.** GLideN64 as a mupen64plus plugin, and parallel-RDP (LLE) references.
- **WebGL-only differences that remain on the GLES path:**
  - Emscripten emulates the client-side vertex arrays of UnbufferedDrawer: one upload for each attribute for each draw. This is slow but correct.
  - The page has `preserveDrawingBuffer=false`.
  - The probe in `update_screen` reads pixels every 30 VI (a sync readback).
  - The copyToRDRAM double buffer does a sync full-frame `glReadPixels` every frame (a GPU stall in Chrome). If it is slow, try `?gl-copy=0`.
  - Release GLideN64 does not check shader compile errors. But a link failure aborts through `assert()`.

## 10. Refresh after new decomp merges

**Caution:** if the decomp tree is in a different location, edit `W=` in `syncbuild.sh` first.

```
/home/ward/source/bt-bench/tmp/webnm/syncbuild.sh     # edit W= if the decomp tree is elsewhere
cd /home/ward/source/bt-web-local && ./prepare.sh
python3 /home/ward/source/bt-web-local/serve.py --port 8081
```

1. Run `syncbuild.sh`.
2. Run `./prepare.sh` in `/home/ward/source/bt-web-local`.
3. Start the server.
