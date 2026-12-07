// phaseb.cpp: renderer phase B1 - host replacements of the game's fill
// functions func_800BC474 and func_800BC5B0 (DEC-112).
//
// The originals (projects/decomp/src/core2/1E95650.c:250 and :264) write three
// GBI commands each: gSPDisplayList(OS_K0_TO_PHYSICAL(D_8011A730)),
// gDPSetFillColor(...) and gDPScisFillRectangle(...). With the phase B group
// "fills" on (BT_PHASEB under Node, --phaseb= from the page, read once at
// startup) AND the bt renderer selected (BT_RENDER=bt / --render=bt), a
// replacement instead pushes one BT_REC_FILL record into the renderer's record
// ring and writes a single marker command (opcode 0x00, w0 low byte 0x42).
// frame.c draws that record through the frame path when it decodes the marker.
// In every other case - group absent, push failed, or a renderer that is not
// bt - the replacement writes the exact original three commands, so those runs
// follow the code path as before.
//
// The strong extern "C" definitions here override the weak RECOMP_FUNC
// definitions of the recompiled game code (runtime/N64Recomp/include/recomp.h:
// 22, notes/recomp-host-calls.md section 2): no regenerated game code is
// involved, the recompiled functions are weak and these win at link time.
//
// Arguments follow the originals' C signatures, read like every other harness
// replacement (stubs.cpp): registers r4..r7 of the recomp context, and the
// stack for arguments 5 and up (notes/recomp-host-calls.md section 6.2). The
// stack offsets match asm/nonmatchings/core2/1E95650/func_800BC474.s (reads
// 0x10, 0x14, 0x18, 0x1C) and func_800BC5B0.s (reads 0x10).
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "recomp.h"
#include "btweb_render.hpp"
#ifdef BT_WEB
#include "web_io.hpp"
#endif

extern "C" {
#include "bt_record.h"
}

// ------------------------------------------------------------------ switch ---

static const char* g_phasebGroups = nullptr;   /* the comma list, read once */
static int g_phasebGroupsSet = 0;
/* DEC-112: total records pushed this run (never reset), for the run logs;
 * bt_record_count only reports ring occupancy, capped at BT_REC_MAX. */
static std::atomic<uint64_t> g_phasebPushes{0};

/* Total BT_REC_FILL pushes by the replacements (0 when the group is off). */
extern "C" uint64_t bt_phaseb_pushes(void)
{
    return g_phasebPushes.load();
}

/* DEC-112: called once from main() with BT_PHASEB (Node) or --phaseb= (page).
 * An empty or missing value means no group. */
void btweb::phaseb_set(const char* list)
{
    g_phasebGroups = (list != nullptr && list[0] != '\0') ? list : nullptr;
    g_phasebGroupsSet = 1;
}

/* True when phase B group `group` is on for this run: the group is in the
 * comma list AND the bt renderer is selected. Both are read once at startup
 * (main() stores the list before the game starts; the renderer is chosen once
 * per run), so the answer is constant for the whole run. With any other
 * renderer the replacements write the original GBI words. */
extern "C" int bt_phaseb_enabled(const char* group)
{
    const char* p;

    if (group == nullptr) {
        return 0;
    }
    if (!g_phasebGroupsSet) {
        btweb::phaseb_set(std::getenv("BT_PHASEB"));
    }
    if (g_phasebGroups == nullptr) {
        return 0;
    }
    {
        const char* render = std::getenv("BT_RENDER");
        const bool nodeBt = render != nullptr && std::strcmp(render, "bt") == 0;
#ifdef BT_WEB
        const bool webBt = btweb::render_mode() == btweb::RenderMode::Bt;
        if (!nodeBt && !webBt) {
            return 0;
        }
#else
        if (!nodeBt) {
            return 0;
        }
#endif
    }
    p = g_phasebGroups;
    while (*p != '\0') {
        const char* comma = std::strchr(p, ',');
        const size_t len = comma != nullptr ? (size_t)(comma - p) : std::strlen(p);
        if (len == std::strlen(group) && std::strncmp(p, group, len) == 0) {
            return 1;
        }
        if (comma == nullptr) {
            break;
        }
        p = comma + 1;
    }
    return 0;
}

// ---------------------------------------------------------------- constants --

// D_8011A730, the fill display list both originals call with gSPDisplayList
// (OS_K0_TO_PHYSICAL(D_8011A730)). BUILD-SPECIFIC: 0x80117270 is this address
// in the nm-bss variant build the port recompiles (the ELF:
// /home/ward/source/bt-bench/workers/webplay/projects/decomp/build/us-nm/
// banjotooie_decompressed.elf; `nm` prints "80117270 T D_8011A730"). The
// matching (us) build links the same symbol at 0x8011A730
// (projects/decomp/config/symbol_addrs.us.txt:614), so re-check this constant
// with nm if the port switches variants. OS_K0_TO_PHYSICAL drops 0x80000000,
// and the originals pass that physical word: the asm builds it as
// %hi/%lo(D_8011A730 - 0x80000000) = 0x00117270.
static const uint32_t kFillDisplayListPhy = 0x00117270u;

static const uint32_t kGDisplayList = 0xDE000000u;   /* gSPDisplayList */
static const uint32_t kGSetFillColor = 0xF7000000u;  /* gDPSetFillColor */
static const uint32_t kGFillRectangle = 0xF6000000u; /* gDPScisFillRectangle */
/* The marker command: opcode 0x00 (G_NOOP) with 0x42 in w0's low byte; w1 is
 * the marker from bt_record_push (frame.c:110 picks it out). */
static const uint32_t kMarkerW0 = 0x00000042u;

// ------------------------------------------------------------------ helpers --

// GPACK_RGBA5551(r, g, b, 1) exactly as func_800BC474 computes it
// (1E95650.c:254; asm: (r<<8)&0xF800 | (g<<3)&0x7C0 | (b>>2)&0x3E | 1).
static uint32_t pack_rgba5551(int r, int g, int b)
{
    uint32_t color = (uint32_t)((r << 8) & 0xF800) |
                     (uint32_t)((g << 3) & 0x7C0) |
                     (uint32_t)((b >> 2) & 0x3E) | 1u;
    return color & 0xFFFFu;
}

// The GBI rectangle as gDPScisFillRectangle stores it (asm truth: each edge is
// clamped at 0 first, then masked to 10 bits):
//   lrx = max(x + w - 1, 0), lry = max(y + h - 1, 0), ulx = max(x, 0),
//   uly = max(y, 0)
//   w0 = 0xF6000000 | (lrx & 0x3FF) << 14 | (lry & 0x3FF) << 2
//   w1 = (ulx & 0x3FF) << 14 | (uly & 0x3FF) << 2
static void fill_rect_words(int x, int y, int w, int h,
                            int* ulx, int* uly, int* lrx, int* lry,
                            uint32_t* w0, uint32_t* w1)
{
    int rx = x + w - 1;
    int ry = y + h - 1;

    if (rx < 0) rx = 0;
    if (ry < 0) ry = 0;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    *ulx = x & 0x3FF;
    *uly = y & 0x3FF;
    *lrx = rx & 0x3FF;
    *lry = ry & 0x3FF;
    *w0 = kGFillRectangle | ((uint32_t)*lrx << 14) | ((uint32_t)*lry << 2);
    *w1 = ((uint32_t)*ulx << 14) | ((uint32_t)*uly << 2);
}

/* One fill at the current Gfx* (the N64 address in at). push is the marker
 * from bt_record_push (0 when the ring could not take the record), fillWord
 * the G_SETFILLCOLOR word and w0/w1 the gDPScisFillRectangle words the
 * originals wrote. Writes the marker alone (one command, 8 bytes) when the
 * "fills" group is on and the push worked; otherwise the exact original three
 * commands (24 bytes). Returns the next Gfx address. */
static uint32_t emit_fill(uint8_t* rdram, uint32_t at, uint32_t push,
                          uint32_t fillWord, uint32_t w0, uint32_t w1)
{
    if (bt_phaseb_enabled("fills") && push != 0) {
        MEM_W(0, (gpr)(int32_t)at) = (int32_t)kMarkerW0;
        MEM_W(4, (gpr)(int32_t)at) = (int32_t)push;
        return at + 8u;
    }
    MEM_W(0, (gpr)(int32_t)at) = (int32_t)kGDisplayList;
    MEM_W(4, (gpr)(int32_t)at) = (int32_t)kFillDisplayListPhy;
    MEM_W(8, (gpr)(int32_t)at) = (int32_t)kGSetFillColor;
    MEM_W(12, (gpr)(int32_t)at) = (int32_t)fillWord;
    MEM_W(16, (gpr)(int32_t)at) = (int32_t)w0;
    MEM_W(20, (gpr)(int32_t)at) = (int32_t)w1;
    return at + 24u;
}

// --------------------------------------------------------- the replacements --

// C signatures (projects/decomp/src/core2/1E95650.c):
//   void func_800BC474(Gfx** arg0, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
//   void func_800BC5B0(Gfx** arg0, s32 x, s32 y, s32 w, s32 h);
extern "C" void func_800BC474(uint8_t* rdram, recomp_context* ctx)
{
    uint32_t at = (uint32_t)MEM_W(0, ctx->r4);   /* current Gfx* */
    const int x = (int)(uint32_t)ctx->r5;
    const int y = (int)(uint32_t)ctx->r6;
    const int w = (int)(uint32_t)ctx->r7;
    const int h = (int)(uint32_t)MEM_W(0x10, ctx->r29);
    const int r = (int)(uint32_t)MEM_W(0x14, ctx->r29);
    const int g = (int)(uint32_t)MEM_W(0x18, ctx->r29);
    const int b = (int)(uint32_t)MEM_W(0x1C, ctx->r29);
    const uint32_t color = pack_rgba5551(r, g, b);
    const uint32_t fillWord = (color << 16) | color;
    int ulx, uly, lrx, lry;
    uint32_t w0, w1;
    uint32_t push = 0;
    BtRecord rec;

    fill_rect_words(x, y, w, h, &ulx, &uly, &lrx, &lry, &w0, &w1);
    if (bt_phaseb_enabled("fills")) {
        std::memset(&rec, 0, sizeof(rec));
        rec.kind = (uint8_t)BT_REC_FILL;
        rec.a[0] = ulx;   /* the GBI rectangle, as the FILLRECT carries it */
        rec.a[1] = uly;
        rec.a[2] = lrx;
        rec.a[3] = lry;
        rec.rgba = fillWord;   /* the raw G_SETFILLCOLOR word */
        push = bt_record_push(&rec);
        if (push != 0) g_phasebPushes.fetch_add(1, std::memory_order_relaxed);
    }
    at = emit_fill(rdram, at, push, fillWord, w0, w1);
    MEM_W(0, ctx->r4) = (int32_t)at;   /* *arg0 advanced past what we wrote */
}

extern "C" void func_800BC5B0(uint8_t* rdram, recomp_context* ctx)
{
    uint32_t at = (uint32_t)MEM_W(0, ctx->r4);
    const int x = (int)(uint32_t)ctx->r5;
    const int y = (int)(uint32_t)ctx->r6;
    const int w = (int)(uint32_t)ctx->r7;
    const int h = (int)(uint32_t)MEM_W(0x10, ctx->r29);
    int ulx, uly, lrx, lry;
    uint32_t w0, w1;
    uint32_t push = 0;
    BtRecord rec;

    fill_rect_words(x, y, w, h, &ulx, &uly, &lrx, &lry, &w0, &w1);
    if (bt_phaseb_enabled("fills")) {
        std::memset(&rec, 0, sizeof(rec));
        rec.kind = (uint8_t)BT_REC_FILL;
        rec.a[0] = ulx;
        rec.a[1] = uly;
        rec.a[2] = lrx;
        rec.a[3] = lry;
        rec.rgba = 0xFFFCFFFCu;   /* the original gDPSetFillColor word */
        push = bt_record_push(&rec);
        if (push != 0) g_phasebPushes.fetch_add(1, std::memory_order_relaxed);
    }
    at = emit_fill(rdram, at, push, 0xFFFCFFFCu, w0, w1);
    MEM_W(0, ctx->r4) = (int32_t)at;
}