# Banjo-Tooie

This repository holds three projects for Banjo-Tooie (N64, NTSC-U):

| Project | Folder | What it does |
|---|---|---|
| Decomp | [projects/decomp](projects/decomp) | Changes the game's assembly into C. The C builds the original ROM. |
| Renderer | [projects/renderer](projects/renderer) | Draws the game's models with a modern graphics API. |
| WebAssembly port | [projects/wasm-port](projects/wasm-port) | Runs the game in a web browser. |

Each project has a README that tells you how to build it and how to test it.

## Layout

| Folder or file | Contents |
|---|---|
| `AGENTS.md` | The instructions for AI agents. |
| `CLAUDE.md` | One line that tells Claude Code to read `AGENTS.md`. |
| `docs/` | The style guide, the vocabulary, the decision records, the plans and the notes. See [docs/README.md](docs/README.md). |
| `projects/` | One folder for each project. |

## Game data

This repository does not hold the ROM or data from the ROM. To build the decomp, supply your own copy of the ROM. [projects/decomp/README.md](projects/decomp/README.md) tells you how.

## Credits

The decomp is a fork of [mr-wiseguy/banjo-tooie](https://github.com/mr-wiseguy/banjo-tooie).
