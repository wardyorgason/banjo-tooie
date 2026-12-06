# 0007: The WebAssembly port harness is in git

- **Date:** 2026-12-06
- **Status:** accepted
- **Project:** WebAssembly port

## Decision

The hand-written files of the port harness live in `projects/wasm-port/`.
The build script `projects/wasm-port/scripts/build.sh` builds them.

| Folder | Contents |
|---|---|
| `projects/wasm-port/harness/` | The C++ and JavaScript harness, the CMake file and the graphics adapter files. |
| `projects/wasm-port/web/` | The page files. |
| `projects/wasm-port/scripts/` | `build.sh` and the GLideN64 patch scripts. |

Only files that a person or an agent wrote go into git. The parts that stay
outside the repository are third-party code, generated code, game data and
build output. The build script points at them by path.

## Why

- Before this decision, the harness lived only in `/home/ward/source/bt-bench/wasm/game`.
- Phase A of the renderer changes these files, and workers change them on branches.
- The owner's playable build must stay safe while a worker changes the harness.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Keep the harness outside the repository. | Phase A cannot work on branches, and the owner's build has no protection. |
| Commit the third-party code too. | The rules of `AGENTS.md` forbid recompiled code and third-party trees in git. |
| Move the old harness with `git mv`. | The old folders are not in git, and the owner's build reads them. |

## Results

- `scripts/build.sh nm /home/ward/source/bt-bench/wasm/build-a0` builds `bt_web.wasm`.
- The script reads the old folders and never writes to them.
- `scripts/gliden64/` holds the patch scripts for the third-party GLideN64 tree.
