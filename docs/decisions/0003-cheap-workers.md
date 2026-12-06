# 0003: Cheap worker models do the build tasks

- **Date:** 2026-12-05
- **Status:** accepted
- **Project:** all

## Decision

- Cheap worker models do the build tasks. The lead plans the work, writes the briefs, reads each difference and merges.
- Each new task uses the next model in this sequence: DeepSeek, MiMo, Luna, Ling. A task that needs a second run uses the model of the first run.
- Ling does only builds, test runs and verification. It does not do complex tasks.
- A verifier builds and tests each task independently before the lead merges it.
- The lead or a strong model writes the documentation. DeepSeek and MiMo can write and change documentation.
- Ling does not write or change documentation. Ling can examine documentation and suggest small fixes. A different model checks each fix to make sure that the meaning stays the same.

## Why

- The cheap models cost much less than the lead model.
- A rotation lets us compare the models on real work.
- An independent verifier finds results that a worker reports but did not get.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| The lead model does all tasks. | The cost is high. |
| One cheap model does all tasks. | We cannot compare the models. |

## Results

- Each run gets a rating for completion and quality.
- Research and building are different tasks. If a fact is not known, an investigation task finds it first. A build task then uses the findings.
