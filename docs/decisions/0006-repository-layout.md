# 0006: The repository layout

- **Date:** 2026-12-05
- **Status:** accepted
- **Project:** all

## Decision

The repository has one folder for each project, and one folder for the documentation:

| Folder | Contents |
|---|---|
| `docs/` | The style guide, the vocabulary, the decision records, the plans and the notes. |
| `projects/decomp/` | The decompilation: the Makefile, `config/`, `src/`, `include/`, `lib/`, `tools/` and `scripts/`. |
| `projects/renderer/` | The native renderer. |
| `projects/wasm-port/` | The WebAssembly port. |

The root holds only `README.md`, `AGENTS.md`, `CLAUDE.md` and the git files.

The repository has no GitHub workflow. The owner does not use GitHub to build or to test.

- `AGENTS.md` holds all the instructions for agents.
- `CLAUDE.md` has one line that tells Claude Code to read `AGENTS.md`.

## Why

- The original layout had 26 items in the root. It was hard to know which files went with which project.
- The other repositories of the owner use a small root with folders for each part.
- The documentation and the decisions are in the repository, not only on one computer.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Keep the upstream layout. | The root stays full. |
| Move only the configuration files into `config/`. | The projects stay mixed in the root. |
| Put each project in the root. | The root gets more folders as we add projects. |

## Results

- Run the decomp build from `projects/decomp`.
- The submodules are in `projects/decomp/tools/` and `projects/decomp/lib/`.
- A merge from the upstream repository (`mr-wiseguy/banjo-tooie`) is more difficult, because all the files moved.
