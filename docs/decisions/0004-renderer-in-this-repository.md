# 0004: The renderer is in this repository

- **Date:** 2026-12-05
- **Status:** accepted
- **Project:** renderer

## Decision

The renderer is in this repository, in `projects/renderer`.

- We add its files as plain files, in squashed commits.
- We do not use a git subtree.
- We do not keep the history of the separate `bt-render` repository.

## Why

- One repository holds all the projects.
- The history stays short and easy to read.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| A separate repository for the renderer. | The projects are in different locations. |
| A git subtree. | It adds the full history of the other repository, and the merge commits are hard to read. |

## Results

Workers build each renderer task in the `bt-render` repository. After the lead merges a task there, the lead copies the changed files into `projects/renderer` as one commit.
