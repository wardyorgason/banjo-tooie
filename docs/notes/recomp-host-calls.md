# Recompiled code and host C code: calls, replacements, pointers

- **Project:** renderer, Phase 0, task T4
- **Type:** investigation

## Sources

- The N64Recomp source of the Banjo-Tooie WebAssembly port: `/home/ward/source/bt-bench/wasm/runtime/N64Recomp`.
- Its N64ModernRuntime: `/home/ward/source/bt-bench/wasm/runtime`.
- The port harness: `/home/ward/source/bt-bench/wasm/game`.
- The config that the port uses: `/home/ward/source/bt-bench/wasm/variants/matching/bt.us.toml`.
- The patch tree of the Banjo-Kazooie recomp: `C:\Users\wardy\source\BanjoRecomp`.

The WSL paths in this note are the paths inside WSL. The note marks the Windows paths.

---

## 1. What a recompiled function looks like

For each function that it keeps, N64Recomp emits a C function with a fixed signature:

```c
RECOMP_FUNC void func_8001DE64(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ...
}
```

- Emission: `runtime/N64Recomp/src/cgenerator.cpp:395-403` (`emit_function_start`). The close is at `:405-407`.
- Signature typedef: `runtime/N64Recomp/include/recomp.h:442-446` (`typedef void (recomp_func_t)(uint8_t* rdram, recomp_context* ctx);`). There is also a `recomp_func_ext_t` with a third `uintptr_t arg`, which the generated shims use.
- `RECOMP_FUNC` (`recomp.h:10-36`):
  - MSVC: `__declspec(noinline)` (`:13`).
  - clang: `extern inline __attribute__((weak,noinline))` (`:22`).
  - GCC: `__attribute__((noipa, optimize("rounding-math")))` (`:30`). This is **not weak**.

The port builds the game C with Emscripten (clang). Thus, in this port, each generated definition is a **weak symbol**. This fact makes the harness overrides possible (section 2).

These are the calls that the recompiled code makes:

| kind | generated C | source |
|---|---|---|
| direct call to a known function | `func_XXXXXXXX(rdram, ctx);` | `cgenerator.cpp:423-424` |
| direct call through a reference symbol (patch builds) | `Name(rdram, ctx);` | `cgenerator.cpp:417-421` |
| indirect call / ambiguous jal | `LOOKUP_FUNC(0xXXXXXXXX)(rdram, ctx);` | `cgenerator.cpp:409-415`, macro `recomp.h:450-451` |
| event symbol | `recomp_trigger_event(rdram, ctx, base_event_index + N);` | `cgenerator.cpp:556-558`, chosen in `recompilation.cpp:306-320` |

`LOOKUP_FUNC(addr)` is `get_function((int32_t)addr)` (`runtime/librecomp/src/overlays.cpp:389-401`). If the address is not in the function map, it fails hard (assert + exit). The harness can log this failure through a weak hook, `recomp_func_lookup_failed` (`overlays.cpp:385-396`). The port defines this hook at `game/stubs.cpp:348`.

The registers are in the context struct, not in host registers:

```c
typedef struct {
    gpr r0 ... r31;        /* r4-r7 = a0-a3, r2 = v0 (return), r29 = sp, r31 = ra */
    fpr f0 ... f31;        /* f0/f1 = fp return, f12/f14 = fp args */
    uint64_t hi, lo;
    uint32_t* f_odd;
    uint32_t status_reg;
    uint8_t mips3_float_mode;
} recomp_context;          /* recomp.h:414-427 */
```

The runtime has helpers for host C++ (not C) in `runtime/librecomp/include/librecomp/helpers.hpp`:

- `_arg<0..3, T>(rdram, ctx)` reads `ctx->r4..r7`. It converts pointers with `TO_PTR` (`:9-38`). Arg 1 as a `float` comes from `ctx->f12.fl`, not from r5 (`:12-16`).
- `_arg<4+, T>` reads the stack at `MEM_W(index*4, ctx->r29)` (`:40-57`).
- `_return(ctx, v)` writes `ctx->r2` or `ctx->f0.fl` (`:94-109`).
- `_arg_string` reads a game string with `MEM_B` (`:74-92`).

These helpers are C++ templates. Thus you can use them only in the C++ harness. A C host function must do the same work by hand (section 6).

---

## 2. Replace a game function with a host function (harness name override)

**Answer: yes. In this port, this is possible without a change to the N64Recomp output.**

How it operates:

- N64Recomp emits a recompiled function under the name of the ELF symbol.
- With clang/emcc, that definition is weak (`recomp.h:22`).
- The harness defines a function with the *same C name* as a strong symbol.
- The linker selects the strong definition.
- Each reference to the name then binds to the harness function. This includes the direct `Name(rdram, ctx)` calls and the `{ .func = Name, ... }` entry in the generated section table.

Evidence in the harness of the port (`/home/ward/source/bt-bench/wasm/game/stubs.cpp`):

- `func_8001DE64`: replaces the copy-protection thread, `:949-968`.
- `func_80000450`: replaces the boot and the decompression, `:376-409`.
- `func_800815CC`: replaces the setup of the overlay table, `:871-878`.
- `func_80019EC0`: replaces the core2 loader, `:892-928`.
- `os-ready` libultra shims: `__osSiGetAccess_recomp` `:977`, `__osSiRawStartDma_recomp` `:1031`, `osPfsInit_recomp` `:1067`, `osViGetCurrentLine_recomp` `:1071`.

The link layout that makes this possible:

- The build compiles the game objects as an OBJECT library (`game/CMakeLists.txt:25-27`).
- The build links them directly into the executable (`game/CMakeLists.txt:87-98`).
- The build uses `-Wno-implicit-function-declaration` (`:54`), because the harness does not include the generated `funcs.h`.

Minimal example. It is C++ or C, and the build compiles it into the harness, not into the game output:

```c
/* stubs.cpp */
#include "recomp.h"

extern "C" void func_80012345(uint8_t* rdram, recomp_context* ctx) {
    uint32_t a0 = (uint32_t)ctx->r4;            /* argument 0 */
    /* ... host work ... */
    ctx->r2 = 0;                                 /* return value in v0 */
    /* return normally: the generated caller carries on */
}
```

Limits and risks:

- The signature must be exactly `void (uint8_t*, recomp_context*)`. The generated caller has no prototype for it (`-Wno-implicit-function-declaration`). Thus an incorrect signature gives a silent break of the calling convention, not a compile error.
- With a **GCC** or **MSVC** host build, the generated definition is strong (`recomp.h:13`, `:30`). There, the same method gives a duplicate-symbol link error. This port is Emscripten/clang, so this is not a problem. *(A native GCC port needs `stubs`/`ignored` in the toml in its place. See section 3.)*
- The replacement does not change RDRAM. The original code image is still loaded: `runtime/librecomp/src/recomp.cpp:536-553` loops over the base sections and does `recomp::do_rom_read` on each one. Anything that *reads* game code bytes still sees the original instructions. An example is the decoder of the overlay syscall stubs (`stubs.cpp:4-9`).
- The section table fills the function map, and the table names the symbol. `N64Recomp/src/main.cpp:963-966` emits `{ .func = func_name, .offset = ..., .rom_size = ... }`. Thus an indirect `LOOKUP_FUNC` dispatch also gets to the host replacement.
- The harness registers the overlays at startup: `game/register_overlays.cpp:14-26` (`recomp::overlays::register_overlays`). `init_overlays` builds the map (`overlays.cpp:278-300`, `load_overlay` at `:155-...`).

---

## 3. Mechanisms in the config (N64Recomp toml)

`N64Recomp/src/config.cpp` parses the config options into `N64Recomp::Config` (`config.h:38-77`). These vector fields are important here: `stubbed_funcs`, `ignored_funcs`, `renamed_funcs`, `instruction_patches`, `function_hooks`, `manual_functions` (`config.h:58-64`).

### 3.1 `[patches] stubs = [...]`

N64Recomp *still emits* the function, but with an empty body:

1. The recompiler writes the function header (`recompilation.cpp:814`).
2. It skips the analysis and the code generation (`recompilation.cpp:822-823`).
3. It closes the function.

Under clang, the result is a **weak empty function**. Thus the harness can override it. If nothing overrides it, calls return immediately with the value that is in `r2`.

The port uses this for boot libultra and for the syscall stubs: `variants/matching/bt.us.toml:9` (`func_800136D0`, `func_800138BC`, ..., `boot_osWritebackDCache`).

### 3.2 `[patches] ignored = [...]`

- N64Recomp does not emit the function (`main.cpp:526-535`).
- The function gets no prototype in the generated `funcs.h`. `main.cpp:740` declares only `!ignored && words.size() != 0`.
- Callers still emit a call by name. This compiles as an implicit declaration and links against a host definition.
- The port uses this to get to host code for functions that it does not recompile. `bt.us.toml:11` ignores `boot___osException`, `boot_handle_CpU`, `func_8001DDC0`, `ovl_entrypoint_alternate`.

Limit: an ignored function has **no entry in the section table**. Thus an indirect call to its address fails in `get_function` (`overlays.cpp:389-401`).

### 3.3 `[patches] renamed = [...]`

This option renames a function (`main.cpp:538+`; `elf.cpp:59-61` for the path of the `_recomp` suffix). N64Recomp itself uses it for built-in reimplementations (see 3.5).

### 3.4 `[[patches.instruction]]`: a patch of one instruction

```toml
[[patches.instruction]]
func = "viewport_setRenderPerspectiveMatrix"
vram = 0x8024C9A8
value = 0x3C0E8000       # lui $t6, 0xA000 -> 0x8000
```

- `config.cpp:160-200` parses it.
- `main.cpp:556-576` applies it. It replaces one word in the `words` of the function before the recompilation.
- BanjoRecomp uses it a lot (`C:\Users\wardy\source\BanjoRecomp\patches.toml:112-142`).
- Limit: one aligned instruction. It cannot insert instructions.

### 3.5 Built-in reimplementation lists (`ignored_funcs` / `reimplemented_funcs`)

`N64Recomp/src/symbol_lists.cpp` holds two hard-coded name sets:

- `reimplemented_funcs` (`:3-30`: `osInitialize`, `osVi*`, `osAi*`, `osDp*`, `osSpTask*`, ...);
- `ignored_funcs` (`:143+`).

During the ELF load, N64Recomp does these actions on a matching symbol (`elf.cpp:85-90`; also `main.cpp:455-464`):

- It renames the symbol to `Name_recomp`.
- It marks the symbol as ignored.
- For `reimplemented_funcs`, it sets `reimplemented = true`.

`main.cpp:788-790` still emits a prototype for reimplemented functions. `main.cpp:961-966` keeps them in the section table with size 0, so their addresses exist.

This is the usual path in the port for a call from recompiled code to a host C function. The game calls `osDpGetStatus_recomp` and other functions, and librecomp or the harness supplies them. The port lists the extra functions that the game needs in `wasm/wasm_recomp_protos.h:9-13`. The harness defines the missing functions in `stubs.cpp:977-1079`.

To use this for a *game* function in place of a libultra function, put the function in `ignored` (3.2) or `stubs` (3.1) in the toml. This needs a new generation of the N64Recomp output. But it is a config change, not an edit of generated C.

### 3.6 `[[patches.hook]]`: injected C text

```toml
[[patches.hook]]
func = "func_80012345"
before_vram = 0x80012345          # optional; omit for "before the whole function"
text = "bt_on_func_entry(rdram, ctx);"
```

- `config.cpp:204-242` parses it (`func`, `before_vram`, `text`). `before_vram` must be word-aligned.
- `main.cpp:579-612` attaches it.
- N64Recomp emits it as raw text into the function. When `before_vram == -1`, the text is at the top (`recompilation.cpp:828-831`). If not, the text is before the instruction with that vram (`recompilation.cpp:163-166`).
- **Note:** the upstream README still says that this is "currently unimplemented" (`N64Recomp/README.md:32`). But the source above does implement the text injection.

Limits:

- The build compiles the text inside the generated .c file. Thus the text can see only what that file sees: `rdram`, `ctx`, `hi`/`lo`/`result`, and what `recomp_include` adds. `bt.us.toml:2` includes `recomp.h` and `wasm_recomp_protos.h`.
- The text must be a statement (or a block) with no brace problems. It cannot declare new file-scope functions.

It is a good method to call a host function from a selected game function without a replacement of the full function.

### 3.7 `manual_funcs`

- Location: `N64Recomp/src/main.cpp:17-60`. `config.cpp:15-54` parses it.
- It declares a function that the ELF symbols do not describe (name, section, vram, size). It reads the words of that function from the ELF.
- BanjoRecomp uses it for two boot functions (`banjo.us.rev0.toml:14-17`).
- It only adds a function to the recompilation. It is not a mechanism for host calls.

### 3.8 `allow_exports`, `single_file_output`, `strict_patch_mode`

- `allow_exports` (`config.cpp:502-507`): the functions in a `.recomp_export` section (`context.h:83-86`) go into a generated export table (`main.cpp:1030-1045`). `recomp::overlays::register_base_exports` registers them (`overlays.cpp:75-98`). Mods find exports by name.
- `single_file_output` (`config.cpp:363-368`): N64Recomp emits all functions into one file, for patch builds. `README.md:36-41` explains the link-order method: the patched functions come first, and the linker keeps them, not the originals.
- `strict_patch_mode` (`config.cpp:511-517`, `main.cpp:746-762`): checks that each `.recomp_patch` function is in the reference symbol list. It also checks that no non-patch function shadows a reference symbol.

---

## 4. Recompiled patch code (the BanjoRecomp model)

This is a second, independent method to replace game functions and to call host code. You write the replacement as *N64 C*, compile it to MIPS, and recompile that binary.

1. Clang compiles the patch C for mips2. The build links it against a symbol file with dummy addresses: `C:\Users\wardy\source\BanjoRecomp\patches\Makefile:7-11` (`-target mips -mips2 -mabi=32`, `-nostdlib -T patches.ld -T syms.ld`).
2. `syms.ld` gives dummy addresses in 0x8F000000..0x8FFFFFFF to host functions (`patches\syms.ld:1-40`, for example `recomp_puts = 0x8F000000;`). N64Recomp changes a call to that address into a call to the host symbol.
3. `RECOMP_PATCH` marks the replacement functions. It is only `__attribute__((section(".recomp_patch")))` (`patches\patches.h:4-6`; also `RECOMP_EXPORT`, `RECOMP_FORCE_PATCH`). Example: `patches\graphics_patches.c:78` (`RECOMP_PATCH void game_draw(s32 arg0)`).
4. N64Recomp recompiles `patches.elf` with `single_file_output = true`, `strict_patch_mode = true` and reference symbol files (`C:\Users\wardy\source\BanjoRecomp\patches.toml:3-20`). It knows the section names `.recomp_patch` / `.recomp_force_patch` / `.recomp_export` / `.recomp_event` (`N64Recomp/include/recompiler/context.h:83-86`).
5. At startup, the program registers the patch binary and its section table with librecomp (`C:\Users\wardy\source\BanjoRecomp\src\main\register_patches.cpp:12-17`; `recomp::overlays::register_patches`, `runtime/librecomp/src/overlays.cpp:54-70`). `init_overlays` loads them into the function map (`overlays.cpp:278-300`, through `load_patch_functions`).
6. Direct calls continue to operate, because the patched function has the same name, and both outputs are weak under clang. The build links the patch library before the game library (`C:\Users\wardy\source\BanjoRecomp\CMakeLists.txt:334-342`, `PatchesLib` before `RecompiledFuncs`).

How recompiled patch code gets to a host function:

1. The patch C calls `recomp_puts(...)` at 0x8F000000.
2. The recompiled patch function calls `recomp_puts(rdram, ctx)`.
3. `C:\Users\wardy\source\BanjoRecomp\src\game\recomp_api.cpp:23` defines it:

```c
extern "C" void recomp_puts(uint8_t* rdram, recomp_context* ctx) {
    PTR(char) cur_str = _arg<0, PTR(char)>(rdram, ctx);
    u32 length = _arg<1, u32>(rdram, ctx);
    for (u32 i = 0; i < length; i++) fprintf(stdout, "%c", MEM_B(i, (gpr)cur_str));
}
```

Limits:

- This needs a build of a patch ELF and a second N64Recomp pass.
- The patch C must be valid N64 C with N64 headers.
- Each host function that it calls must be in `syms.ld` with a unique 0x8F0000xx address.

It is the cleanest method for *game* code to call a host API. But it is much heavier than the harness override.

---

## 5. Runtime exports, events, hooks and mods

These mechanisms are fully in N64ModernRuntime and need no change to the game code. But they are a mod system, not a direct connection.

- **Exports**: `recomp::overlays::register_base_export(name, func)` / `get_base_export(name)` (`overlays.hpp:27-29, 49`; `overlays.cpp:65-...`). The generated export table (section 3.8) or the integator fills them. A mod or host code can find a game function by name.
- **Events**: `recomp_trigger_event(rdram, ctx, index)` (`mods.hpp:672`). Code registers the callbacks through `register_event_callback` (`mods.hpp:615`). In N64Recomp, event *symbols* are relocations to the `.recomp_event` section (`context.h:80, 83-86`; `recompilation.cpp:306-320`).
- **Hooks**: `register_hook` / `run_hook` / `set_hook_type` (`mods.hpp:618-625`); `HookDefinition` at `mods.hpp:40`. Hooks are entry and return slots for each function. The runtime installs them with a patch of the function at run time.
- **Function replacement**: `patch_func(target, replacement)` (`mods.cpp:614`) writes the prologue of the target again in executable memory. Mod replacements use it at `mods.cpp:2704-2721`. The runtime saves the original bytes for unload (`PatchData`, `mods.hpp:278-283`).
  - Evidence of the intent: BanjoRecomp disables identical-code-folding on MSVC, so that the functions can get patches (`CMakeLists.txt:205`).

For the renderer phase, these mechanisms are more than necessary. Section 2 or 3.6 is sufficient.

---

## 6. Pass game pointers to a host function, and byte order

### 6.1 The address space

- `rdram` is a host buffer. Its byte 0 is N64 address 0x80000000 (KSEG0).
- `recomp::mem_size` is 512 MB. Under Emscripten, the runtime allocates 1024 MB flat, so KSEG1 (0xA0000000..) is also inside it (`runtime/librecomp/include/librecomp/addresses.hpp:9-17`; the allocation is at `runtime/librecomp/src/recomp.cpp:1004-1035`).
- Native builds commit only the first 512 MB. They leave 0xA0000000+ inaccessible (`addresses.hpp:11-14`).

There are two equivalent translations:

```c
/* what the recompiler/runtime uses */
#define TO_PTR(type, var) ((type*)(&rdram[(uint64_t)var - 0xFFFFFFFF80000000]))
/* runtime/ultramodern/include/ultramodern/ultra64.h:42 */

static inline uint8_t* host_ptr(uint8_t* rdram, uint32_t addr) {
    return rdram + (uint32_t)(addr - 0x80000000u);   /* same thing, KSEG0 only */
}
```

The `- 0xFFFFFFFF80000000` is a 64-bit subtraction. 0x80000000 goes to index 0, and 0x80800000 goes to index 0x800000.

### 6.2 Read the arguments and convert a pointer

```c
/* Host replacement of a game function taking (s32 arg0, void* arg1, Mtx* arg2, Gfx** arg3) */
extern "C" void func_800ABCD0(uint8_t* rdram, recomp_context* ctx) {
    int32_t      arg0 = (int32_t)ctx->r4;
    uint32_t     arg1 = (uint32_t)ctx->r5;          /* game address, keep as 32-bit */
    uint32_t     arg2 = (uint32_t)ctx->r6;
    uint32_t     arg3 = (uint32_t)ctx->r7;
    /* a 5th argument would be MEM_W(0x10, ctx->r29) (helpers.hpp:40-57) */

    uint8_t* p1 = host_ptr(rdram, arg1);
    (void)p1; (void)arg2; (void)arg3; (void)arg0;
    ctx->r2 = 0;                                     /* return value in v0 */
}
```

- Floating-point arguments are in `ctx->f12`/`ctx->f14` (`f12.fl`, `f14.fl`).
- The *integer* view of `f12` is `ctx->f12.u32l` (`recomp.h:401-412`; `helpers.hpp:59-72`).
- A `float` first argument is in `ctx->f12.fl`, not in `ctx->r4`.

### 6.3 Byte order

RDRAM stores the words **native little-endian**. That is, each N64 big-endian word is byte-reversed in place. The access macros hide this (`recomp.h:95-108`):

```c
#define MEM_W(offset, reg)  (*(int32_t*)(rdram + ((((reg) + (offset)))   - 0xFFFFFFFF80000000)))
#define MEM_H(offset, reg)  (*(int16_t*)(rdram + ((((reg) + (offset)) ^ 2) - 0xFFFFFFFF80000000)))
#define MEM_B(offset, reg)  (*(int8_t* )(rdram + ((((reg) + (offset)) ^ 3) - 0xFFFFFFFF80000000)))
/* and the unsigned HU/BU variants, recomp.h:104-108 */
```

- `MEM_W(0, addr)` is the big-endian word value at game address `addr`. (`MEM_W(0, 0x80000000) == rdram[0..3]`, read as little-endian.)
- `MEM_B(i, addr)` is the *i*-th byte of the big-endian stream. The XOR 3 flips the index.

Example: read the F3DEX2 opcode word of a display list:

```c
uint32_t w0 = (uint32_t)MEM_W(0, dlAddr);          /* correct N64 word value */
uint32_t op = w0 >> 24;                            /* e.g. 0x06 = G_DL */
uint32_t w1 = (uint32_t)MEM_W(4, dlAddr);
```

Example: write a word back:

```c
MEM_W(0, addr) = (int32_t)value;                    /* value is the N64 big-endian word */
```

Read byte streams (texture data, vertex arrays) with `MEM_B`. Alternatively, copy them from `host_ptr` and byte-swap each element. A raw `*(int16_t*)host_ptr` gives an incorrect value.

The port has two independent confirmations:

- `do_rom_read` copies the ROM bytes with `MEM_B`, one byte at a time, so that each word is reversed (`runtime/librecomp/src/pi.cpp:64-76`).
- A comment in the harness (`game/stubs.cpp:916-923`):

  > "The runtime stores words in RDRAM byte-reversed relative to the big-endian ROM image (MEM_W reads native little-endian words, MEM_B/MEM_H XOR the byte index)"

**Caution:** structs that you read through `TO_PTR` have the layout of the *reversed* word order. For this reason, the OS structs of the runtime reorder members and add comments ("These 3 reversed due to endianness", `runtime/ultramodern/include/ultramodern/ultra64.h:164-176`, `:84-110`). For renderer data (matrices, vertices, display lists), do **not** cast game memory to a native struct. Read it with `MEM_W`/`MEM_H` into host values.

### 6.4 Call a game function from host code

Copy the argument pattern that the harness uses when it forwards a call (`game/stubs.cpp:1100-1124`, `func_80013224`):

```c
extern "C" void osPiStartDma_recomp(uint8_t* rdram, recomp_context* ctx);

gpr saved_sp = ctx->r29;
ctx->r29 = ADD32(ctx->r29, -0x28);       /* the callee's frame, if it expects one */
ctx->r4 = ...; ctx->r5 = ...;             /* a0..a3 */
MEM_W(0x10, ctx->r29) = ...;              /* 5th+ arguments on the stack */
osPiStartDma_recomp(rdram, ctx);
ctx->r29 = saved_sp;
/* the callee's result is now in ctx->r2 / ctx->f0 */
```

`ADD32` is `recomp.h:89-90`. The frame size is the frame size of the callee. Not all callees need a frame.

---

## 7. The location of a renderer hook in this port

The port already intercepts at the runtime boundary, not in game code:

- The harness subclasses `ultramodern::renderer::RendererContext`. It implements `send_dl(const OSTask*)` and `update_screen()` (`game/main.cpp:141-166`).
- `runtime/ultramodern/include/ultramodern/renderer_context.hpp:96` declares the virtual.
- `task->t.data_ptr` is the display-list address. It is a host-side field of an `OSTask` that the runtime built (see `OSTask_s`, `ultra64.h:140-156`). But `task->t.data_ptr` is a **game address**, so it still needs `host_ptr`.

This header is the natural short-term hook for `gbi_decode`. It needs no change to the game code.

In later phases, *game functions* must call `bt_gfx` directly. These are the routes:

- The cheap route: replace the one game function that owns the display list (section 2, name override). The replacement calls `bt_gfx`.
- The stronger routes: section 3.6 (hook text) or section 4 (recompiled patch). Both put a host call inside the game function itself.

*(Guess, not verified:)* this task did not find the game function that finalises a display list in Banjo-Tooie. Somebody must find it in the decomp and confirm it against a capture.

---

## 8. Summary of the mechanisms

| Mechanism | Where | Touches N64Recomp output? | Limits |
|---|---|---|---|
| Harness name override (`extern "C" void func_XXX(uint8_t*, recomp_context*)`) | `game/stubs.cpp:953` and the other overrides (section 2); weak `RECOMP_FUNC`, `recomp.h:22` | no | clang/emcc only (GCC/MSVC generated defs are strong) |
| `[patches] stubs` | `bt.us.toml:9`; `main.cpp:513-523`, `recompilation.cpp:822-823` | regenerates output | empty weak body; no args read |
| `[patches] ignored` | `bt.us.toml:11`; `main.cpp:526-535` | regenerates output | no section-table entry, indirect calls fail |
| Built-in `reimplemented_funcs` / `ignored_funcs` | `symbol_lists.cpp:3-30, 143+`; `elf.cpp:85-90` | regenerates output | fixed name list in N64Recomp |
| `[[patches.hook]] text` | `bt.us.toml` (none yet); `config.cpp:204-242`; `recompilation.cpp:828-831` | regenerates output | raw C text in generated TU; README says unimplemented |
| `[[patches.instruction]]` | BanjoRecomp `patches.toml:112-142` | regenerates output | one word |
| Recompiled patch (`.recomp_patch` + `syms.ld` 0x8F0000xx) | BanjoRecomp `patches/Makefile:7-11`, `patches.h:4-6`, `syms.ld:1-40`, `recomp_api.cpp:23` | new patch build | heavy: MIPS toolchain + second recomp pass |
| Runtime exports / events / hooks / mod `patch_func` | `overlays.cpp:75`, `mods.hpp:615-625`, `mods.cpp:2704-2721` | no | needs a mod; runtime machinery |

### Direct answer to the question of the task

*Can a host function replace one game function without a change to the N64Recomp output?*

**Yes.** Define `extern "C" void func_XXXXXXXX(uint8_t* rdram, recomp_context* ctx)` in the harness.

- The generated definition is weak under clang (`recomp.h:22`), and the harness definition is strong.
- The direct calls and the function pointer in the section table both resolve to the harness definition.
- The port already does this for `func_8001DE64`, `func_80000450`, `func_800815CC`, `func_80019EC0` and several libultra shims (`game/stubs.cpp:376-409, 871-928, 949-968, 977-1079`).

*How does game code call a host C function?* There are four methods:

- the same name method in reverse: the replaced game function *is* the call into host code;
- a toml `ignored`/`stubs` entry, with a host definition;
- a `[[patches.hook]]` text statement;
- the BanjoRecomp patch route (dummy 0x8F000000 symbol -> recompiled call -> host definition).

---

## 9. Open questions (not confirmed)

1. **The weak binding is an inference, not an observation.**
   - The mechanism relies on clang's `extern inline __attribute__((weak,noinline))` (`recomp.h:22`).
   - It also relies on emcc as the compiler of the game. This part has proof: `game-build/CMakeFiles/4.2.3/CMakeCCompiler.cmake` names `.../emsdk/upstream/emscripten/emcc`, and `emcc -dM` defines `__clang__ 1`.
   - `game-build/CMakeFiles/RecompiledFuncs.dir/` had no `.o` files. Thus a direct check of the ELF binding of a generated function was not possible.
2. **Are the `stubs` entries intended for override?** The emitted empty weak body makes the override possible. But the toml and config code do not say so. The stubs list of the port exists because the harness supplies those functions. *(Guess: intended.)*
3. **`[[patches.hook]]` text injection:** the source implements it.
   - But the upstream README (`N64Recomp/README.md:32`) calls the hook sections unimplemented.
   - No toml in this port uses a hook. Nobody has tested it.
4. **The direct-call override in BanjoRecomp** relies on the link order.
   - The strong function of the patch library must win over the weak function of the game library (`CMakeLists.txt:334-342`, and the link order).
   - This investigation did not read the generated `RecompiledPatches/patches.c` (generated output) to confirm the symbol kinds.
5. **Operation of a native (GCC/MSVC) port:** with a strong generated definition, the name override fails to link. Nobody has tested this. The native renderer of the plan links the same game objects that the wasm build makes. Thus this is a risk only if somebody builds the game objects again with GCC.
6. This note does not identify the Banjo-Tooie function that owns the display list (for the "game calls bt_gfx" route).
