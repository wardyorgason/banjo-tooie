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

// ------------------------------------------------------------ phase C (C5) --
//
// Renderer phase C replaces the two geo commands that load a static model's
// display list, func_800DD024 (geo command 0x03) and func_800DD1C0 (0x07)
// (projects/decomp/src/core2/1EB5E70.c:413 and :467). Each replacement writes
// one BT_REC_MESH marker (G_NOOP with 0x42 in w0, then the record ring's w1)
// in front of the original gSPDisplayList, so the frame path can draw the
// converted mesh of the asset and skip the G_DL (docs/plans/RENDERER-PHASEC.md,
// "The marker" and "The frame path"). The marker appears only when phase C is
// on (BT_PHASEC=1 in Node, --phasec on the page, read once at startup), the
// asset id behind D_8012C960 resolves, and the ring takes the record. In every
// other case the replacement writes the original one command, so those runs
// follow the code path as before.
//
// BT_REC_MESH carries a[0]=asset id, a[1]=display-list index n, a[2]=geo
// opcode, rgba=0.
static int g_phasecFlag = -1;   /* -1 = BT_PHASEC not read yet */

/* True when phase C is on for this run: BT_PHASEC="1" in Node, the argument
 * --phasec on the page. Read once: the answer is constant for the whole run. */
extern "C" int bt_phasec_enabled(void)
{
    if (g_phasecFlag < 0) {
#ifdef BT_WEB
        g_phasecFlag = btweb::has_arg("--phasec") ? 1 : 0;
#else
        const char* s = std::getenv("BT_PHASEC");
        g_phasecFlag = (s != nullptr && std::strcmp(s, "1") == 0) ? 1 : 0;
#endif
    }
    return g_phasecFlag;
}

/* Counters, all zero while phase C is off. Reported next to the pushes count
 * (main.cpp's [phaseb] line and the exit fills line). */
static std::atomic<uint64_t> g_phasecMarkers{0};   /* markers written */
static std::atomic<uint64_t> g_phasecUnresolved{0}; /* no asset id for the block */
static std::atomic<uint64_t> g_phasecPushFail{0};  /* ring refused the record */

extern "C" uint64_t bt_phasec_markers(void)
{
    return g_phasecMarkers.load();
}
extern "C" uint64_t bt_phasec_unresolved(void)
{
    return g_phasecUnresolved.load();
}
extern "C" uint64_t bt_phasec_push_fails(void)
{
    return g_phasecPushFail.load();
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

/* Phase C's game addresses. BUILD-SPECIFIC: all three are the addresses in the
 * nm-bss variant build the port recompiles (the ELF named by
 * variants-nm-bss/bt_config.h:
 * /home/ward/source/bt-bench/tmp/voices/decomp-root/projects/decomp/build/
 * us-nm/banjotooie_decompressed.elf; `nm` prints "80128d30 B D_8012B800",
 * "80129392 B D_8012BE62", "80129ea0 B D_8012C960"). The matching (us) build
 * links the same symbols at 0x8012B800 / 0x8012BE62 / 0x8012C960
 * (projects/decomp/config/symbol_addrs.us.txt), so re-check these constants
 * with nm if the port switches variants. All three are read through MEM_W /
 * MEM_H (recomp.h), which read the game's own byte order. */
static const uint32_t kD_8012B800 = 0x80128D30u;  /* asset table, 136 x 12 bytes */
static const uint32_t kD_8012BE62 = 0x80129392u;  /* s16: entries in use */
static const uint32_t kD_8012C960 = 0x80129EA0u;  /* Struct_8012C960* (the DL block) */

// ------------------------------------------------------------------ helpers --

/* The asset id behind D_8012C960, or -1 when no table entry agrees
 * (docs/plans/RENDERER-PHASEC.md, "The asset ID"): D_8012C960 is the ModelBin
 * address plus the word at ModelBin+0x0C (func_800DE498,
 * 1EB5E70.c:1197-1198), so the owning entry is the one where
 * m + MEM_W(m+0x0C) == D_8012C960. The id sits in bits 18..31 of the word at
 * entry+8 (include/core2/1EAF950.h:39-43). The same block repeats for many
 * commands in a row, so the last match is cached by block address. */
static int resolve_asset_id(uint8_t* rdram, uint32_t block)
{
    static uint32_t cachedBlock = 0;
    static int cachedId = -1;
    const int count = (int)(int16_t)MEM_H(0, kD_8012BE62);

    if (block == 0) return -1;
    if (block == cachedBlock && cachedId >= 0) return cachedId;
    for (int i = 0; i < count && i < 136; i++) {
        const uint32_t entry = kD_8012B800 + 12u * (uint32_t)i;
        const uint32_t m = (uint32_t)MEM_W(4, entry);
        if (m == 0) continue;
        if (m + (uint32_t)MEM_W(0x0C, m) == block) {
            const int id = (int)(((uint32_t)MEM_W(8, entry)) >> 18);
            cachedBlock = block;
            cachedId = id;
            return id;
        }
    }
    return -1;
}

/* One "load DL n" geo command at the current Gfx* (the N64 address in at),
 * original C: gSPDisplayList((*gfx)++, osVirtualToPhysical(&D_8012C960->dl[n]))
 * (1EB5E70.c:413, :467, :593-613). n is the s16 the command carries, opcode
 * the geo command (0x03, 0x07 or 0x11). With BT_PHASEC=1 and a resolved asset
 * id the record ring takes a BT_REC_MESH record (a[0]=id, a[1]=n, a[2]=opcode,
 * rgba=0) and the marker (8 bytes) is written in front of the original G_DL
 * (8 bytes): 16 bytes total. Otherwise - phase C off, no asset id, or the
 * ring refused - only the original G_DL is written (8 bytes), exactly as the
 * original does. Returns the next Gfx address. */
static uint32_t emit_mesh(uint8_t* rdram, uint32_t at, int32_t n, uint32_t opcode)
{
    const uint32_t block = (uint32_t)MEM_W(0, kD_8012C960);
    const uint32_t dlPhy = (block + 8u + 8u * (uint32_t)n) & 0x1FFFFFFFu;
    uint32_t push = 0;

    if (bt_phasec_enabled()) {
        const int id = resolve_asset_id(rdram, block);
        if (id < 0) {
            g_phasecUnresolved.fetch_add(1, std::memory_order_relaxed);
        } else {
            BtRecord rec;
            std::memset(&rec, 0, sizeof(rec));
            rec.kind = (uint8_t)BT_REC_MESH;
            rec.a[0] = id;
            rec.a[1] = n;
            rec.a[2] = (int32_t)opcode;
            rec.rgba = 0;
            push = bt_record_push(&rec);
            if (push != 0) {
                g_phasecMarkers.fetch_add(1, std::memory_order_relaxed);
            } else {
                g_phasecPushFail.fetch_add(1, std::memory_order_relaxed);
            }
        }
    }
    if (push != 0) {
        MEM_W(0, (gpr)(int32_t)at) = (int32_t)kMarkerW0;
        MEM_W(4, (gpr)(int32_t)at) = (int32_t)push;
        at += 8u;
    }
    MEM_W(0, (gpr)(int32_t)at) = (int32_t)kGDisplayList;
    MEM_W(4, (gpr)(int32_t)at) = (int32_t)dlPhy;
    return at + 8u;
}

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

// ------------------------------------------------- phase C geo replacements --

// C signatures (projects/decomp/src/core2/1EB5E70.c):
//   void func_800DD024(Gfx **gfx, Struct_800DD024 *arg1);   (geo command 0x03)
//   void func_800DD1C0(Gfx **gfx, Struct_800DD024 *arg1);   (geo command 0x07)
// Struct_800DD024 (1EB5E70.c:76-82) is u8 pad0[8]; s16 unk8; s16 unkA; f32
// unkC[3]: 0x03 loads dl[unk8], 0x07 loads dl[unkA].
extern "C" void func_800DD024(uint8_t* rdram, recomp_context* ctx)
{
    const uint32_t gfxSlot = (uint32_t)ctx->r4;    /* Gfx** */
    const int32_t n = (int32_t)MEM_H(8, ctx->r5);  /* arg1->unk8, sign-extended */
    uint32_t at = (uint32_t)MEM_W(0, gfxSlot);     /* *gfx */

    at = emit_mesh(rdram, at, n, 0x03u);
    MEM_W(0, gfxSlot) = (int32_t)at;               /* *gfx advanced past what we wrote */
}

extern "C" void func_800DD1C0(uint8_t* rdram, recomp_context* ctx)
{
    const uint32_t gfxSlot = (uint32_t)ctx->r4;
    const int32_t n = (int32_t)MEM_H(0x0A, ctx->r5);  /* arg1->unkA */
    uint32_t at = (uint32_t)MEM_W(0, gfxSlot);

    at = emit_mesh(rdram, at, n, 0x07u);
    MEM_W(0, gfxSlot) = (int32_t)at;
}

// extern "C" void func_800DD65C(Gfx **gfx, Struct_800DD65C *arg1);  (0x11)
//
// The skinning-style command keeps its two vertex callbacks exactly as the
// original C does (1EB5E70.c:593-613): sp38 = arg1->unkA; mtx =
// mlMtx_get_stack_pointer(); when arg1->unkE: sp2C = sp38, and when unkE & 1,
// func_8010F070(mtx, &sp2C, arg1->unkC); then D_8012CEC4(mtx, &sp38,
// arg1->unkC) when that callback is set; then the original G_DL of
// dl[arg1->unk8], here through emit_mesh. Struct_800DD65C (1EB5E70.c:103-108)
// is u8 pad0[8]; s16 unk8; s16 unkA; s16 unkC; s16 unkE.
//
// Both callbacks are recompiled game functions reached the way the game's own
// code reaches them: a direct call (declared here; the weak RecompiledFuncs
// definition links in) and, for the stored pointer, get_function(vram), which
// is how every indirect call in the recompiled code dispatches (recomp.h:451).
// The callbacks take N64 addresses of caller locals, so sp38/sp2C live in my
// own N64 frame, and their arguments go in ctx->r4..r6 like every recompiled
// call. The callbacks may clobber the caller-saved registers (they do in the
// original too); everything I still need lives in C locals first.
extern "C" void mlMtx_get_stack_pointer(uint8_t* rdram, recomp_context* ctx);
extern "C" void func_8010F070(uint8_t* rdram, recomp_context* ctx);
/* D_8012CEC4, void (*D_8012CEC4)(void *, s32 *, s32) (1EB5E70.c:101).
 * BUILD-SPECIFIC: 0x8012A404 is this address in the nm-bss variant build
 * (`nm`: "8012a404 B D_8012CEC4"; the same ELF as the constants above; in the
 * matching build it links at 0x8012CEC4). */
static const uint32_t kD_8012CEC4 = 0x8012A404u;

extern "C" void func_800DD65C(uint8_t* rdram, recomp_context* ctx)
{
    const uint32_t gfxSlot = (uint32_t)ctx->r4;
    const uint32_t cmd = (uint32_t)ctx->r5;
    const int32_t unk8 = (int32_t)MEM_H(0x08, cmd);
    const int32_t unkA = (int32_t)MEM_H(0x0A, cmd);
    const int32_t unkC = (int32_t)MEM_H(0x0C, cmd);
    const int32_t unkE = (int32_t)MEM_H(0x0E, cmd);
    uint32_t sp38, sp2C, mtx;
    uint32_t at;

    /* My own N64 frame for the callbacks' pointer arguments (sp38, sp2C in
     * the original; 4-byte aligned is all the callbacks need). */
    ctx->r29 = ADD32(ctx->r29, -0x30);
    sp38 = (uint32_t)ctx->r29 + 0x10u;
    sp2C = (uint32_t)ctx->r29 + 0x14u;
    MEM_W(0, sp38) = (int32_t)unkA;                /* sp38 = arg1->unkA */

    mlMtx_get_stack_pointer(rdram, ctx);            /* mtx = mlMtx_get_stack_pointer(); */
    mtx = (uint32_t)ctx->r2;

    if (unkE != 0) {
        MEM_W(0, sp2C) = (int32_t)unkA;             /* sp2C = sp38 */
        if ((unkE & 1) != 0) {                      /* func_8010F070(mtx, &sp2C, arg1->unkC) */
            ctx->r4 = mtx;
            ctx->r5 = sp2C;
            ctx->r6 = (gpr)(int32_t)unkC;
            func_8010F070(rdram, ctx);
        }
    }
    {
        const uint32_t cb = (uint32_t)MEM_W(0, kD_8012CEC4);
        if (cb != 0) {                              /* D_8012CEC4(mtx, &sp38, arg1->unkC) */
            ctx->r4 = mtx;
            ctx->r5 = sp38;
            ctx->r6 = (gpr)(int32_t)unkC;
            get_function((int32_t)cb)(rdram, ctx);
        }
    }
    ctx->r29 = ADD32(ctx->r29, 0x30);

    at = (uint32_t)MEM_W(0, gfxSlot);
    at = emit_mesh(rdram, at, unk8, 0x11u);
    MEM_W(0, gfxSlot) = (int32_t)at;
}
