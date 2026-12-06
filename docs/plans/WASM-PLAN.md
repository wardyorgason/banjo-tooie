# Banjo-Tooie in WebAssembly (static recompilation)

The owner chose option B on 2026-12-04: N64Recomp output, compiled to WebAssembly, with a browser runtime.

## Constraints

- The ROM stays on the owner's machine.
  - The browser page loads the ROM from a file picker into memory.
  - Do not bundle, upload or copy the ROM.
- Recompiled C and every build output (.o, .wasm, .js) contain game code.
  - Keep them only under `/home/ward/source/`.
  - Do not commit them.
- Do not use headless Chromium for tests. Each launch can cost a failed Windows logon.
  - Headless tests run the wasm in Node.js.
  - The owner looks at the page in the owner's own browser.
- The work folder is `/home/ward/source/bt-bench/wasm/` (WSL).
- The existing recomp test is in `/home/ward/source/bt-bench/recomp/` (N64Recomp, N64ModernRuntime, `bt/bt.us.toml`, `bt/RecompiledFuncs`).
- Option B uses the MATCHING ELF (original code). Thus it does not wait for the NONMATCHING boot fix or the accuracy check.

## Architecture

- **Game code:** N64Recomp output, compiled with emcc. It has 45,587 functions: core1/core2/boot + 851 overlays as relocatable sections.
- **Runtime:** N64ModernRuntime (librecomp + ultramodern), built with Emscripten. Pthreads need the COOP/COEP headers. Serve the page locally.
- **Overlays:** Banjo-Tooie loads its overlays itself. The game does these actions:
  - It reads an overlay from the ROM.
  - It decompresses the overlay.
  - It relocates the overlay to a heap address (`ovl_load`).
  - Later, it moves the overlay (`defragment_overlays` / `ovl_shift`).
  - It unloads the overlay.

  The port must register the recompiled overlay functions at the address where the game loads them. When the game moves them, the port must register them again.
- **Graphics:** ultramodern has a renderer interface. RT64 has no web backend.
  - The plan: an adapter to an HLE renderer that runs on WebGL2.
  - GLideN64 has WebGL2/GLES3 ports in the mupen64plus-next web builds.
  - The survey must confirm this plan.
- **Audio:** the custom n_aspMain audio microcode, through RSPRecomp. The output goes through SDL2/Web Audio.
- **Input:** SDL2 (keyboard, gamepad).

## Phases

0. Toolchain and compile:
   - Install emsdk in the work folder.
   - Generate RecompiledFuncs again from the current matching ELF.
   - Run `emcc -c` on every file.
   - Fix or list the failures. In the first test, 41 of 417 files failed `clang -fsyntax-only`.
1. Surveys (findings only):
   - (a) the overlay loader of the game vs the section loading of librecomp;
   - (b) what ultramodern/librecomp need for a port under Emscripten, and the renderer interface; the feasibility of GLideN64 on the web.
2. Link a headless build (Node.js, renderer stubbed).
   - Boot until the game submits its first display list and the first frames run.
   - Count the display lists.
3. Renderer adapter on WebGL2. A page with a ROM file picker. The first frame in the owner's browser.
4. Audio, input, saves. The game is playable.

## Path to C and multiplayer (the owner, 2026-12-04)

The owner wants B with a path to C. C is a port built from our decompiled C. With it, we can add multiplayer, the same as for Banjo-Kazooie.

- The B pipeline takes an ELF.
  - Step 1 recompiles the original (matching) ELF.
  - Step 2 recompiles the NONMATCHING ELF, which IDO builds from our C. Then the port comes from our C.
  - The runtime supplies the N64 shims (libultra, graphics, audio, input).
  - Step 2 needs a correct NONMATCHING ROM (boot hang, accuracy check).
- Multiplayer:
  - We write the game-side code as C in the decomp tree. IDO compiles it into that ELF. Then N64Recomp recompiles the ELF.
  - Networking (WebSocket/WebRTC in the browser) is a native runtime function. The game code calls it through a recomp import.
  - The game data stays big-endian in emulated RDRAM. Thus no asset byte-swapping is necessary.
- A full native port stays possible later. It compiles our C directly with emcc, with no recompilation.
  - Its main cost: the port must byte-swap all big-endian asset data.
  - Also, the 19 hand-written asm functions need C or host replacements.
  - wasm32 has 4-byte pointers, so the struct layouts survive.

## Decision (2026-12-04)

The owner was away and said: "get what you can done without asking me questions".

- Route 1 now: our C -> IDO NONMATCHING ELF -> N64Recomp -> wasm with N64ModernRuntime shims.
- Until the NONMATCHING ROM boots, we build the pipeline with the original ELF as a stand-in. Then we switch the pipeline.
- Later: a native emcc port of the C.
- Multiplayer: we did not find the Banjo-Kazooie reference locally. `C:\Users\wardy\source\BanjoRecomp` is upstream, with no multiplayer. Design multiplayer independently, and ask the owner later.

## Runtime survey result (DeepSeek, 2026-12-04; full report in CustomCode session f4cda614)

- **Threads:**
  - ultramodern runs each N64 OSThread as a real std::thread with semaphore hand-off.
  - Emscripten pthreads (SharedArrayBuffer, COOP/COEP) are mandatory.
  - No Asyncify. No fibers/ucontext.
- **Runtime fixes for Emscripten:**
  - a no-op branch for the thread name/priority (threads.cpp:101-151);
  - a quick_exit branch (error_handling.cpp:22-26);
  - RDRAM: remove the 4 GB reserve, and allocate 512 MB (recomp.cpp:934-1008);
  - the main loop through -sPROXY_TO_PTHREAD (recomp.cpp:970-997);
  - compile out the mods/live recompiler (recomp.cpp:92-98, mods.cpp);
  - MEMFS for the ROM, IDBFS for saves;
  - a web WindowHandle + a GraphicsApi value.
- **Renderer:**
  - GLideN64 from the mupen64plus-libretro-nx fork, GLES3 build (-DEGL -DGLES3 -DHAVE_OPENGLES -DHAVE_OPENGLES3).
  - WebGL2 on the gfx thread through an OffscreenCanvas.
  - Adapter `RendererContext` -> InitiateGFX/RomOpen.
  - send_dl fills the DMEM task words (0xFC0..0xFF4), then ProcessDList.
  - update_screen -> UpdateScreen.
  - Likely fix: the GL_MAJOR_VERSION query under WebGL2 (opengl_GLInfo.cpp:36-37).
- **Audio:**
  - AI buffers through audio_callbacks_t.
  - RSPRecomp must recompile the audio microcode of Banjo-Tooie. The port must register it (get_rsp_microcode).
  - Output through SDL2 (Emscripten) or an AudioWorklet, started on a user gesture.
- **Licence:**
  - N64ModernRuntime is GPL-3. GLideN64 is GPL-2-only. Nobody can combine them and DISTRIBUTE the result.
  - This is fine for the owner's private use. We must solve it before any release.
- **Flags** (starting point):

  ```
  -pthread -sSHARED_MEMORY=1 -sPTHREAD_POOL_SIZE=32 -sPROXY_TO_PTHREAD -sINITIAL_MEMORY=600MB -sALLOW_MEMORY_GROWTH=1 -sMAXIMUM_MEMORY=4096MB -sSTACK_SIZE=2MB -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFULL_ES3=1 -sGL_ENABLE_GET_PROC_ADDRESS=1 -sOFFSCREENCANVAS_SUPPORT=1 -sUSE_SDL=2 -sDISABLE_EXCEPTION_CATCHING=0 -O3
  ```
- **Clones:** `/home/ward/source/bt-bench/wasm/survey/{GLideN64,mupen64plus-libretro-nx}`.

## Phase 0 result (DeepSeek, 2026-12-04, session b94cb52d)

- emsdk 7.0.3 is at `/home/ward/source/bt-bench/wasm/emsdk` (`source .../emsdk_env.sh`).
- N64Recomp on the gate (matching) ELF:
  - `/home/ward/source/bt-bench/wasm/bt.us.toml` -> `RecompiledFuncs/`.
  - 417 files, 20,843 function bodies, `recomp_overlays.inl` with 854 section tables.
  - Time: 1.3 s.
- `emcc -c -O1 -fno-strict-aliasing`:
  - 417/417 compile with `-Wno-implicit-function-declaration` (the same as the Zelda build).
  - 27 s at -P4. 14 MiB of objects.
- Clean variant: `wasm/toml-fix/bt.us.toml`.
  - It moves the 11 ignored boot/0x80013xxx functions to `stubs`, and adds `wasm_recomp_protos.h`.
  - 418/418 compile with no suppression flag. Use this variant for linking.
- Link gaps:
  - `recomp_syscall_handler`: the host must supply it (the syscall stubs of the game).
  - `__osSiGetAccess`/`__osSiRawStartDma`/`__osSiRelAccess`/`osPfsInit`/`osViGetCurrentLine`: these need `_recomp` stubs.
  - `lrintf`/`lroundf`/`__assert_fail`: from libc.

## Runtime port result (DeepSeek, 2026-12-04, session 701c3012)

- Local clone `/home/ward/source/bt-bench/wasm/runtime`, branch `wasm`.
  - Commits ea0fde0, 00d25d6.
  - The nested N64Recomp has the branch `wasm`, with commits 464c28f and 7389b94.
- Build: `emcmake cmake -S .../wasm/runtime -B .../wasm/runtime-build -DCMAKE_BUILD_TYPE=Release && emmake make -j4`.
- librecomp + ultramodern build for wasm32 with pthreads.
  - The build compiles out the mods/live recompiler.
  - RDRAM is a 512 MB aligned allocation.
- Node test (`.../wasm/runtime-test-build/runtime-test.js`): RDRAM + recomp heap + 8 threads, EXIT=0. The lead ran it again.

## Overlay design (DeepSeek survey, 2026-12-04, session 29040ada; full report there)

### The game

- The stub table is `overlay_syscalls` 0x80082540..0x8008A988. It has 8-byte entries: `syscall <slot>` + `addi t0,entry*4`.
- The chain:
  - `syscall_handler` (0x80081E74, hand-written)
  - -> `ovl_load` (heap block, decompress, XOR)
  - -> `func_80082088` (entrypoints + the 16-bit relocs of the game)
  - -> `func_80081F64` patches the stubs to `j hook`.
- On defrag moves, `ovl_shift` patches the stubs and the hook again, and relocates again.
- `ovl_unload` restores the `syscall` words.

### The recompiled code

- The stubs are real functions in core2. Their body calls `recomp_syscall_handler(rdram, ctx, vram)`.
- No code supplies `recomp_syscall_handler` yet. The port supplies it.
- The overlay sections link at 0x80800000. The current base is in `section_addresses[]`.
- RELOC_HI16/LO16 use the current base. Thus the data relocations that the game does stay valid.

### The hooks

| Hook | What it does |
|---|---|
| H1 | `recomp_syscall_handler`: stub index -> (overlay slot, entry offset) -> `overlay_sections_by_index` -> load if needed -> `get_func_by_section_index_function_offset` -> call. |
| H2 | After `ovl_load`: `load_overlay_by_id(slot, TEXT address = block + header/entrypoints/name/relocs, aligned 16)`. |
| H3 | `ovl_shift`: `load_overlay_by_id(slot, delta)`. |
| H4 | `ovl_unload`, before `heap_free`: `unload_overlay_by_id(slot)`. |
| H7 (precondition) | `overlays.us.txt` has 851 names and no `*` lines, but `overlays.us.toml` has 884 slots (33 empty). Generate it again with `*` for the empty slots, so that `overlay_sections_by_index` matches the ROM slots. |
| H8 | A `get_function` fallback with a diagnostic, in place of a bare abort. |

Keep the stub patching and the relocators of the game running. The game logic reads those words.

## Audio microcode result (DeepSeek, 2026-12-04, session 35e72323)

- n_aspMain:
  - text: ROM 0x1E4F3B0, live size 0xF80. rspboot DMAs 0xF80 to IMEM 0x1080.
  - data: ROM 0x1E59B40, 0x740 -> DMEM 0.
- Config: `/home/ward/source/bt-bench/wasm/rsp/n_aspMain.bt.toml` (16 extra indirect targets from the command table).
- The output `n_aspMain.cpp` compiles with em++ (-I runtime librecomp + ultramodern + N64Recomp include).
- RSPRecomp needs an absolute config path.
- Open: the trailing 0x850 bytes of the splat n_aspMain segment have no explanation (probably dead).
- Task types: only M_AUDTASK (n_aspMain) and M_GFXTASK (gspF3DEX2.NoN.fifo, gspL3DEX2.fifo).
  - GLideN64 HLE handles M_GFXTASK. We do not recompile it.
  - Connect get_rsp_microcode(M_AUDTASK) -> n_aspMain.

## Graphics result (DeepSeek, 2026-12-05, sessions 2a6fd8b1 + fb2d5fb8)

- `/home/ward/source/bt-bench/wasm/gfx/build/libgliden64.a` (6.6 MB, libretro GLideN64, GLES3/WebGL2, no threaded renderer).
- Adapter `gfx/src/gliden64_context.{hpp,cpp}`: `GLideN64Context : RendererContext`.
  - A WebGL2 context on the canvas selector (default "#canvas").
  - `initGLFunctions()`.
  - GFX_INFO with a fake "BANJO TOOIE" header.
  - The VI regs, copied from `get_vi_regs()`.
  - send_dl writes the DMEM task words (native u32, no byte swap: assumption), then `gln64ProcessDList`.
  - `set_renderer_callbacks()`.
- The link test `gfx/build/gliden64_test.{js,wasm}` links with no unresolved symbols.
  - It needs `-std=gnu++20`.
  - Shims: the Config global, retro_thread/co_switch, a siprintf declaration.
  - Not run: it needs a browser.

## Status

- **2026-12-04:** plan written. Phase 0 and phase 1 started on DeepSeek CustomCode workers.
- **2026-12-05:**
  - The game boots under Node. Overlays load, relocate and dispatch (27 calls). The audio task runs. 0 display lists.
  - The next blocker is in `notes/wasm-handover-5.md` (addendum: functions that return through jr $a1).
  - The graphics adapter builds and links.
  - HTTP 402 credit errors paused all DeepSeek work. We wait for the owner: credits, or permission to use Claude agents past the 50% weekly rule.

## Status 2026-12-05 (Claude Opus run, handover 6)

- Node: display lists flow. run46: 1449 DLs in 150 s, 8940 VI frames, audio, 452 overlay loads.
- Fixes:
  - N64Recomp 4c8d09a: jr through a copy of $ra = return (5 functions).
  - runtime faffc11: thread queue removal, osStopThread, RDP freeze/DP-done.
  - harness: the CIC 6105 answer.
  - overlay list cap 64->352.
- The browser build exists: bt_web (GLideN64 WebGL2, GL proxied to the main thread) + `web/index.html` + `web/serve.py` (127.0.0.1, COOP/COEP). It is untested in a browser.
- Open: browser render check (the owner), speed, audio out, input, ovl_shift.
- See `notes/wasm-handover-6.md`.

## Status 2026-12-05 (Claude Opus run, handover 7)

- Release build (no instrumentation, game code -O2):
  - Node runs at full speed: 20.00 display lists/s (was 10.8).
  - The first DL comes at 1.7 s (was 19.3 s).
  - The audio runs in real time.
- Browser build:
  - GLideN64 is now on the main thread of the browser. The build proxies each renderer call. `?render=proxy` keeps the old path, with a proxy for each GL call.
  - Fixed: OFFSCREENCANVAS_SUPPORT took #canvas away from it.
  - Web Audio through an AudioWorklet ring buffer.
  - Keyboard + Gamepad input.
  - Status grid, error panel, `?log=1`, Copy diagnostics.
  - Untested in a browser.
- See `notes/wasm-handover-7.md`.

## Status 2026-12-05 (Claude Opus run, handover 8)

- Step 2 of "path to C" works under Node.
  - The NONMATCHING ELF (decomp HEAD 62ec9f5d, every .c from its C) recompiles and runs.
  - Result: 20.00 DL/s, 60 VI/s, audio in real time, no errors (90 s).
- `wasm/tools/gen_bt_config.py` / `gen_variant.sh` generate the address-dependent config from any ELF (N64Recomp toml, overlay list, harness `bt_config.h`).
- The builds select the config with `-DBT_VARIANT=matching|nm` (game-build, game-build-nm).
- Matching still runs at 20 DL/s.
- See `notes/wasm-handover-8.md`.

## Decision 2026-12-05 (the owner): renderer direction

- **Now:** fix the browser port on GLideN64. It shows a stuck fixed scene. The matching build also shows it, so it is a port bug.
- **Long-term target:** option 4, a native renderer.
  - The game code of the decomp calls a modern renderer directly. There are no N64 display lists at run time.
  - It has one backend path for native (OpenGL/Vulkan) and web (WebGL2, later WebGPU).
- **Rejected as the end state:** GLideN64 HLE, a Fast3D-style DL interpreter, RT64 (no web backend).
- **First step:** an investigation (call-site survey, asset display lists, framebuffer effects, microcode use). Then a phased plan.
