/* btlog: a log ring in the (shared) wasm memory (DEC-120). See btlog.h.
 *
 * Layout, shared with the page's worker (web/index.html):
 *
 *   ring:  offset 0  uint32  write   lines claimed so far (atomic)
 *          offset 16 slot 0          one 160-byte slot per line
 *          ...
 *          slot:  +0 uint32 seq      the line number this slot holds (atomic)
 *                 +4 uint32 len      text bytes, no terminator
 *                 +8 char   text[152]
 *
 * A slot is valid when seq equals the line number. The writer fills len and
 * text first, then stores seq with release; a reader loads seq with acquire.
 * The ring is 1024 lines, so a reader that falls more than that behind loses
 * the oldest lines.
 *
 *   phase: +0 uint32 seq    increments on every set (atomic)
 *          +4 int32  code   BTPH_*; bit 16 marks non-main thread (atomic)
 *          +8 uint32 arg
 *          +12 uint32 ms    time in ms (emscripten_get_now under BT_WEB)
 *   main phase: the next 16 bytes, updated only by the main thread
 *
 * The page reads seq before and after the fields; a mismatch means a newer
 * phase was set in between.
 */
#include "btlog.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <atomic>
#include <chrono>

#ifdef BT_WEB
#include <emscripten/emscripten.h>
#endif
#ifdef __EMSCRIPTEN__
#include <emscripten/threading.h>
#endif

namespace {

constexpr uint32_t kSlots = 1024;
constexpr uint32_t kTextSize = 152;

struct Slot {
    std::atomic<uint32_t> seq;
    uint32_t len;
    char text[kTextSize];
};

// The offsets above are the contract with web/index.html's worker.
static_assert(sizeof(Slot) == 160, "a ring slot is one 160-byte line");

struct LogRing {
    std::atomic<uint32_t> write;
    uint32_t pad[3];
    Slot slots[kSlots];
};

struct Phase {
    std::atomic<uint32_t> seq;
    std::atomic<int32_t> code;
    std::atomic<uint32_t> arg;
    std::atomic<uint32_t> ms;
};

static_assert(sizeof(Phase) == 16, "the phase block is four 32-bit words");

alignas(16) char g_mem[sizeof(LogRing) + 2 * sizeof(Phase) + 64];
LogRing* const g_ring = reinterpret_cast<LogRing*>(g_mem);
Phase* const g_phase = reinterpret_cast<Phase*>(g_mem + sizeof(LogRing));
Phase* const g_main_phase = reinterpret_cast<Phase*>(g_mem + sizeof(LogRing) + sizeof(Phase));

uint32_t now_ms() {
#ifdef BT_WEB
    return static_cast<uint32_t>(emscripten_get_now());
#else
    using clock = std::chrono::steady_clock;
    return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
        clock::now().time_since_epoch()).count());
#endif
}

} // namespace

void btlog(const char* fmt, ...) {
    char line[kTextSize];
    va_list ap;
    int n;
    uint32_t number;

    va_start(ap, fmt);
    n = vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    if (n < 0) {
        n = 0;
    }
    if (static_cast<size_t>(n) >= sizeof(line)) {
        n = static_cast<int>(sizeof(line) - 1);  // cut: the slot has no room
    }

    number = g_ring->write.fetch_add(1, std::memory_order_relaxed) + 1;
    Slot& slot = g_ring->slots[(number - 1) % kSlots];
    slot.len = static_cast<uint32_t>(n);
    if (n > 0) {
        memcpy(slot.text, line, static_cast<size_t>(n));
    }
    slot.seq.store(number, std::memory_order_release);

#ifndef BT_WEB
    // Node: stderr as well, so the run's log shows these lines in place.
    fwrite(line, 1, static_cast<size_t>(n), stderr);
    fputc('\n', stderr);
#endif
}

void btlog_set_phase(int phase, uint32_t arg) {
    bool main_thread = true;
#ifdef __EMSCRIPTEN__
    main_thread = emscripten_is_main_browser_thread();
#endif
    int recorded_phase = phase;
#ifdef __EMSCRIPTEN__
    if (!main_thread) recorded_phase |= 0x10000;
#endif
    const uint32_t timestamp = now_ms();
    g_phase->code.store(recorded_phase, std::memory_order_relaxed);
    g_phase->arg.store(arg, std::memory_order_relaxed);
    g_phase->ms.store(timestamp, std::memory_order_relaxed);
    g_phase->seq.fetch_add(1, std::memory_order_release);
    if (main_thread) {
        g_main_phase->code.store(phase, std::memory_order_relaxed);
        g_main_phase->arg.store(arg, std::memory_order_relaxed);
        g_main_phase->ms.store(timestamp, std::memory_order_relaxed);
        g_main_phase->seq.fetch_add(1, std::memory_order_release);
    }
}

void* btlog_ring(void) {
    return g_ring;
}

uint32_t btlog_ring_size(void) {
    return static_cast<uint32_t>(sizeof(LogRing));
}

void* btlog_phase(void) {
    return g_phase;
}

uint32_t btlog_phase_size(void) {
    return static_cast<uint32_t>(2 * sizeof(Phase));
}