# 0005: No content from the ROM in the repository

- **Date:** 2026-12-01
- **Status:** accepted
- **Project:** all

## Decision

Do not commit these items, and do not send them to an external service:

- the ROM, and all copies of the ROM;
- the assembly that the build extracts from the ROM (`asm/`);
- the assets (`assets/`);
- build output;
- recompiled code, and generated C;
- RDRAM dumps;
- screenshots and frames from the game.

Do not download ROMs.

## Why

The game data is copyright of its owners. The repository holds only work that we wrote.

## Alternatives

None. This is a legal requirement.

## Results

- `.gitignore` ignores the ROM, `asm/`, `assets/` and the build folders.
- Workers print a maximum of 16 bytes of game data at a time.
- Workers do not look at screenshots of the game. They judge results by numbers.
