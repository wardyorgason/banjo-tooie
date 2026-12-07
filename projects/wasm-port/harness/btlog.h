/* btlog: a log ring in the (shared) wasm memory (DEC-120).
 *
 * The page reads the ring from a plain Web Worker, so the lines still reach
 * the server when the browser main thread is busy or frozen. The ring has no
 * lock and never waits: any thread can append a line from inside a draw call.
 *
 * The page also gets the last phase set by any thread and a second block for
 * the last phase set by the browser main thread. Bit 16 of the any-thread code
 * marks a non-main thread.
 */
#ifndef BTWEB_BTLOG_H
#define BTWEB_BTLOG_H

#include <stdint.h>

/* Phase codes for btlog_set_phase. The worker in web/index.html keeps the same
 * names in its PHASES table: change both together. 0 means the main thread is
 * idle. */
enum {
    BTPH_IDLE = 0,
    BTPH_SEND_DL_BEGIN = 1,
    BTPH_SEND_DL_END = 2,
    BTPH_UPDATE_SCREEN_BEGIN = 3,
    BTPH_UPDATE_SCREEN_END = 4,
    BTPH_FRAME_BEGIN = 5,
    BTPH_FRAME_END_FRAME = 6,
    BTPH_PRESENT_BEGIN = 7,
    BTPH_PRESENT_END = 8,
    BTPH_TEXPACK_LOAD = 9
};

#ifdef __cplusplus
extern "C" {
#endif

/* Append one line to the ring. Safe from any thread: no lock, no wait. A line
 * longer than a slot is cut. Under Node (no BT_WEB) the line also goes to
 * stderr. */
void btlog(const char* fmt, ...) __attribute__((format(printf, 1, 2)));

/* Record the phase and argument. In Emscripten bit 16 marks a non-main
 * thread in the any-thread phase block; a main-thread-only block is also kept. */
void btlog_set_phase(int phase, uint32_t arg);

/* Byte offsets in wasm linear memory, for the page. */
void* btlog_ring(void);
uint32_t btlog_ring_size(void);
void* btlog_phase(void);
uint32_t btlog_phase_size(void);

#ifdef __cplusplus
}
#endif

#endif /* BTWEB_BTLOG_H */