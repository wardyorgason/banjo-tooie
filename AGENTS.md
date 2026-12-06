# Instructions for agents

These instructions are for AI agents that work on this repository.
Read all of this file before you start.

The repository has three projects. Each project has a section in this file.

| Project | Folder | Section |
|---|---|---|
| Decomp | `projects/decomp` | [Decomp](#decomp) |
| Renderer | `projects/renderer` | [Renderer](#renderer) |
| WebAssembly port | `projects/wasm-port` | [WebAssembly port](#webassembly-port) |

## Rules for all projects

- Do not add the ROM, the extracted assembly (`asm/`), the assets, build output, recompiled code or generated C to git.
- Do not send the ROM, recompiled code or RDRAM dumps to an external service.
- Do not download ROMs.
- Do not push and do not open pull requests, unless a person tells you to.
- Do not use `git stash`.
- Put temporary files in a scratchpad folder. Do not use `/tmp`.
- Print a maximum of 16 bytes of game data at a time.
- Do not look at screenshots or frames of the game. Judge results by numbers.
  - Exception: for the renderer, a Claude Sonnet or Opus agent can look at a maximum of 4 preview images for each change. The numbers stay the gate.
- Report each acceptance criterion as met, not met or not checked. Give the command output as evidence.
- Label each guess as a guess.

## Documentation

All documentation follows [docs/STYLE.md](docs/STYLE.md) and uses the words in [docs/VOCABULARY.md](docs/VOCABULARY.md). This includes README files, the files in `docs/`, this file, and code comments that explain a design.

**Caution:** after each change to a documentation file, run the checker. Do not commit a documentation file that has checker errors.

1. Run the checker on each file that you changed:

   ```
   python docs/tools/check_docs.py <file>...
   ```

2. Fix each error.
3. Run the checker again until it shows no errors.

Record each decision in `docs/decisions/`. [docs/README.md](docs/README.md) tells you how.

## Decomp

All decomp commands run from `projects/decomp`.

### Goal

Write C for each function. The C must do the same work as the original assembly.

- An exact match is best. The build checks an exact match.
- If an exact match is not possible, keep the C as a NONMATCHING block.

### Rules

- Do not move a `#pragma GLOBAL_ASM` line.
- Do not change the order of functions in a file.
- Do not commit C that you did not build.
- Do not commit C if you did not read the full difference.
- Do not use `volatile`, padding locals, or declarations with empty `()`.
- If a function returns a value, the C must return that value.
- Every called function must have a prototype.
- Parameter types must agree with the prototypes in other files.

### Build

1. From `projects/decomp`, run `make` to build the ROM. The result must be a match.
2. From `projects/decomp`, run `make NONMATCHING=1` to build the ROM from the NONMATCHING C.

**Caution:** the NONMATCHING build needs the map file of the matching build. Do not delete `build/us` before you run it.

### NONMATCHING form

Use this form. Keep the pragma line where it is.

```c
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/<path>/<function>.s")
#else
// NONMATCHING: <what is different>
<C code>
#endif
```

### Check a NONMATCHING function

Do these checks before you keep the function:

1. Make a list of the `jal` targets in the original.
2. Make the same list for your build.
3. Make sure that the two lists are the same, in the same order.
4. Find each store in the original.
5. Make sure that your build has the same store, at the same offset and width.
6. Make sure that each store stays on the same side of each call.
7. Read the full difference.

#### Permitted differences

- Registers and saved registers.
- Stack slots and frame size.
- Instruction order, delay slots, and branch-likely instructions.
- An inverted branch.
- Operand order for commutative operations.
- `.rodata` labels in place of `R_` or `jtbl_` labels.
- How a constant is loaded.
- Loop shape, if the loop runs the same number of times.

#### Differences that are not permitted

Correct these differences. If you cannot correct them, keep the original pragma.

- A missing call, an added call, or a different call order.
- A load or store at a different offset or width.
- A missing store.
- A store that moved across a call.
- A different constant or mask. Keep each `andi 0xff` truncation.
- A signed operation in place of an unsigned operation, or the opposite.
- A different loop stride or loop count.

### Special cases

- Some core files were compiled without optimisation. The build uses `-O2` for all files.
  - Some of these files were compiled with `-g`, not `-O0`. With `-O0`, IDO writes the old pointer before the new pointer in `cmd = ptr++`. With `-g`, IDO writes the new pointer first.
  - If a file has only unoptimised functions, you can add a rule to the Makefile that compiles only that file with `-g`. Then an exact match is possible. `src/core1/1E43D60.c` is an example.
  - If a file also has optimised functions, write normal C and keep it as NONMATCHING.
- Some core files have no `.rodata` in the link. A new float literal can break the link. Use an existing `extern f32` constant.
- A core function with a jump table in `asm/data` can only be a NONMATCHING block. Do not refer to `jtbl_` or `.L` labels from C.
- Do not write C for hand-written assembly. Examples: code that uses `mfc0` or `mtc0`, 64-bit instructions, or code that saves `ra` in the frame of its caller.

### Report

When you finish, tell the person:

- Which functions are exact, which are NONMATCHING, and which you did not do.
- What is different in each NONMATCHING function.
- Whether the call list is the same.
- Whether you read the full difference.
- What you guessed.

## Renderer

All renderer commands run from `projects/renderer`. The plan is [docs/plans/RENDERER-PHASE0.md](docs/plans/RENDERER-PHASE0.md).

### Build and test

1. Run `bash scripts/build.sh native` to build the native programs and the tests.
2. Run `ctest --test-dir build/native` to run the tests.
3. Run `bash scripts/build.sh web` to build the WebAssembly programs.

### Rules

- The tests use synthetic data. If a tool needs the ROM, it takes the ROM path as an argument.
- Do not commit images, game data or the ROM.
- Write output files from the ROM only to `/home/ward/source/bt-bench/tmp/render/`.
- Library code is C99. `bt_gfx.h` and game-facing code do not use C++.
- A web server listens only on 127.0.0.1.

## WebAssembly port

The port runs the game in a web browser. Its status is in [docs/notes/wasm-port-status.md](docs/notes/wasm-port-status.md). The port code is not in this repository yet.

### Rules

- The recompiler generates C from the game's machine code. Do not commit this recompiled code.
- Do not send recompiled code or RDRAM dumps to an external service.
- Commit only code that a person or an agent wrote.
