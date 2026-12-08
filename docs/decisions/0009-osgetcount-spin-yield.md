# 0009: A spin on osGetCount lets the other game threads run

- **Date:** 2026-12-08
- **Status:** accepted
- **Project:** WebAssembly port

## Decision

The harness link wraps `osGetCount_recomp` (`-Wl,--wrap=osGetCount_recomp`).
The wrapper in `stubs.cpp` counts the reads of the CPU count on each host
thread. When a game thread reads the count 64 times with less than 100 us
between the reads, the thread is in a spin. From then on, each read does these
steps:

1. Give one external message (VI, AI, SP, DP or SI) to its queue.
2. Let a game thread with a higher priority run, if one can run.

This is what an interrupt does on the console. `BT_SPIN_YIELD=0` turns the
yield off, for measurements.

The harness also prints these lines:

- `[slowcall]`: an overlay entry call that takes more than `BT_SLOW_CALL_MS`
  (default 40 ms).
- `[busywait]`: a spin on the count that takes more than 20 ms.

## Why

- At each scene change in the intro, `func_800A76F4` (the map change) calls
  `glintrosyncDll_entrypoint_1`. This function spins on `osGetCount` until the
  intro reaches the music time of the next scene. A spin of 1.5 s to 4.5 s is
  usual.
- On the console, the audio thread interrupts the spin, and the music
  continues.
- The runtime changes threads only in OS calls. The spin blocked all other game
  threads, and the audio stopped for the full spin.
- Ward heard a break in the audio at each scene change of the intro.

## Alternatives

| Alternative | Why we did not use it |
|---|---|
| Replace `glintrosyncDll_entrypoint_1` with harness code. | The harness then must read the overlay's table of scene times. The wrap also covers other spins on the count. |
| Make the spin shorter. | The spin keeps the intro in time with the music. A shorter spin changes the game. |
| Yield on each read of the count. | A normal read then waits for the scheduler. Only a read in a spin yields. |
| A larger audio buffer. | A spin of 4 s needs 4 s of audio in the buffer. |

## Results

Node runs, 175 s, `BT_RENDER=none`, the same pad script (Start, then A),
measured with `BT_STALL_MS=50`:

| Scene change | Load work | Spin | Longest audio gap, yield off | Longest audio gap, yield on |
|---|---|---|---|---|
| 1 | about 90 ms | 1499 ms | 1549 ms | under 90 ms |
| 2 | about 60 ms | 5673 ms | 5708 ms | under 90 ms |

- With the yield on, the longest audio gap of the full run was 87 ms.
- The spin has the same length with the yield on and off (1464 ms and
  5669 ms with the yield on). The yield does not change the timing of the
  intro.
- In each spin, the running queue held only the idle thread. All other game
  threads waited for messages, which the yield gives to them.
