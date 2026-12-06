# Writing style

All documentation in this repository follows this style. This includes README files, the files in `docs/`, `AGENTS.md`, and code comments that explain a design.

The style comes from ASD-STE100 (Simplified Technical English). It is not the full standard. It keeps the rules that make text clear and easy to translate, and it uses a short project vocabulary in place of the STE dictionary.

## Why we use this style

- Text is easy to read for people and for agents.
- One word has one meaning, so instructions are not ambiguous.
- Short sentences are easy to check and easy to change.

## Vocabulary

Use the words in [VOCABULARY.md](VOCABULARY.md).

- Use the approved words. Use each word only with the meaning that the vocabulary gives.
- Do not use the words in the "Words not to use" table. Use the replacement.
- If you need a word that is not in the vocabulary, add it. Give it one meaning and an example.
- Technical names are always permitted: file names, folder names, functions, symbols, commands, opcodes and numbers. Write them in backticks: `make NONMATCHING=1`, `func_800DD024`, `G_ENDDL`.

## Rules

### 1. Write short sentences

- A sentence in a procedure has a maximum of 20 words.
- A sentence in a description has a maximum of 25 words.
- Write about one topic in each sentence.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| The census walks every list in the block, and because each list ends with a `G_ENDDL`, the decoder must start again after each one, which the first version did not do. | The census walks every list in the block. Each list ends with a `G_ENDDL`. The decoder must start again after each list. |
<!-- check-docs: on -->

### 2. Write procedures as numbered steps

- Write one instruction in each step.
- Start the step with a verb in the imperative.
- If a step has a condition, put the condition first.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| You should build the matching ROM first and then you can build the NONMATCHING one. | 1. Build the matching ROM.<br>2. Build the NONMATCHING ROM. |
| Run `make setup` if the yaml changed. | If the yaml changed, run `make setup`. |
<!-- check-docs: on -->

### 3. Use the active voice

Say who or what does the action.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| The ROM is built by the Makefile. | The Makefile builds the ROM. |
| Errors are logged once. | The backend logs each error one time. |
<!-- check-docs: on -->

### 4. Use simple tenses

Use the present, the past and the future. Do not use "would", "could" or "should" to give an instruction.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| You should run the tests. | Run the tests. |
| The decoder would have counted 499,797 triangles. | The decoder counts 499,797 triangles. |
<!-- check-docs: on -->

### 5. Use one word for one meaning

Use the same word for the same thing every time. Do not change words to make the text more interesting.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| Build the ROM. Then boot the image in the emulator. | Build the ROM. Then boot the ROM in the emulator. |
<!-- check-docs: on -->

### 6. Do not use phrasal verbs

<!-- check-docs: off -->
A phrasal verb is a verb with a particle, for example "set up" or "find out". Use one verb.
<!-- check-docs: on -->

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| Set up the worktree. | Create the worktree. |
| Find out which file causes the hang. | Find the file that causes the hang. |
<!-- check-docs: on -->

### 7. Keep the articles

Keep "the", "a" and "an". Do not write in telegraph style.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| Copy ROM to staging folder. | Copy the ROM to the staging folder. |
<!-- check-docs: on -->

### 8. Use a maximum of three nouns in a row

Long noun clusters are hard to read. Break them with "of" or "for", or write a clause.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| display list block command count word | the word that gives the number of commands in the display-list block |
<!-- check-docs: on -->

### 9. Write short paragraphs

- Write about one topic in each paragraph.
- A paragraph has a maximum of 6 sentences.
- Use a list or a table for a set of items.

### 10. Put warnings before the step

A warning tells the reader about a risk. Write it before the step that has the risk, not after.

<!-- check-docs: off -->
| Do not write | Write |
|---|---|
| 3. Delete `build/us-nm`. Do not delete `build/us`. | **Caution:** do not delete `build/us`. The NONMATCHING build needs its map file.<br>3. Delete `build/us-nm`. |
<!-- check-docs: on -->

### 11. Write numbers and units clearly

- Write numbers as digits: 3 files, 120 turns, 0x5188.
- Write hexadecimal numbers with `0x`.
- Write the unit after the number: 20 seconds, 4 bytes.

## Document types

| Type | Folder | Contents |
|---|---|---|
| README | the root of each project | What the project is, how to build it, how to test it. |
| Decision record | `docs/decisions/` | One decision: the date, the decision, the reasons, the alternatives. |
| Plan | `docs/plans/` | Work that we will do: the goal, the tasks, the acceptance criteria. |
| Note | `docs/notes/` | How something works: a data format, a tool, a result. |

## Check a document

**Caution:** after each change to a documentation file, run the checker. Do not commit a documentation file that has checker errors.

1. Run the checker on each file that you changed:

   ```
   python docs/tools/check_docs.py <file>...
   ```

2. Fix each error.
3. For each warning, fix the text or keep it if the warning is not correct.
4. Run the checker again until it shows no errors.
5. Read each sentence that you changed.
6. Make sure that the meaning of each changed sentence is correct.
7. If you used a word that is not in the vocabulary, add the word to [VOCABULARY.md](VOCABULARY.md).
