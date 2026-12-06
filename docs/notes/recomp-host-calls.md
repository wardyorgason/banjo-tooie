# Recompiled game code and host C code: calls, replacements, pointers

Investigation for Renderer Phase 0, task T4. Sources: the Banjo-Tooie wasm port's
N64Recomp source (`/home/ward/source/bt-bench/wasm/runtime/N64Recomp`), its N64ModernRuntime
(`/home/ward/source/bt-bench/wasm/runtime`), the port harness (`/home/ward/source/bt-bench/wasm/game`),
the config in use (`/home/ward/source/bt-bench/wasm/variants/matching/bt.us.toml`) and the
Banjo-Kazooie recomp's patch tree (`C:\Users\wardy\source\BanjoRecomp`).

WSL paths below are as seen from inside WSL; Windows paths are marked.

---

## 1. What a recompiled function looks like

N64Recomp emits, for every function it keeps, a C function with a fixed signature:

```c
RECOMP_FUNC void func_8001DE64(uint8_t* rdram, recomp_context* ctx) {
    uint64_t hi = 0, lo = 0, result = 0;
    int c1cs = 0;
    ...
}
```

- Emission: `runtime/N64Recomp/src/cgenerator.cpp:395-403` (`emit_function_start`), close
  at `:405-407`.
- Signature typedef: `runtime/N64Recomp/include/recomp.h:442-446`
  (`typedef void (recomp_func_t)(uint8_t* rdram, recomp_context* ctx);`, plus a
  `recomp_func_ext_t` with a third `uintptr_t arg` used by generated shims).
- `RECOMP_FUNC` (`recomp.h:10-36`):
  - MSVC: `__declspec(noinline)` (`:13`).
  - clang: `extern inline __attribute__((weak,noinline))` (`:22`).
  - GCC: `__attribute__((noipa, optimize("rounding-math")))` (`:30`) — **not weak**.

The port builds the game C with Emscripten (clang), so in this port every generated
definition is a **weak symbol**. That fact is what makes harness overrides work (section 2).

Calls the generated code makes:

| kind | generated C | source |
|---|---|---|
| direct call to a known function | `func_XXXXXXXX(rdram, ctx);` | `cgenerator.cpp:423-424` |
| direct call through a reference symbol (patch builds) | `Name(rdram, ctx);` | `cgenerator.cpp:417-421` |
| indirect call / ambiguous jal | `LOOKUP_FUNC(0xXXXXXXXX)(rdram, ctx);` | `cgenerator.cpp:409-415`, macro `recomp.h:450-451` |
| event symbol | `recomp_trigger_event(rdram, ctx, base_event_index + N);` | `cgenerator.cpp:556-558`, chosen in `recompilation.cpp:306-320` |

`LOOKUP_FUNC(addr)` is `get_function((int32_t)addr)`
(`runtime/librecomp/src/overlays.cpp:389-401`); it fails hard (assert + exit) if the address
is not in the function map. A weak hook `recomp_func_lookup_failed` lets the harness log it
(`overlays.cpp:385-396`; the port defines it at `game/stubs.cpp:348`).

Registers live in the context struct, not in host registers:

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

Runtime helpers for host C++ (not C): `runtime/librecomp/include/librecomp/helpers.hpp`
- `_arg<0..3, T>(rdram, ctx)` reads `ctx->r4..r7`, converting pointers with `TO_PTR`
  (`:9-38`); arg 1 as `float` comes from `ctx->f12.fl`, not from r5 (`:12-16`).
- `_arg<4+, T>` reads the stack at `MEM_W(index*4, ctx->r29)` (`:40-57`).
- `_return(ctx, v)` writes `ctx->r2` or `ctx->f0.fl` (`:94-109`).
- `_arg_string` reads a game string with `MEM_B` (`:74-92`).

These are C++ templates, so they are only usable in the C++ harness; a C host function must do
the same by hand (section 6).

---

## 2. Replacing a game function with a host function (harness name override)

**Answer: yes — in this port, without touching N64Recomp output.**

Mechanism: a recompiled function is emitted under the ELF symbol's name, and with clang/emcc
that definition is weak (`recomp.h:22`). The harness defines a function with the *same C name*
as a strong symbol; the linker prefers the strong definition, and every reference to the name
(direct `Name(rdram, ctx)` calls and the `{ .func = Name, ... }` entry in the generated section
table) binds to the harness function.

Evidence in the port's own harness (`/home/ward/source/bt-bench/wasm/game/stubs.cpp`):
- `func_8001DE64` — copy-protection thread replaced: `:949-968`.
- `func_80000450` — boot / decompression replaced: `:376-409`.
- `func_800815CC` — overlay-table setup replaced: `:871-878`.
- `func_80019EC0` — core2 loader replaced: `:892-928`.
- `os-ready` libultra shims: `__osSiGetAccess_recomp` `:977`, `__osSiRawStartDma_recomp`
  `:1031`, `osPfsInit_recomp` `:1067`, `osViGetCurrentLine_recomp` `:1071`.

Link layout that makes it work: the game objects are compiled as an OBJECT library
(`game/CMakeLists.txt:25-27`) and linked directly into the executable
(`game/CMakeLists.txt:87-98`), with `-Wno-implicit-function-declaration` (`:54`) because the
harness does not include the generated `funcs.h`.

Minimal example (C++ or C, compiled into the harness, not into the game output):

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

Limits and gotchas:
- The signature must be exactly `void (uint8_t*, recomp_context*)`. The generated caller has no
  prototype for it (`-Wno-implicit-function-declaration`), so a wrong signature is a silent
  calling-convention break, not a compile error.
- With a **GCC** or **MSVC** host build the generated definition is strong
  (`recomp.h:13`, `:30`), so the same trick would be a duplicate-symbol link error. This port
  is Emscripten/clang, so it is fine. *(A native GCC port would need `stubs`/`ignored` in the
  toml instead — see section 3.)*
- Replacing the function does not change RDRAM: the original code image is still loaded
  (`runtime/librecomp/src/recomp.cpp:536-553` loops over base sections and
  `recomp::do_rom_read`s each). Anything that *reads* game code bytes (e.g. the overlay
  syscall-stub decoder, `stubs.cpp:4-9`) still sees the original instructions.
- The function map is filled from the section table, which names the symbol
  (`N64Recomp/src/main.cpp:963-966` emits `{ .func = func_name, .offset = ..., .rom_size = ... }`),
  so indirect `LOOKUP_FUNC` dispatch also reaches the host replacement.
- Overlays are registered at startup by the harness: `game/register_overlays.cpp:14-26`
  (`recomp::overlays::register_overlays`), and `init_overlays` builds the map
  (`overlays.cpp:278-300`, `load_overlay` at `:155-...`).

---

## 3. Config-driven mechanisms (N64Recomp toml)

Config options are parsed in `N64Recomp/src/config.cpp` into `N64Recomp::Config`
(`config.h:38-77`). The vector fields that matter here are `stubbed_funcs`, `ignored_funcs`,
`renamed_funcs`, `instruction_patches`, `function_hooks`, `manual_functions` (`config.h:58-64`).

### 3.1 `[patches] stubs = [...]`

The function is *still emitted* but with an empty body: the recompiler writes the function
header (`recompilation.cpp:814`) and skips analysis and code generation
(`recompilation.cpp:822-823`), then closes the function. Under clang the result is a **weak
empty function**, so the harness can override it, and if nothing overrides it, calls return
immediately with whatever is in `r2`.

Used in the port for boot libultra and the syscall stubs: `variants/matching/bt.us.toml:9`
(`func_800136D0`, `func_800138BC`, ..., `boot_osWritebackDCache`).

### 3.2 `[patches] ignored = [...]`

The function is not emitted at all (`main.cpp:526-535`), and it gets no prototype in the
generated `funcs.h` (`main.cpp:740` only declares `!ignored && words.size() != 0`). Callers
still emit a by-name call, which compiles as an implicit declaration and links against a host
definition. This is how the port reaches host code for functions it does not want to
recompile: `bt.us.toml:11` ignores `boot___osException`, `boot_handle_CpU`,
`func_8001DDC0`, `ovl_entrypoint_alternate`.

Limit: an ignored function has **no entry in the section table**, so an indirect call to its
address fails in `get_function` (`overlays.cpp:389-401`).

### 3.3 `[patches] renamed = [...]`

Renames a function (`main.cpp:538+`, `elf.cpp:59-61` for the `_recomp` suffix path). Used by
N64Recomp itself for built-in reimplementations (see 3.5).

### 3.4 `[[patches.instruction]]` — one-instruction patch

```toml
[[patches.instruction]]
func = "viewport_setRenderPerspectiveMatrix"
vram = 0x8024C9A8
value = 0x3C0E8000       # lui $t6, 0xA000 -> 0x8000
```

Parsed at `config.cpp:160-200`, applied at `main.cpp:556-576` (replaces one word in the
function's `words` before recompilation). Used heavily in BanjoRecomp
(`C:\Users\wardy\source\BanjoRecomp\patches.toml:112-142`). Limit: one aligned instruction,
no insertion.

### 3.5 Built-in reimplementation lists (`ignored_funcs` / `reimplemented_funcs`)

`N64Recomp/src/symbol_lists.cpp` holds two hard-coded name sets: `reimplemented_funcs`
(`:3-30`: `osInitialize`, `osVi*`, `osAi*`, `osDp*`, `osSpTask*`, ...) and `ignored_funcs`
(`:143+`). During ELF load, a matching symbol is renamed `Name_recomp`, marked ignored and, for
`reimplemented_funcs`, `reimplemented = true` (`elf.cpp:85-90`; also `main.cpp:455-464`).
`main.cpp:788-790` still emits a prototype for reimplemented functions, and `main.cpp:961-966`
keeps them in the section table with size 0 (so their addresses exist).

This is the everyday "recompiled game code calls a host C function" path in the port: the game
calls `osDpGetStatus_recomp` etc., and librecomp/harness provides it. The port lists the extra
ones the game needs in `wasm/wasm_recomp_protos.h:9-13`, and the harness defines the missing
ones in `stubs.cpp:977-1079`.

If you want this for a *game* function rather than a libultra one, put it in `ignored` (3.2)
or `stubs` (3.1) in the toml — that requires regenerating the N64Recomp output, but it is a
config change, not editing generated C.

### 3.6 `[[patches.hook]]` — injected C text

```toml
[[patches.hook]]
func = "func_80012345"
before_vram = 0x80012345          # optional; omit for "before the whole function"
text = "bt_on_func_entry(rdram, ctx);"
```

Parsed at `config.cpp:204-242` (`func`, `before_vram`, `text`; `before_vram` must be
word-aligned), attached at `main.cpp:579-612`, and emitted as raw text into the function:
at the top when `before_vram == -1` (`recompilation.cpp:828-831`), or before the instruction
with that vram (`recompilation.cpp:163-166`). Note the upstream README still calls this
"currently unimplemented" (`N64Recomp/README.md:32`), but the source above does implement text
injection.

Limits: the text is compiled inside the generated .c file, so it can only see what that file
sees (`rdram`, `ctx`, `hi`/`lo`/`result`, and whatever `recomp_include` pulls in —
`bt.us.toml:2` includes `recomp.h` and `wasm_recomp_protos.h`). It must be a statement (or
block) with no braces problems; it cannot declare new file-scope functions. It is a good way
to call a host function from a chosen game function without replacing the whole function.

### 3.7 `manual_funcs`

`N64Recomp/src/main.cpp:17-60`, parsed at `config.cpp:15-54`; declares a function that the ELF
symbols do not describe (name, section, vram, size) and reads its words from the ELF. Used in
BanjoRecomp for two boot functions (`banjo.us.rev0.toml:14-17`). It only adds a function to the
recompilation; it is not a host-call mechanism itself.

### 3.8 `allow_exports`, `single_file_output`, `strict_patch_mode`

- `allow_exports` (`config.cpp:502-507`) makes functions in a `.recomp_export` section
  (`context.h:83-86`) appear in a generated export table (`main.cpp:1030-1045`), registered by
  `recomp::overlays::register_base_exports` (`overlays.cpp:75-98`). Mods resolve exports by
  name.
- `single_file_output` (`config.cpp:363-368`) emits all functions into one file, for patch
  builds; `README.md:36-41` explains the link-order trick (patched functions come first, the
  linker keeps them over the originals).
- `strict_patch_mode` (`config.cpp:511-517`, `main.cpp:746-762`) checks that every
  `.recomp_patch` function exists in the reference symbol list and that no non-patch function
  shadows a reference symbol.

---

## 4. Recompiled patch code (the BanjoRecomp model)

This is a second, independent way to replace game functions and to call host code. It works by
writing the replacement as *N64 C*, compiling it to MIPS, and recompiling that binary.

1. Patch C is compiled with clang for mips2 and linked against a dummy-address symbol file:
   `C:\Users\wardy\source\BanjoRecomp\patches\Makefile:7-11`
   (`-target mips -mips2 -mabi=32`, `-nostdlib -T patches.ld -T syms.ld`).
2. `syms.ld` gives host functions dummy addresses in 0x8F000000..0x8FFFFFFF
   (`patches\syms.ld:1-40`, e.g. `recomp_puts = 0x8F000000;`). A call to that address in the
   patch C is recompiled into a call to the host symbol of that name.
3. Replacement functions are marked with `RECOMP_PATCH`, which is just
   `__attribute__((section(".recomp_patch")))`
   (`patches\patches.h:4-6`; also `RECOMP_EXPORT`, `RECOMP_FORCE_PATCH`).
   Example: `patches\graphics_patches.c:78` (`RECOMP_PATCH void game_draw(s32 arg0)`).
4. N64Recomp recompiles `patches.elf` with `single_file_output = true`,
   `strict_patch_mode = true` and reference symbol files
   (`C:\Users\wardy\source\BanjoRecomp\patches.toml:3-20`). It recognises the section names
   `.recomp_patch` / `.recomp_force_patch` / `.recomp_export` / `.recomp_event`
   (`N64Recomp/include/recompiler/context.h:83-86`).
5. At startup the patch binary and its section table are registered with librecomp
   (`C:\Users\wardy\source\BanjoRecomp\src\main\register_patches.cpp:12-17`;
   `recomp::overlays::register_patches`, `runtime/librecomp/src/overlays.cpp:54-70`), and
   `init_overlays` loads them into the function map (`overlays.cpp:278-300`, via
   `load_patch_functions`).
6. Direct calls keep working because the patched function's name is the same and both outputs
   are weak under clang; the patch library is linked before the game library
   (`C:\Users\wardy\source\BanjoRecomp\CMakeLists.txt:334-342`, `PatchesLib` before
   `RecompiledFuncs`).

Host function reached from recompiled patch code: the patch C calls `recomp_puts(...)` at
0x8F000000, the recompiled patch function calls `recomp_puts(rdram, ctx)`, and
`C:\Users\wardy\source\BanjoRecomp\src\game\recomp_api.cpp:23` defines it:

```c
extern "C" void recomp_puts(uint8_t* rdram, recomp_context* ctx) {
    PTR(char) cur_str = _arg<0, PTR(char)>(rdram, ctx);
    u32 length = _arg<1, u32>(rdram, ctx);
    for (u32 i = 0; i < length; i++) fprintf(stdout, "%c", MEM_B(i, (gpr)cur_str));
}
```

Limits: this needs a patch ELF build and a second N64Recomp pass; the patch C must be valid N64
C with N64 headers; every host function it calls must exist in `syms.ld` with a unique
0x8F0000xx address. It is the cleanest way to have *game* code call a host API, but it is much
heavier than the harness override.

---

## 5. Runtime exports, events, hooks and mods

These live entirely in N64ModernRuntime and need no game-code change, but they are a mod
system rather than a direct hookup.

- **Exports**: `recomp::overlays::register_base_export(name, func)` /
  `get_base_export(name)` (`overlays.hpp:27-29, 49`; `overlays.cpp:65-...`), filled from the
  generated export table (section 3.8) or by the integator. A mod or host code can look up a
  game function by name.
- **Events**: `recomp_trigger_event(rdram, ctx, index)` (`mods.hpp:672`), with callbacks
  registered through `register_event_callback` (`mods.hpp:615`). Event *symbols* in N64Recomp
  are relocations to the `.recomp_event` section (`context.h:80, 83-86`;
  `recompilation.cpp:306-320`).
- **Hooks**: `register_hook` / `run_hook` / `set_hook_type` (`mods.hpp:618-625`);
  `HookDefinition` at `mods.hpp:40`. Hooks are per-function entry/return slots, installed by
  patching the function at runtime.
- **Function replacement**: `patch_func(target, replacement)` (`mods.cpp:614`) rewrites the
  target's prologue in executable memory; used for mod replacements at `mods.cpp:2704-2721`,
  with the original bytes saved for unload (`PatchData`, `mods.hpp:278-283`).
  Evidence of the intent: BanjoRecomp disables identical-code-folding on MSVC so functions can
  be patched (`CMakeLists.txt:205`).

For the renderer phase these are overkill; section 2 or 3.6 is enough.

---

## 6. Passing game pointers to a host function, and byte order

### 6.1 The address space

`rdram` is a host buffer whose byte 0 corresponds to N64 address 0x80000000 (KSEG0).
`recomp::mem_size` is 512 MB and, under Emscripten, 1024 MB is allocated flat so KSEG1
(0xA0000000..) also lands inside it (`runtime/librecomp/include/librecomp/addresses.hpp:9-17`;
allocation at `runtime/librecomp/src/recomp.cpp:1004-1035`). Native builds commit only the
first 512 MB and leave 0xA0000000+ inaccessible (`addresses.hpp:11-14`).

Two equivalent translations:

```c
/* what the recompiler/runtime uses */
#define TO_PTR(type, var) ((type*)(&rdram[(uint64_t)var - 0xFFFFFFFF80000000]))
/* runtime/ultramodern/include/ultramodern/ultra64.h:42 */

static inline uint8_t* host_ptr(uint8_t* rdram, uint32_t addr) {
    return rdram + (uint32_t)(addr - 0x80000000u);   /* same thing, KSEG0 only */
}
```

The `- 0xFFFFFFFF80000000` is a 64-bit subtraction: 0x80000000 maps to index 0 and
0x80800000 to index 0x800000.

### 6.2 Reading arguments and converting a pointer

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

Floating-point arguments arrive in `ctx->f12`/`ctx->f14` (`f12.fl`, `f14.fl`); the *integer*
view of `f12` is `ctx->f12.u32l` (`recomp.h:401-412`; `helpers.hpp:59-72`). A `float` first
argument is in `ctx->f12.fl`, not `ctx->r4`.

### 6.3 Byte order

RDRAM words are stored **native little-endian**, i.e. each N64 big-endian word is byte-reversed
in place. The access macros hide this (`recomp.h:95-108`):

```c
#define MEM_W(offset, reg)  (*(int32_t*)(rdram + ((((reg) + (offset)))   - 0xFFFFFFFF80000000)))
#define MEM_H(offset, reg)  (*(int16_t*)(rdram + ((((reg) + (offset)) ^ 2) - 0xFFFFFFFF80000000)))
#define MEM_B(offset, reg)  (*(int8_t* )(rdram + ((((reg) + (offset)) ^ 3) - 0xFFFFFFFF80000000)))
/* and the unsigned HU/BU variants, recomp.h:104-108 */
```

So `MEM_W(0, addr)` is the big-endian word value at game address `addr`
(`MEM_W(0, 0x80000000) == rdram[0..3]` interpreted little-endian), while `MEM_B(i, addr)` is
the *i*-th byte of the big-endian stream (the XOR 3 flips the index). Concretely, reading the
F3DEX2 opcode word of a display list:

```c
uint32_t w0 = (uint32_t)MEM_W(0, dlAddr);          /* correct N64 word value */
uint32_t op = w0 >> 24;                            /* e.g. 0x06 = G_DL */
uint32_t w1 = (uint32_t)MEM_W(4, dlAddr);
```

and writing a word back:

```c
MEM_W(0, addr) = (int32_t)value;                    /* value is the N64 big-endian word */
```

Byte streams (texture data, vertex arrays) must be read with `MEM_B` (or copied from
`host_ptr` and byte-swapped per element); a raw `*(int16_t*)host_ptr` gives the wrong value.
Two independent confirmations in the port: `do_rom_read` copies ROM bytes with `MEM_B` per byte
so that each word comes out reversed (`runtime/librecomp/src/pi.cpp:64-76`), and the harness
comment "The runtime stores words in RDRAM byte-reversed relative to the big-endian ROM image
(MEM_W reads native little-endian words, MEM_B/MEM_H XOR the byte index)"
(`game/stubs.cpp:916-923`).

Caveat: structs read through `TO_PTR` are laid out for the *reversed* word order, which is why
the runtime's OS structs reorder members and add comments ("These 3 reversed due to
endianness", `runtime/ultramodern/include/ultramodern/ultra64.h:164-176`, `:84-110`). For
renderer data (matrices, vertices, display lists) do **not** cast game memory to a native
struct; read with `MEM_W`/`MEM_H` into host values.

### 6.4 Calling a game function from host code

Copy the argument pattern the harness already uses when it forwards a call
(`game/stubs.cpp:1100-1124`, `func_80013224`):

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

`ADD32` is `recomp.h:89-90`. The frame size is the callee's own; not all callees need one.

---

## 7. Where a renderer hook would sit in this port

The port already intercepts at the runtime boundary rather than in game code: the harness
subclasses `ultramodern::renderer::RendererContext` and implements `send_dl(const OSTask*)`
and `update_screen()` (`game/main.cpp:141-166`; the virtual is declared in
`runtime/ultramodern/include/ultramodern/renderer_context.hpp:96`). `task->t.data_ptr` is the
display-list address and is already a host-side field of an `OSTask` the runtime built (see
`OSTask_s`, `ultra64.h:140-156`), so `task->t.data_ptr` is a **game address** that still needs
`host_ptr`. This header is the natural short-term hook for `gbi_decode`, and it needs no game
code change at all.

For later phases where *game functions* must call `bt_gfx` directly, the cheap route is:
replace the one game function that owns the display list (section 2, name override) and have
the replacement call `bt_gfx`. The stronger route is section 3.6 (hook text) or section 4
(recompiled patch), both of which put a host call inside the game function itself.

*(Guess — not verified:)* the exact game function that finalises a display list in Banjo-Tooie
is not identified in this task; it must be found in the decomp and confirmed against a capture.

---

## 8. Mechanisms summary

| Mechanism | Where | Touches N64Recomp output? | Limits |
|---|---|---|---|
| Harness name override (`extern "C" void func_XXX(uint8_t*, recomp_context*)`) | `game/stubs.cpp:953` etc.; weak `RECOMP_FUNC`, `recomp.h:22` | no | clang/emcc only (GCC/MSVC generated defs are strong) |
| `[patches] stubs` | `bt.us.toml:9`; `main.cpp:513-523`, `recompilation.cpp:822-823` | regenerates output | empty weak body; no args read |
| `[patches] ignored` | `bt.us.toml:11`; `main.cpp:526-535` | regenerates output | no section-table entry, indirect calls fail |
| Built-in `reimplemented_funcs` / `ignored_funcs` | `symbol_lists.cpp:3-30, 143+`; `elf.cpp:85-90` | regenerates output | fixed name list in N64Recomp |
| `[[patches.hook]] text` | `bt.us.toml` (none yet); `config.cpp:204-242`; `recompilation.cpp:828-831` | regenerates output | raw C text in generated TU; README says unimplemented |
| `[[patches.instruction]]` | BanjoRecomp `patches.toml:112-142` | regenerates output | one word |
| Recompiled patch (`.recomp_patch` + `syms.ld` 0x8F0000xx) | BanjoRecomp `patches/Makefile:7-11`, `patches.h:4-6`, `syms.ld:1-40`, `recomp_api.cpp:23` | new patch build | heavy: MIPS toolchain + second recomp pass |
| Runtime exports / events / hooks / mod `patch_func` | `overlays.cpp:75`, `mods.hpp:615-625`, `mods.cpp:2704-2721` | no | needs a mod; runtime machinery |

### Direct answer to the task's question

*Can a host function replace one game function without touching N64Recomp output?*
**Yes.** Define `extern "C" void func_XXXXXXXX(uint8_t* rdram, recomp_context* ctx)` in the
harness. The generated definition is weak under clang (`recomp.h:22`), the harness definition
is strong, and both direct calls and the section-table function pointer resolve to it. The
port already does this for `func_8001DE64`, `func_80000450`, `func_800815CC`, `func_80019EC0`
and several libultra shims (`game/stubs.cpp:376-409, 871-928, 949-968, 977-1079`).

*How does game code call a host C function?* Either by the same name trick in reverse (the
game function that is replaced *is* the call into host code), through a toml `ignored`/`stubs`
entry plus a host definition, through a `[[patches.hook]]` text statement, or through the
BanjoRecomp patch route (dummy 0x8F000000 symbol -> recompiled call -> host definition).

---

## 9. Open questions (not confirmed)

1. **Weak binding was inferred, not observed.** The mechanism relies on clang's
   `extern inline __attribute__((weak,noinline))` (`recomp.h:22`) and on the game being built by
   emcc (confirmed: `game-build/CMakeFiles/4.2.3/CMakeCCompiler.cmake` names
   `.../emsdk/upstream/emscripten/emcc`; `emcc -dM` defines `__clang__ 1`). No `.o` files were
   available in `game-build/CMakeFiles/RecompiledFuncs.dir/` to confirm the ELF binding of a
   generated function directly.
2. **Whether `stubs` entries are intended to be overridden.** The emitted empty weak body makes
   the override work, but the toml/config code does not say so; the port's stubs list exists
   because the harness supplies those functions. *(Guess: intended.)*
3. **`[[patches.hook]]` text injection** is implemented in the source but the upstream README
   (`N64Recomp/README.md:32`) calls the hook sections unimplemented, and no toml in this port
   uses a hook. Not exercised.
4. **BanjoRecomp direct-call override** relies on the patch library's strong function winning
   over the game library's weak one (`CMakeLists.txt:334-342` plus link order). I did not read
   the generated `RecompiledPatches/patches.c` (generated output) to confirm the symbol kinds.
5. **Native (GCC/MSVC) port behaviour**: with a strong generated definition the name override
   would fail to link. Not tested; the plan's native renderer links the same wasm-built game
   objects, so this is only a risk if the game objects are ever rebuilt with GCC.
6. The exact Banjo-Tooie function that owns the display list (for the "game calls bt_gfx"
   route) is not identified here.
