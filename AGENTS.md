# Instructions for agents

These instructions are for AI agents that work on this repository.
Read all of this file before you start.

## Goal

Write C for each function. The C must do the same work as the original assembly.

- An exact match is best. The build checks an exact match.
- If an exact match is not possible, keep the C as a NONMATCHING block.

## Rules

- Do not add the ROM, the extracted assembly (`asm/`), the assets, or build output to git.
- Do not move a `#pragma GLOBAL_ASM` line.
- Do not change the order of functions in a file.
- Do not push and do not open pull requests, unless a person tells you to.
- Do not commit C that you did not build.
- Do not commit C if you did not read the full difference.
- Do not use `volatile`, padding locals, or declarations with empty `()`.
- If a function returns a value, the C must return that value.
- Every called function must have a prototype.
- Parameter types must agree with the prototypes in other files.

## Build

1. From `projects/decomp`, run `make` to build the ROM. The result must be a match.
2. From `projects/decomp`, run `make NONMATCHING=1` to build the ROM from the NONMATCHING C.

## NONMATCHING form

Use this form. Keep the pragma line where it is.

```c
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/<path>/<function>.s")
#else
// NONMATCHING: <what is different>
<C code>
#endif
```

## Check a NONMATCHING function

Do these checks before you keep the function:

1. Make a list of the `jal` targets in the original. Make the same list for your build. The two lists must be the same, in the same order.
2. Find each store in the original. The same store must be in your build, at the same offset and width.
3. Each store must stay on the same side of each call.
4. Read the full difference.

### Permitted differences

- Registers and saved registers.
- Stack slots and frame size.
- Instruction order, delay slots, and branch-likely instructions.
- An inverted branch.
- Operand order for commutative operations.
- `.rodata` labels in place of `R_` or `jtbl_` labels.
- How a constant is loaded.
- Loop shape, if the loop runs the same number of times.

### Differences that are not permitted

Correct these differences. If you cannot correct them, keep the original pragma.

- A missing call, an added call, or a different call order.
- A load or store at a different offset or width.
- A missing store.
- A store that moved across a call.
- A different constant or mask. Keep each `andi 0xff` truncation.
- A signed operation in place of an unsigned operation, or the opposite.
- A different loop stride or loop count.

## Special cases

- Some core files were compiled without optimisation (`-O0`). The build uses `-O2`, so an exact match is not possible. Write normal C and keep it as NONMATCHING.
- Some core files have no `.rodata` in the link. A new float literal can break the link. Use an existing `extern f32` constant.
- A core function with a jump table in `asm/data` can only be a NONMATCHING block. Do not refer to `jtbl_` or `.L` labels from C.
- Do not write C for hand-written assembly. Examples: code that uses `mfc0` or `mtc0`, 64-bit instructions, or code that saves `ra` in the frame of its caller.

## Report

When you finish, tell the person:

- Which functions are exact, which are NONMATCHING, and which you did not do.
- What is different in each NONMATCHING function.
- Whether the call list is the same.
- Whether you read the full difference.
- What you guessed.
