# Banjo-Tooie Decomp

This project is a decompilation of Banjo-Tooie (N64, NTSC-U).
It uses the IDO 5.3 compiler.

## Status

This work is not complete. Read this section before you use the code.

Function counts (9,328 functions in all) on 2026-12-04:

| State | Functions | Percent | Meaning |
| --- | --- | --- | --- |
| Exact match | 6,477 | 69.4% | The C compiles to the same bytes as the original. |
| NONMATCHING C | 2,681 | 28.7% | The C does the same work as the original. The bytes are different. |
| Assembly only | 19 | 0.2% | Hand-written assembly. These stay as assembly. |

The remaining entries are data blocks (`R_` labels), not functions.
The byte-size table from the original project is not up to date. We did not regenerate it.

### Known limits

- The NONMATCHING C is not fully validated. A review of each NONMATCHING function is pending.
  Some functions have known questions, for example a prototype that does not agree with its definition.
- A ROM built from the NONMATCHING C (`make NONMATCHING=1`) boots and runs the attract demo past frame 3000 in an emulator. Longer play is not tested yet.
- Most names are placeholders, for example `func_800AF614` and `unk1C`. Few functions have real names.
- Many functions were written with help from AI models. Each one was checked against the original assembly.

## How we check the code

An exact match is checked by the build. The build compares the ROM with the original ROM.

A NONMATCHING function is accepted only when all of these are true:

1. It calls the same functions, in the same order.
2. It writes every value that the original writes, at the same offset and width.
3. Each write stays on the same side of each call.
4. It uses the same constants, masks, and signed or unsigned operations.
5. A person or agent has read the full difference between the two versions.

These differences are permitted: register use, stack layout, instruction order, branch type, and how a constant is loaded.

## Code form

A NONMATCHING function keeps the original assembly as the default:

```c
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/<path>/<function>.s")
#else
// NONMATCHING: <what is different>
<C code>
#endif
```

The default build uses the assembly. Thus the default build is always an exact match.
`make NONMATCHING=1` uses the C.

## Setup

- Clone this repo recursively with git.
  - If you already cloned it, init the submodules recursively: `git submodule update --init --recursive`
- Install packages for the C++ libraries fmtlib and toml11.
  - Ubuntu: `sudo apt install libfmt-dev libtoml11-dev gcc-mips-linux-gnu`
- Install the pip requirements for splat: `python3 -m pip install -r tools/splat/requirements.txt` from `projects/decomp`.
- Install the pip requirements for this project: `python3 -m pip install -r tools/requirements.txt` from `projects/decomp`.
- Put a copy of Banjo-Tooie NTSC-U (SHA1 = af1a89e12b638b8d82cc4c085c8e01d4cba03fb3) in `projects/decomp`. Name it `baserom.us.z64`.
- Run `make setup` from `projects/decomp` to decompress the ROM and split it.
- Run `make` from `projects/decomp` (with an optional job count) to build the ROM. The build compares the result with the original.
- Run `make` first, then run `make NONMATCHING=1` from `projects/decomp` to build a ROM from the NONMATCHING C. This build does not compare the result. It needs the map and ELF of the matching build.

Do not add the ROM, the extracted assembly, or the assets to git.

## Next steps

- Validate each NONMATCHING function.
- Test the NONMATCHING ROM for longer and in more levels.
- Add build scripts and a progress report.
- Give real names to functions and fields.

## Credits

This repository is a fork of [mr-wiseguy/banjo-tooie](https://github.com/mr-wiseguy/banjo-tooie).
