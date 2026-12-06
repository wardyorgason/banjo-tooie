# 0001: Working C before matching C

- **Date:** 2026-12-03
- **Status:** accepted
- **Project:** decomp

## Decision

When a function does not match, keep the first C that does the same work as the original. Put it in a NONMATCHING block.

Build a NONMATCHING ROM from this C. Boot it in the emulator with a boot test.

## Why

- The goal is C that we can use for a port. An exact match is not necessary for this goal.
- Some functions cannot match. Examples: functions from files that the original compiler built without optimisation, and functions with a jump table in `asm/data`.
- A NONMATCHING ROM that boots and plays shows that the C is correct. A match only shows that the bytes are the same.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Accept only exact matches. | Many functions stay as assembly. Progress is slow, and the port cannot use them. |
| Accept C without a check. | Errors stay hidden until the game crashes. |

## Results

- `AGENTS.md` gives the checks for a NONMATCHING function: the call list, the stores, and the full difference.
- Each change to the decomp gets a matching build and a NONMATCHING build.
