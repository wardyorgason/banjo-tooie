# Banjo-Tooie in WebAssembly (static recompilation)

Ward chose option B on 2026-12-04: N64Recomp output compiled to WebAssembly with a browser runtime.

## Constraints
- The ROM stays on Ward's machine. The browser page loads it from a file picker into memory. Never bundle, upload or copy it.
- Recompiled C and every build output (.o, .wasm, .js) contain game code: keep them under /home/ward/source/ only. Never commit them.
- No headless Chromium for tests (each launch can cost a failed Windows logon). Headless tests run the wasm in Node.js. Ward looks at the page in his own browser.
- Work dir: /home/ward/source/bt-bench/wasm/ (WSL). Existing recomp test: /home/ward/source/bt-bench/recomp/ (N64Recomp, N64ModernRuntime, bt/bt.us.toml, bt/RecompiledFuncs).
- Option B uses the MATCHING ELF (original code), so it does not wait for the NONMATCHING boot fix or the accuracy check.

## Architecture
- Game code: N64Recomp output (45,587 functions; core1/core2/boot + 851 overlays as relocatable sections), compiled with emcc.
- Runtime: N64ModernRuntime (librecomp + ultramodern) built with Emscripten (pthreads need COOP/COEP headers; serve locally).
- Overlays: Banjo-Tooie loads overlays itself: reads from ROM, decompresses, relocates to a heap address (ovl_load), and later moves them (defragment_overlays / ovl_shift) and unloads them. Recompiled overlay functions must be registered at the address the game loads them to, and re-registered when moved.
- Graphics: ultramodern has a renderer interface (RT64 has no web backend). Plan: an adapter to an HLE renderer that runs on WebGL2 (GLideN64 has WebGL2/GLES3 ports in mupen64plus-next web builds). To be confirmed by the survey.
- Audio: custom n_aspMain audio microcode through RSPRecomp, output through SDL2/Web Audio.
- Input: SDL2 (keyboard, gamepad).

## Phases
0. Toolchain and compile: emsdk in the work dir; regenerate RecompiledFuncs from the current matching ELF; emcc -c every file; fix or list failures (41 of 417 failed clang -fsyntax-only in the first test).
1. Surveys (findings only): (a) the game's overlay loader vs librecomp section loading; (b) ultramodern/librecomp porting needs under Emscripten and the renderer interface; GLideN64 web feasibility.
2. Link a headless build (Node.js, renderer stubbed): boot until the game submits its first display list and the first frames run. Count display lists.
3. Renderer adapter on WebGL2; page with ROM file picker; first frame in Ward's browser.
4. Audio, input, saves; playable.

## Path to C and multiplayer (Ward, 2026-12-04)
Ward wants B with a path to C (a port built from our decompiled C), to add multiplayer as was done for Banjo-Kazooie.
- The B pipeline takes an ELF. Step 1 recompiles the original (matching) ELF. Step 2 recompiles the NONMATCHING ELF, which IDO builds from our C: the port is then built from our C, and the runtime supplies the N64 shims (libultra, graphics, audio, input). Step 2 needs the NONMATCHING ROM to be correct (boot hang, accuracy check).
- Multiplayer: game-side code is written as C in the decomp tree, compiled by IDO into that ELF, and recompiled. Networking (WebSocket/WebRTC in the browser) is a native runtime function the game code calls through a recomp import. Game data stays big-endian in emulated RDRAM, so no asset byte-swapping is needed.
- A full native port (our C compiled directly with emcc, no recompilation) stays possible later. Its main cost: all big-endian asset data must be byte-swapped, and the 19 hand-written asm functions need C or host replacements. wasm32 has 4-byte pointers, so struct layouts survive.

## Decision (2026-12-04, Ward away: "get what you can done without asking me questions")
Route 1 now: our C -> IDO NONMATCHING ELF -> N64Recomp -> wasm with N64ModernRuntime shims. The pipeline is built with the original ELF as a stand-in until the NONMATCHING ROM boots, then switched. Native emcc port of the C later.
Multiplayer: the Banjo-Kazooie reference was not found locally (C:\Users\wardy\source\BanjoRecomp is upstream, no multiplayer); design it independently and ask Ward later.

## Runtime survey result (DeepSeek, 2026-12-04; full report in CustomCode session f4cda614)
- Threads: ultramodern runs each N64 OSThread as a real std::thread with semaphore hand-off. Emscripten pthreads (SharedArrayBuffer, COOP/COEP) are mandatory; no Asyncify; no fibers/ucontext.
- Runtime fixes for Emscripten: no-op thread name/priority branch (threads.cpp:101-151); quick_exit branch (error_handling.cpp:22-26); RDRAM: drop the 4 GB reserve, allocate 512 MB (recomp.cpp:934-1008); main loop via -sPROXY_TO_PTHREAD (recomp.cpp:970-997); compile out mods/live recompiler (recomp.cpp:92-98, mods.cpp); MEMFS for ROM, IDBFS for saves; web WindowHandle + GraphicsApi value.
- Renderer: GLideN64 from the mupen64plus-libretro-nx fork, GLES3 build (-DEGL -DGLES3 -DHAVE_OPENGLES -DHAVE_OPENGLES3), WebGL2 on the gfx thread through an OffscreenCanvas. Adapter `RendererContext` -> InitiateGFX/RomOpen, send_dl fills DMEM task words (0xFC0..0xFF4) then ProcessDList, update_screen -> UpdateScreen. Likely fix: GL_MAJOR_VERSION query under WebGL2 (opengl_GLInfo.cpp:36-37).
- Audio: AI buffers via audio_callbacks_t; Banjo-Tooie's audio microcode must be recompiled with RSPRecomp and registered (get_rsp_microcode). Output through SDL2 (Emscripten) or an AudioWorklet, started on a user gesture.
- Licence: N64ModernRuntime is GPL-3, GLideN64 is GPL-2-only: they cannot be combined and DISTRIBUTED. Fine for Ward's private use; must be solved before any release.
- Flags (starting point): -pthread -sSHARED_MEMORY=1 -sPTHREAD_POOL_SIZE=32 -sPROXY_TO_PTHREAD -sINITIAL_MEMORY=600MB -sALLOW_MEMORY_GROWTH=1 -sMAXIMUM_MEMORY=4096MB -sSTACK_SIZE=2MB -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sFULL_ES3=1 -sGL_ENABLE_GET_PROC_ADDRESS=1 -sOFFSCREENCANVAS_SUPPORT=1 -sUSE_SDL=2 -sDISABLE_EXCEPTION_CATCHING=0 -O3.
- Clones: /home/ward/source/bt-bench/wasm/survey/{GLideN64,mupen64plus-libretro-nx}.

## Phase 0 result (DeepSeek, 2026-12-04, session b94cb52d)
- emsdk 7.0.3 at /home/ward/source/bt-bench/wasm/emsdk (`source .../emsdk_env.sh`).
- N64Recomp on the gate (matching) ELF: /home/ward/source/bt-bench/wasm/bt.us.toml -> RecompiledFuncs/ (417 files, 20,843 function bodies, recomp_overlays.inl with 854 section tables), 1.3 s.
- emcc -c -O1 -fno-strict-aliasing: 417/417 with -Wno-implicit-function-declaration (as Zelda's build does); 27 s at -P4; 14 MiB of objects.
- Clean variant: wasm/toml-fix/bt.us.toml moves the 11 ignored boot/0x80013xxx functions to `stubs` and adds wasm_recomp_protos.h; 418/418 compile with no suppression flag. Use this for linking.
- Link gaps: recomp_syscall_handler (host must supply; the game's syscall stubs), __osSiGetAccess/__osSiRawStartDma/__osSiRelAccess/osPfsInit/osViGetCurrentLine (_recomp stubs needed), lrintf/lroundf/__assert_fail from libc.

## Runtime port result (DeepSeek, 2026-12-04, session 701c3012)
- Local clone /home/ward/source/bt-bench/wasm/runtime, branch `wasm` (commits ea0fde0, 00d25d6; nested N64Recomp branch `wasm` 464c28f, 7389b94). Build: `emcmake cmake -S .../wasm/runtime -B .../wasm/runtime-build -DCMAKE_BUILD_TYPE=Release && emmake make -j4`.
- librecomp + ultramodern build for wasm32 with pthreads; mods/live recompiler compiled out; RDRAM 512 MB aligned allocation.
- Node test (.../wasm/runtime-test-build/runtime-test.js): RDRAM + recomp heap + 8 threads, EXIT=0 (re-run by the lead).

## Overlay design (DeepSeek survey, 2026-12-04, session 29040ada; full report there)
- Game: stub table overlay_syscalls 0x80082540..0x8008A988 (8-byte entries: `syscall <slot>` + `addi t0,entry*4`). syscall_handler (0x80081E74, hand-written) -> ovl_load (heap block, decompress, XOR) -> func_80082088 (entrypoints + game's own 16-bit relocs) -> func_80081F64 patches stubs to `j hook`. ovl_shift re-patches stubs, the hook and re-relocates on defrag moves; ovl_unload restores `syscall` words.
- Recompiled code: stubs are real functions in core2 whose body calls `recomp_syscall_handler(rdram, ctx, vram)` (not implemented anywhere: the port supplies it). Overlay sections link at 0x80800000; current base in section_addresses[]; RELOC_HI16/LO16 use it, so data relocations done by the game stay valid.
- Hooks: H1 recomp_syscall_handler: stub index -> (overlay slot, entry offset) -> overlay_sections_by_index -> load if needed -> get_func_by_section_index_function_offset -> call. H2 after ovl_load: load_overlay_by_id(slot, TEXT address = block + header/entrypoints/name/relocs, aligned 16). H3 ovl_shift: load_overlay_by_id(slot, delta). H4 ovl_unload before heap_free: unload_overlay_by_id(slot). Leave the game's stub patching and relocators running (game logic reads those words).
- H7 (precondition): overlays.us.txt has 851 names and no `*` lines, but overlays.us.toml has 884 slots (33 empty): regenerate it with `*` for empty slots so overlay_sections_by_index matches ROM slots.
- H8: get_function fallback with a diagnostic instead of a bare abort.

## Audio microcode result (DeepSeek, 2026-12-04, session 35e72323)
- n_aspMain: text ROM 0x1E4F3B0, live size 0xF80 (rspboot DMAs 0xF80 to IMEM 0x1080), data ROM 0x1E59B40 0x740 -> DMEM 0. Config /home/ward/source/bt-bench/wasm/rsp/n_aspMain.bt.toml (16 extra indirect targets from the command table). Output n_aspMain.cpp compiles with em++ (-I runtime librecomp + ultramodern + N64Recomp include). RSPRecomp needs an absolute config path.
- Open: the trailing 0x850 bytes of the splat n_aspMain segment are unexplained (probably dead).
- Task types: only M_AUDTASK (n_aspMain) and M_GFXTASK (gspF3DEX2.NoN.fifo, gspL3DEX2.fifo; handled by GLideN64 HLE, not recompiled). Wire get_rsp_microcode(M_AUDTASK) -> n_aspMain.

## Graphics result (DeepSeek, 2026-12-05, sessions 2a6fd8b1 + fb2d5fb8)
- /home/ward/source/bt-bench/wasm/gfx/build/libgliden64.a (6.6 MB, libretro GLideN64, GLES3/WebGL2, no threaded renderer).
- Adapter gfx/src/gliden64_context.{hpp,cpp}: GLideN64Context : RendererContext; WebGL2 context on the canvas selector (default "#canvas"), initGLFunctions(), GFX_INFO with fake "BANJO TOOIE" header, VI regs copied from get_vi_regs(); send_dl writes DMEM task words (native u32, no byte swap: assumption) then gln64ProcessDList; set_renderer_callbacks().
- Link test gfx/build/gliden64_test.{js,wasm} links with no unresolved symbols (needs -std=gnu++20; shims: Config global, retro_thread/co_switch, siprintf decl). Not run: needs a browser.

## Status
- 2026-12-04: plan written; phase 0 and phase 1 started on DeepSeek CustomCode workers.
- 2026-12-05: game boots under Node, overlays load/relocate/dispatch (27 calls), audio task runs; 0 display lists. Next blocker in notes/wasm-handover-5.md (addendum: functions returning via jr $a1). Graphics adapter built and links. All DeepSeek work paused by HTTP 402 credit errors; waiting for Ward (credits or permission to use Claude agents past the 50% weekly rule).

## Status 2026-12-05 (Claude Opus run, handover 6)
Node: display lists flow (run46: 1449 DLs in 150 s, 8940 VI frames, audio, 452 overlay loads). Fixes: N64Recomp 4c8d09a (jr through a $ra copy = return; 5 functions), runtime faffc11 (thread queue removal, osStopThread, RDP freeze/DP-done), harness CIC 6105 answer, overlay list cap 64->352. Browser build bt_web (GLideN64 WebGL2, GL proxied to main thread) + web/index.html + web/serve.py (127.0.0.1, COOP/COEP) exist; untested in a browser. Open: browser render check (Ward), speed, audio out, input, ovl_shift. See notes/wasm-handover-6.md.

## Status 2026-12-05 (Claude Opus run, handover 7)
Release build (no instrumentation, game code -O2): Node runs at full speed, 20.00 display lists/s (was 10.8), first DL at 1.7 s (was 19.3 s), audio in real time. Browser build: GLideN64 now on the browser main thread (each renderer call proxied, ?render=proxy keeps the old per-GL-call path); fixed OFFSCREENCANVAS_SUPPORT taking #canvas away from it; Web Audio through an AudioWorklet ring buffer; keyboard + Gamepad input; status grid, error panel, ?log=1, Copy diagnostics. Untested in a browser. See notes/wasm-handover-7.md.

## Status 2026-12-05 (Claude Opus run, handover 8)
Step 2 of "path to C" works under Node: the NONMATCHING ELF (decomp HEAD 62ec9f5d, every .c from its C) recompiles and runs at 20.00 DL/s, 60 VI/s, audio in real time, no errors (90 s). Address-dependent config (N64Recomp toml, overlay list, harness bt_config.h) is generated from any ELF by wasm/tools/gen_bt_config.py / gen_variant.sh; builds pick it with -DBT_VARIANT=matching|nm (game-build, game-build-nm). Matching still runs at 20 DL/s. See notes/wasm-handover-8.md.

## Decision 2026-12-05 (Ward): renderer direction
- Now: fix the browser port on GLideN64 (stuck fixed scene; also seen with the matching build, so it is a port bug).
- Long-term target: option 4, a native renderer. The decomp's game code calls a modern renderer directly (no N64 display lists at run time), with one backend path for native (OpenGL/Vulkan) and web (WebGL2, later WebGPU). Rejected as the end state: GLideN64 HLE, Fast3D-style DL interpreter, RT64 (no web backend).
- First step: an investigation (call-site survey, asset display lists, framebuffer effects, microcode use), then a phased plan.
