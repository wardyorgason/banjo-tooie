# Vocabulary

This is the controlled vocabulary for the documentation in this repository. [STYLE.md](STYLE.md) tells you how to use it.

- Use each word only with the meaning in this file.
- If you need a word that is not here, add it to the correct table. Give it one meaning and an example.
- Technical names (files, functions, symbols, commands, opcodes) do not need an entry.

## 1. Approved general words

### Verbs

| Word | Meaning | Example |
|---|---|---|
| add | put a new item into a set or a file | Add the function to the list. |
| boot | start a ROM in an emulator | Boot the NONMATCHING ROM. |
| build | make a ROM, a program or a library from source files | Build the matching ROM. |
| change | make something different | Change the path in the Makefile. |
| check | look at something to find if it is correct | Check the last line of the log. |
| commit | record changes in git | Commit the fix on the branch. |
| compare | find the differences between two things | Compare the call lists. |
| configure | give a tool or a program the settings that it needs | Configure the build folder. |
| copy | make a second instance of a file or a value | Copy the ROM to the staging folder. |
| create | make a new file, folder, branch or object | Create a worktree. |
| decode | change data from its stored form into a form that you can use | Decode the texture. |
| delete | remove a file or data permanently | Delete the old screenshots. |
| do | complete an action | Do these checks before you commit. |
| draw | put shapes or pixels on the screen or into an image | The backend draws the triangles. |
| examine | look at something carefully to learn about it | Examine the display list. |
| find | get information that you did not have | Find the file that causes the hang. |
| fix | correct an error | Fix the argument order. |
| get | receive or read a value | Get the format from the tile state. |
| give | supply a value or an item | The header gives the offset. |
| install | put a program on a computer so that you can use it | Install the requirements. |
| keep | not change or not remove | Keep the pragma line where it is. |
| load | put data into memory | The game loads the overlay. |
| make sure | do the necessary checks so that a condition is true | Make sure that the tree is clean. |
| merge | join the changes of one branch into a different branch | Merge the branch into `decomp`. |
| move | put something in a different location | Move the file into `config/`. |
| push | send commits to a remote repository | Do not push without permission. |
| read | get information from a file or from memory | Read the full difference. |
| remove | take an item out of a set or a file | Remove the worktree. |
| replace | put one thing in the location of a different thing | Replace the stub with the real function. |
| report | give the results of work | Report each criterion as met or not met. |
| run | start a program or a command | Run the tests. |
| send | move data to a different program or computer | Do not send the ROM to an external service. |
| show | make information visible | The census shows the counts. |
| start | begin an action or a program | Start the server. |
| stop | end an action or a program | Stop the agent. |
| test | do a check that a program operates correctly | Test the decoder. |
| use | do work with a tool, a value or a method | Use the point sampler. |
| verify | do an independent check of a result | A verifier verifies each task. |
| call | start a function from a different function | `func_800DD024` calls `func_800DC028`. |
| capture | record frames, data or output from a running program | Capture 600 VI frames. |
| compile | change source code into machine code | The build compiles each C file. |
| exclude | not include an item | The NONMATCHING build excludes the files in the exclude list. |
| extract | get data out of a larger file | splat extracts the assembly from the ROM. |
| fail | not get the necessary result | If the build fails, report the error. |
| generate | make a file automatically with a tool | The recompiler generates C files. |
| include | make an item part of a set | The census includes all 1,145 models. |
| link | join compiled files into one program or ROM | The linker links the overlays. |
| match | give the same bytes as the original | The function matches. |
| parse | read data and find its parts | The tool parses the geo layout. |
| pass | give a value to a function; or get the necessary result in a test | Pass the ROM path as an argument. The test passes. |
| register | record an item in a table so that a program can find it | The port registers each overlay. |
| replay | run recorded input or data again | Replay the captured display lists. |
| return | give a value back from a function | The function returns `s32`. |
| review | read work to find errors before you accept it | The lead reviews each difference. |
| skip | not do a step or not use an item | The walker skips command 0x10. |
| store | write a value into memory | The original stores the value at offset 0x1C. |
| wait | not continue until a condition is true | Wait until the build stops. |
| walk | read each item of a list or a tree in order | The walker walks the geo layout. |
| write | put text or data into a file or into memory | Write the findings to a note. |

### Nouns

| Word | Meaning | Example |
|---|---|---|
| branch | a line of commits in git. For a CPU instruction, write "branch instruction". | Commit on the `t7-viewer` branch. |
| command | an instruction that you give to a program, or one entry in a display list or a geo layout | Each command has 8 bytes. |
| criterion | one condition that the work must meet | Report each criterion. |
| difference | the part where two things are not the same | Read the full difference. |
| error | a result that is not correct | The log shows no errors. |
| file | a named set of data on a disk | Open the file. |
| folder | a container for files | Put the notes in the `docs/notes/` folder. |
| function | a named part of a program that does one task | The function returns a value. |
| line | one row of text in a file or in an output | Report the last 5 lines. |
| result | what an action or a test gives | Compare the result with the original. |
| step | one instruction in a procedure | Do each step in order. |
| task | one unit of work with its own acceptance criteria | T7 is the last task of Phase 0. |
| value | a number or a text that a variable or a field holds | The value is 0x5188. |
| address | the location of a byte in memory | The address is `0x8012C960`. |
| bug | an error in a program | The fix removes the bug. |
| byte | 8 bits of data | Each command has 8 bytes. |
| cause | the thing that makes a result occur | Find the cause of the hang. |
| entry | one item in a table or a list | The table has 25 entries. |
| flag | a bit or a value that turns a behaviour on or off; or a note that marks an item for more checks | Bit 0 of the flags is the cull flag. |
| frame | one image that the game draws; or the stack area of one function call | The test stops at frame 20000. |
| goal | the result that a task or a plan must get | The goal is working C. |
| header | the data at the start of a file or a block that describes the rest | The model header gives the offsets. |
| layout | the order and the location of the parts of a file, a folder or a structure | The repository layout has two folders. |
| offset | the distance in bytes from the start of a file, a block or a structure | The field is at offset 0x8. |
| owner | the person who owns this repository and makes the decisions | The owner approves each push. |
| phase | one stage of a plan | Phase 0 has 7 tasks. |
| pointer | a value that holds an address | The function reads through a pointer. |
| repository | a git store of files and their history | This repository holds three projects. |
| risk | a possible problem | The plan lists each risk. |
| rule | an instruction that you must always obey | Obey each rule in `AGENTS.md`. |
| symbol | a name for an address in a program | The linker resolves each symbol. |
| worktree | a second working folder of a git repository, on its own branch | Each task works in its own worktree. |

### Adjectives and adverbs

| Word | Meaning | Example |
|---|---|---|
| all | each item of a set, with no exception | Build all models. |
| correct | with no error | The count is correct. |
| different | not the same | The two ROMs are different. |
| equal | the same in value | The two counts are equal. |
| incorrect | with an error | The offset is incorrect. |
| necessary | that you must have or do | The map file is necessary for the NONMATCHING build. |
| possible | that can occur or that you can do | An exact match is not possible. |
| same | not different | Use the same word for the same thing. |
| only | and no other | Change only the paths. |
| equivalent | that does the same work, but is not the same in bytes | The C is equivalent to the original. |
| identical | the same in each byte or in each character | The two files are identical. |
| invalid | not permitted, or not in the correct form | The command id is invalid. |
| native | that runs directly on the computer, not in an emulator or a browser | The native build writes PNG files. |
| optional | that you can use or not use | The `--pad` argument is optional. |
| signed | that can hold a negative number | The counter is signed. |
| unsigned | that cannot hold a negative number | The compare is unsigned. |
| valid | permitted, and in the correct form | Each DL starts on a valid opcode. |

### Connecting words

| Word | Meaning | Example |
|---|---|---|
| after | later than | Build the NONMATCHING ROM after the matching ROM. |
| before | earlier than | Read the difference before you commit. |
| both | the two | Run both builds. |
| each | every one of a set, one at a time | Check each store. |
| if | on the condition that | If the build fails, report the error. |
| not | the negative of a word or a statement | Do not move the pragma. |
| then | after that | Build the ROM. Then boot it. |
| until | up to the time that | Wait until the build stops. |
| when | at the time that | When the test stops, read the log. |

## 2. Words not to use

<!-- check-docs: off -->
| Do not use | Use |
|---|---|
| carry out | do |
| commence | start |
| e.g. | for example |
| ensure | make sure |
| etc. | name all the items |
| figure out | find |
| find out | find |
| go over | read, examine |
| i.e. | that is |
| in order to | to |
| just | (delete the word) |
| leverage | use |
| look into | examine |
| modify | change |
| obtain | get |
| perform | do |
| prior to | before |
| set up | configure, install, create |
| simply | (delete the word) |
| subsequent to | after |
| terminate | stop |
| utilize | use |
| via | through |
<!-- check-docs: on -->

## 3. Project terms

| Term | Meaning |
|---|---|
| asset | One item of game data in the ROM, for example a model, a texture or a sound. |
| asset table | The table in the ROM that gives the location and the type of each asset. It starts at ROM offset 0x5188. |
| attract demo | The demonstration that the game plays when nobody presses a button. We use it to test a ROM in the emulator. |
| base ROM | The original game ROM that you supply. The build uses it to get the assets. We do not commit it. |
| boot test | A test that boots a ROM in the emulator and takes screenshots at given frames. |
| combiner | The settings that tell the graphics hardware how to mix colours and textures. |
| decision record | A file in `docs/decisions/` that records one decision. |
| decomp | The decompilation project in `projects/decomp`. It changes the game's assembly into C. |
| display list (DL) | A list of graphics commands that draws part of a model or a scene. |
| branch instruction | A CPU instruction that can change which instruction runs next, for example `beq` or `bc1tl`. |
| differential emulator (diffemu) | A tool that runs the original assembly and the compiled C of one function in a MIPS emulator, and compares the results. |
| emulator | A program that runs code for a different computer. mupen64plus runs an N64 ROM. Unicorn runs MIPS code for the differential emulator. |
| jump table | A table of addresses that a `switch` statement uses to go to each case. |
| function | One routine of the game. In the decomp, each function has C or a `GLOBAL_ASM` pragma. |
| geo layout | The list of commands in a model that tells the game which display lists to draw, and in which order. |
| `GLOBAL_ASM` pragma | The line that tells the build to use the original assembly for a function. |
| lead | The agent that plans the work, writes the briefs, reads the differences and merges. |
| matching build | The build of the ROM from C that gives the original ROM, byte for byte. |
| model | A 3D object asset. It starts with the word 0x0000000B. Its parts are the geo layout, the display lists, the vertices and the textures. |
| NONMATCHING block | A function whose C does the same work as the original but does not give the same bytes. The C is between `#ifdef NONMATCHING` and `#endif`. |
| NONMATCHING build | The build of the ROM that uses the C of each NONMATCHING block. It must boot and play correctly. |
| overlay | A part of the game code that the game loads into memory only when it is necessary, for example the code for one level. |
| palette (TLUT) | A table of colours for a texture that uses colour indexes. |
| recompiled code | C that a tool makes automatically from the game's machine code. We do not commit it. |
| RDRAM | The main memory of the N64. |
| renderer | The project in `projects/renderer`. It draws the game's models and scenes with a modern graphics API. |
| ROM | A file that holds an N64 game. |
| segment | A memory area that a display list refers to with a number from 0 to 15. |
| texture | An image that the graphics hardware puts on a surface. |
| verifier | A worker that only builds and tests the work of a different worker, and reports the output. |
| vertex | One point of a triangle, with its position, texture coordinates and colour. |
| WebAssembly port | The project in `projects/wasm-port`. It runs the game in a web browser. |
| worker | An agent that does one task from a brief. |
