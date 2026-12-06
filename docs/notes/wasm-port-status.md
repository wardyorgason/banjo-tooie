# WebAssembly port handover 9 (2026-12-05, Claude Code session)

Read wasm-handover-8.md first. This session: NM web build refreshed from the latest decomp tree, and a
separate local page that loads the ROM by itself.

## NM rebuild
- Decomp source: Windows worktree `banjo-tooie-wt/gate` at a8d91130 (not changed).
- Sync + full pipeline script: `/home/ward/source/bt-bench/tmp/webnm/syncbuild.sh` (rsync src/ include/ with
  --delete, cp Makefile, tools/nm_*.py, nonmatching_exclude.txt into workers/wasmnm; rm build/us-nm/src if headers
  changed; then tmp/wasmnm/build.sh, gen_variant.sh nm, make bt bt_web in game-build-nm). Log: tmp/webnm/syncbuild.log.
- Headers were unchanged this time. Matching build: OK. NM ROM 35086768 bytes (0x21760B0), runtime hash
  BT_ROM_HASH 0x4098D1A88363988E. NM N64Recomp: Function count 42441, no warnings.
- Node, 90 s (`wasm/tmp/nmlatest.log`): 60.00 VI/s, 20.00 DL/s (also in the second half), first DL at 2.1 s,
  1757 DLs, ~4.2 M audio samples (real time), core2 now 0xA6780 bytes at 0x8007D4E0. No error/abort/lookup-fail lines.

## New repo: /home/ward/source/bt-web-local (git, branch main, commit d313246, nothing pushed)
- Tracked: .gitignore, README.md, audio_worklet.js, index.html, prepare.sh, serve.py, tools/prepare_rom.py.
- `./prepare.sh` copies bt_web.js/.wasm (and .wasm.map/.worker.js if present) from wasm/game-build-nm into `site/`,
  and runs tools/prepare_rom.py on variants/nm/rom/banjotooie_decompressed.z64: converts .v64/.n64 to .z64,
  checks the header name and size (>32 MB, refuses the compressed retail ROM), writes `site/rom.z64` and
  `site/rom.json` (size, sha256, runtime hash from variants/nm/bt_config.h, timestamp). `site/` is git-ignored.
- The old page did no ROM processing at all: it passed the bytes from the picker/fetch to Module.romData, and
  web_pre.js writes them to /rom. The runtime checks the XXH3 hash. So rom.z64 is today a checked copy of the NM ROM.
- Page: on load fetches rom.json, then rom.z64 (progress in %, size checked against rom.json), runs the old header
  check, starts bt_web.js. No file picker or button. Copy diagnostics kept (adds a "prepared" row). Sound starts on
  the first click or key (browser gesture rule).
- Server: `python3 /home/ward/source/bt-web-local/serve.py --port 8081`, 127.0.0.1 only, COOP/COEP, serves only
  /, index.html, audio_worklet.js and the site/ files. curl check: all 200, rom.z64 35086768 bytes, other paths 404.
- Not tested in a browser.

## WebGL2 buffer maps fix (Ward's browser test: picture froze on an early frame)
Chrome logged "glMapBufferRange access does not support MAP_READ or MAP_UNSYNCHRONIZED". Emscripten's
FULL_ES3 glMapBufferRange supports only write maps. Changes in `wasm/gfx/GLideN64/src/Graphics/OpenGLContext/`,
all under `__EMSCRIPTEN__`, applied by `wasm/gfx/fix_map_webgl.py` (backups `*.bak10`):
- opengl_GLInfo.cpp: `bufferStorage = false`.
- opengl_ContextImpl.cpp: always the UnbufferedDrawer (it was already chosen, because bufferStorage was false);
  createColorBufferReader returns ColorBufferReaderWithReadPixels. Before, it returned
  ColorBufferReaderWithPixelBuffer (`!isGLES2`), which maps the PIXEL_PACK buffer with GL_MAP_READ_BIT. That was the
  failing map: map returned null, and the color-buffer-to-RDRAM copy read null.
- opengl_BufferManipulationObjectFactory.cpp: PBOReadBuffer (depth buffer to RDRAM) reads with glReadPixels into a
  client std::vector, with no PBO bound and no map.
- opengl_BufferedDrawer.cpp: no buffer storage or persistent map; _updateBuffer uses glBufferSubData (not reached now).
- opengl_ColorBufferReaderWithPixelBuffer.cpp: glReadPixels into m_pixelData (not reached now).
- Grep: every remaining glMapBufferRange/glBufferStorage call is in a non-Emscripten branch or in a class that is no
  longer created (ColorBufferReaderWithBufferStorage). The ThreadedOpenGl wrappers only pass calls through.
- Rebuilt gfx/build/libgliden64.a, and bt_web in game-build-nm and game-build (10:16). bt-web-local/site refreshed
  with prepare.sh. Not checked in a browser (Node has no renderer).
- Open: WebGL2 does not allow glReadPixels of GL_DEPTH_COMPONENT, so the depth-buffer-to-RDRAM copy probably gets
  a GL error and zeros. If the game needs it, use a depth-to-color shader pass. The froze-picture cause is not proven
  to be this map; it is the logged error.

## Picture freeze and no sound (Ward's browser test, 2026-12-05 later)
Symptoms: the main-thread renderer showed one frame, then froze. `?render=proxy` was black. There was no sound. The
game ran: 60 VI/s, 20 DL/s.

### Sound: found and fixed (workaround)
- Node probe (main.cpp Node renderer/audio, pre.js `BT_DUMP_HOST_DIR` mounts /dump and sets `BT_WAV_PATH`): NM game
  audio was all zeros (peak 0 for 42 s; WAV `tmp/webnm/nm-audio.wav`). Matching build: peak 4000-22000. So the page and
  worklet were fine; the NM C was the cause.
- `tmp/webnm/bisect/bisect_audio.py` (prefix search, own dirs variants/nmb + game-build-nmb, log bisect/bisect.log):
  with either **src/core1/1E42810.c** or **src/core1/1E39CE0.c** built from its NONMATCHING C, the audio is
  silent. Exclude both and the audio comes back. 1E42810 holds -O0 audio functions (func_8002AD60 jump table,
  func_8002B7C8 / func_8002BD40 build the command list). 1E39CE0 has the sequence player. The function-level cause is a
  decomp job; the gate tree is unchanged.
- Port workaround: `tmp/webnm/port_nm_exclude.txt` lists the two files. syncbuild.sh appends it to wasmnm's
  nonmatching_exclude.txt after the copy from gate (backup syncbuild.sh.bak1). New NM ROM 35090768 bytes, BT_ROM_HASH
  0xF01EC887CB6330B2. Node 90 s (`wasm/tmp/nmlatest2.log`): 60 VI/s, 20 DL/s, audio non-zero in every second (max
  peak 26036), no errors.
- Still open: the NM RMS in the first seconds is lower than in the matching build (e.g. 186 against 963 in second 2).
  The bisect run with files 1-35 excluded gave peak 4597; with 1-71 excluded it gave 8565. So another file in list
  positions 36-71 (core1/core2) may change the levels. This is not checked; it could be timing.
- Drops: the worklet set consumer_active in its constructor, so while the AudioContext was still suspended (before
  the click) the ring filled up and dropped about 2.4 s. It now sets it on the first process() call.

### Picture: proxy fixed, main thread instrumented (not solved by reasoning)
- Proxy (black): the proxied context renders into Emscripten's offscreen back buffer. Emscripten copies that to the
  canvas only in emscripten_webgl_commit_frame() or after an emscripten_set_main_loop iteration, and this build has no
  main loop. Fix: gliden64_context.cpp calls emscripten_webgl_commit_frame() after each gln64UpdateScreen when
  proxied (Emscripten source checked: commit_frame blits defaultFbo).
- Main thread (one frame): checked and ruled out:
  - VI origin: it alternates 0x3BC6E0 / 0x3DE4A0 every 3 VI (Node probe).
  - Swap mode: bsOnVerticalInterrupt, so renderBuffer runs every VI.
  - Default framebuffer: 0, set by DisplayWindowMupen64plus.
  - Overscan: off, and activate() binds framebuffer 0.
  - The GLideN64 swap is a no-op for the libretro branch, so the browser composites after the task.
  - The proxied calls are short sync tasks, so the main thread yields.

  Not proven: a renderBuffer early exit, or a copy from RDRAM over the rendered frame buffer (FrameBuffer_CopyFromRDRAM
  when isValid() fails).
- New diagnostics (page rows):
  - presents/s (renderBuffer reached the swap);
  - renderBuffer outcomes (black / no buffer at the origin / removed);
  - the drawn origin and size;
  - canvas hash of framebuffer 0 every 30 VI (changes count, non-black %);
  - GL errors (count, last);
  - VI origin changes/s;
  - canvas commits (proxy);
  - game audio peak, worklet output peak, AudioContext state.

  Code: counters in GLideN64 FrameBuffer.cpp (`bt_gln64_counters`), probe in gliden64_context.cpp
  (`gliden64_get_frame_stats`), Stats fields 13-27 in web_io.hpp, copied in main.cpp CountingGLideN64.
- URL settings for quick tests without a rebuild: `?gl-fbemu=0|1`, `?gl-copy=0..3` (copy to RDRAM),
  `?gl-swap=0..2`, `?gl-depth=0..2`. Path: the page passes `--gl-*` arguments to web_io.cpp parse_args, which sets
  globals; gliden64_glue.cpp `bt_gliden64_config_overrides()` applies them; the shim's Config_LoadConfig calls it.
  Suggested order if it still freezes: `?gl-copy=0`, then `?gl-fbemu=0`.
- Backups: `*.bak11` (GLideN64 FrameBuffer.cpp, gfx/src, gfx/shim, game/main.cpp, web_io.*, gliden64_glue.cpp,
  wasm/web files); `*.bak10` for the Node probes (main.cpp, pre.js).
- Rebuilt libgliden64.a, bt_web in game-build-nm and game-build, and bt (Node) in both. bt-web-local commit 8fc667b
  (page and worklet); site refreshed.
- Leftovers from the bisect: wasm/variants/nmb and wasm/game-build-nmb (can be deleted).
- Input: Ward's GameCube adapter shows C-up held all the time (the page maps axes[3] < -0.5 to C-up; that adapter's
  axes differ). Not changed.

## Intro never starts (fixed): the copy protection saw a "tampered" console
Symptom (Ward, browser, both variants): a fixed background scene, no Dolby or Rare logos, no title. Display
lists ran at 20/s.

How I found it (matching variant, Node against mupen64plus on the same matching ROM):
- Map id D_80132DC2 was 0x18B (startup intro) in both.
- The intro clock (glintrosyncDll state D_80127194+0x444, NM 0x801249C8) advanced in the emulator but stayed 0 in
  the port. The intro ticker actor never ran.
- RAM diff of 0x80100000-0x80300000 (port: `BT_RAM_DUMP`; emulator: dbgp.sh `mem` dumps,
  `tmp/webnm/emu/m3`, `m4`, compared with `tmp/webnm/peek.py` / scratch scripts):
  - The emulator had about 30 loaded overlays, including gemarkersDll, chintrocam, chintrochar, gcintrotext and
    chbaddiesetup.
  - The port spawned the player, unloaded everything at about 3.5 s, and then kept only 9 utility overlays.
- Cause: the game's copy protection.
  - Thread 3 (core1 func_8001DE64, asm/core1/1E35920.s) XORs two uncached RDRAM words (0xA02FB1F4, 0xA02FE1C0)
    with 0xAD090010 / 0xAD170014. On a console the boot loader left exactly those values, so the result is 0. It
    stores the OR in D_8007DB79: port 0x14, emulator 0.
  - D_8007DA60 is thread 3's odd-FPR save area. On the console, D_8007DB50 / D_8007DB54 (+0xF0 / +0xF4) hold
    0xAD170014 / 0xAD090010 (read in mupen64plus). The port leaves them at 0 (no console exception handler).
  - gleeprom_entrypoint_0 / glreflight_entrypoint_0 XOR those words with keys, and gldbDll turns them into flags
    (0x9C4+, 0x648+). With the port's zeros the game set its tamper flags, and the intro scene never set up.
  - func_80015D60 also builds the analog stick scale from D_8007DB54 (0xE955CCDD - 0xAD090010 = 0.0125f). With 0
    the scale was about -1.6e25.
- Fix: `game/stubs.cpp` replaces func_8001DE64. It keeps the original's PAL priority step and its 0x28 frame, writes
  D_8007DB79 = 0, D_8007DB50 = 0xAD170014 and D_8007DB54 = 0xAD090010, then runs func_8001DEE8 (the thread's loop)
  as before. It logs `[protect] thread 3: ...`. The addresses come from bt_config.h: new REF_ADDRS 0x8007DB50,
  0x8007DB54 and 0x8007DB79 in tools/gen_bt_config.py. Both variants' bt_config.h were regenerated (NM:
  0x80079AA0 / AA4 / AC9; backups bt_config.h.bak13). N64Recomp output is unchanged.
- Result under Node:
  - Matching: the intro clock runs in real time and about 30 overlays are loaded (as in the emulator).
  - NM, 60 s: same clock, and at about 54 s the map changes 0x18B -> 0x14F (the next intro scene).
  - NM, 90 s: 60 VI/s, 19.8 DL/s, audio peak 29948, no errors.
- Rebuilt bt and bt_web in game-build-nm, and bt and bt_web in game-build. bt-web-local site refreshed (no page
  change).
- Node-only probes left in the harness: BT_PROBE_ADDRS (words every 30 gfx iterations), BT_TRACE_OVLS (log every
  entry call of those overlays), BT_RAM_DUMP=start,len,n1,... (to BT_DUMP_HOST_DIR), BT_WAV_* (audio).
  Backups: *.bak12 / *.bak13.
- Not checked: other threads' odd-FPR areas (D_80045BA8, D_80078E48, D_8007E938) or other protection checks that
  may read console-only state. If later scenes break oddly, compare RAM with the emulator the same way.

## Rendering (Ward: browser picture "really bad")
### Main bug found and fixed: glEnable/glDisable never worked in the port
- The libretro GLideN64 fork's GLFunctions.h has `#define glEnable(T) wrEnable(S##T)`. This turns GL_DEPTH_TEST,
  GL_BLEND, GL_CULL_FACE, GL_SCISSOR_TEST and GL_POLYGON_OFFSET_FILL into libretro glsm's SGL_* indices (0, 1, 4, 6,
  2). The glsm state machine that would translate them back is not in this build: ptrEnable is the real glEnable.
- So every glEnable/glDisable failed with GL_INVALID_ENUM. In the browser the depth test, blending, face culling,
  scissor and polygon offset were never switched on. WebGL has no glEnablei, so blending was off too.
- Fix: GLFunctions.h passes the GL enum unchanged under `__EMSCRIPTEN__` (backup GLFunctions.h.bak15). Rebuilt
  libgliden64.a from clean (header change: the Makefile has no header dependencies, so do `rm -rf gfx/build/obj`
  after header edits), and bt_web in game-build and game-build-nm.
- Also: GLInfo forces eglImage/eglImageFramebuffer off under `__EMSCRIPTEN__`. WebGL already reported no EGL
  extensions; this only matters for the native replay, where it made GL_TEXTURE_EXTERNAL_OES frame buffer textures
  and incomplete FBOs.

### Tools: seeing frames without a browser
- Capture (Node, any variant): `BT_DUMP_HOST_DIR=<dir> BT_CAPTURE=vi:count[,vi:count] measure.sh bt.js <s> <log>
  [--pad]`. For each window it writes cap_<vi>/events.bin (display-list task headers and VI registers) plus an
  8 MB RDRAM snapshot per display list (main.cpp, namespace capture).
- Native replay: `wasm/native` (docker image bt-gl-native, Dockerfile in native/docker). It builds the same
  GLideN64 sources natively with the same defines (`__EMSCRIPTEN__`, GLES3, the same `#if` paths) and runs them on
  Mesa EGL + GLES 3 (llvmpipe, surfaceless pbuffer, `BT_GLES_VERSION=3.0` so GLInfo picks WebGL 2's feature
  level). It replays a capture and writes every screen update as an image.
  - `native/build.sh` builds lib + replay; `native/run_replay.sh <name>` (env `CAPDIR`) writes
    tmp/webnm/frames/<name>/cap_<vi>/vi_*.png; `native/experiments.sh` compares settings side by side.
  - Debug switches: `BT_GL_DEBUG=1` (KHR_debug messages), `BT_ENABLE_CHECK=1` (invalid glEnable caps with call
    sites), `BT_FEEDBACK_CHECK=1` (draws whose sampled texture is the bound FBO attachment, which WebGL rejects;
    0 found), `BT_SIM_BEFORE_ENABLE_FIX=1` (reproduces the old browser behaviour for before/after images).
- RDRAM between snapshots is applied as a diff, so GLideN64's own RDRAM writes survive.
- References: `native/emu_shots.sh <rice|glide64mk2> <dir> <frames>` (mupen64plus testshots). Glide64mk2 screenshots
  are blank under Xvfb/llvmpipe; Rice works. Timing: mupen frame k ~ port VI 3k (the game renders at 20 fps).
- Not done: GLideN64 as a mupen64plus plugin and parallel-RDP (LLE) references. Rice and the native replay were
  enough to find the bug above.

### Frames (tmp/webnm/frames, game content: keep there)
- sheet-emu-rice*.png: references. replay0/1/2: native replay before and after the EGL-image fix.
- sheet-before-after-rice.png, sheet-pad-before-after-rice.png: row 1 = old browser behaviour (simulated), row 2 =
  fixed, row 3 = Rice. The title scene gains the background fence (depth test) and the attract scenes change
  blending. The intro logo animations (translucent N64 logo, green Rare glow card) are correct: they match Rice at
  the same moment.

### Settings
- This fork's GLideN64.custom.ini and GLideN64.ini have no Banjo-Tooie entry, and the port never loaded the ini
  (Config_LoadConfig = defaults). GLideN64 defaults are kept: fb emulation on, copyToRDRAM double buffer, depth to
  RDRAM software, LOD on, N64 depth compare off, native res factor 0.
- New: `?gl-set=section.name=value,...` (page and replay `--gl-set=`) sets about 35 GLideN64 settings
  (gliden64_glue.cpp table). `BT_GL_DEFAULTS` (compile-time string) is the place for port defaults; it is empty now.
  `?gl-fbemu/copy/swap/depth` still work.

### Still open
- No real-browser frame was checked. WebGL-only differences that remain on the GLES path:
  - The client-side vertex arrays of UnbufferedDrawer are emulated by Emscripten: one upload per attribute per
    draw, so slow but correct.
  - The page has preserveDrawingBuffer=false.
  - The probe in update_screen reads pixels every 30 VI (a sync readback).
  - copyToRDRAM double buffer does a sync full-frame glReadPixels every frame (a GPU stall in Chrome). Try
    `?gl-copy=0` if it is slow.
  - Shader compile errors are not checked in release GLideN64, though a link failure would abort through
    assert().

## Refresh after new decomp merges
```
/home/ward/source/bt-bench/tmp/webnm/syncbuild.sh     # edit W= if the decomp tree is elsewhere
cd /home/ward/source/bt-web-local && ./prepare.sh
python3 /home/ward/source/bt-web-local/serve.py --port 8081
```
