/*
 * bt_texdump: export every model texture with its stable key. C99, native only.
 *
 *   bt_texdump <rom> <outdir>
 *
 * The textures are found from the ROM alone, with no GPU and no game: each
 * type-0 asset with magic 0xB is walked like tools/bt_view.c walks it (geo
 * layout through mb_walk, then each display list through gbi_decode), and
 * every texture load the decoder reports is exported.
 *
 * For one load the tool takes what the asset stores - the raw texel bytes the
 * load would put in TMEM, and the raw TLUT bytes for CI - keys them with
 * bt_texkey (src/texkey.c), decodes them to RGBA8 and writes
 *
 *   <outdir>/tex/<key>_<fmt><siz>_<w>x<h>.png   once per key
 *   <outdir>/manifest.json                      one row per key
 *
 * Greyscale (I/IA) textures are written grey with their alpha and no tint: the
 * combiner tints them at run time, so the replacement must stay untinted. CI
 * textures are exported once per palette, so the same indices under two
 * palettes are two keys. Mip levels are separate loads with their own keys;
 * the manifest notes the level.
 *
 * Output goes only under <outdir>. Nothing here is committed: the run writes
 * outside the repository, and .gitignore covers *.png.
 *
 * The load and the tile are read the way material.c reads them for a draw
 * (material_resolve_tile): the format, size and image address come from the
 * tile whose image address is set - the load tile, which the game configures
 * with G_SETTILE (often at siz=16b so the load fills TMEM) - while the texel
 * bounds, wrap, mask and shift come from the render tile the draw samples.
 * A load and a G_SETTILESIZE arrive in either order, so the texture is
 * exported when the second of the two appears; a load neither ever sizes is
 * counted, never guessed at.
 *
 * Guesses (labelled again in docs/texture-export.md):
 *   - GUESS: a load's bytes are its render tile's width x height at the source
 *     tile's format and size, so texelBytes = w*h*bpp, exactly as material.c
 *     sizes a texture for a draw.
 *   - GUESS: a load whose geometry was never SETTILESIZE'd has no size to
 *     export, and is counted as "no tile size" rather than guessed at.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <sys/stat.h>

#include "btasset.h"
#include "gbi_decode.h"
#include "material.h"
#include "modelbin.h"
#include "texdec.h"
#include "texdump.h"
#include "texkey.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define SYNTHETIC_RAM (1024u * 1024u)
#define MAX_DLS 4096
#define MAX_USES 16          /* uses recorded per key, then "and more" */
#define TMEM_BYTES 4096      /* the RDP holds 4 KB of texels */
#define MAX_TEXELS (1024u * 1024u)
#define OUT_BASE "/home/ward/source/bt-bench/tmp/render/texdump"

/* Reasons a load is not exported; R_* index census.reasons[]. */
enum {
    R_OK, R_NO_TILE, R_BAD_ADDR, R_UNKNOWN_FORMAT, R_OVER_TMEM,
    R_NO_TLUT, R_SHORT_READ, R_DECODE, R_WRITE, R_REASONS
};
static const char *const REASON_NAME[R_REASONS] = {
    "ok", "no-tile-size", "unresolved-segment", "unknown-format",
    "over-tmem", "missing-tlut", "short-read", "decode-failed", "png-write-failed"
};

/* ---------------------------------------------------------------- records --- */

/* One use of a key: an asset and a display-list byte offset. */
typedef struct {
    int asset;
    uint32_t dlOffset;
    int level;               /* mip template level the load followed, 0 = none */
} Use;

typedef struct {
    uint64_t key;
    int fmt, siz, w, h;
    int greyscale;
    int cms, cmt, maskS, maskT, shiftS, shiftT;
    uint64_t palKey;         /* key of the palette bytes for CI, else 0 */
    char alpha[8];           /* none | binary | full */
    Use uses[MAX_USES];
    int useCount;
    long long useTotal;
    uint64_t firstOrder;     /* when it was first exported: stable manifest order */
} Entry;

typedef struct {
    Entry *v;
    int n, cap;
    int dupMerged;
} Table;

typedef struct {
    long long loads;                       /* texture loads the walk saw */
    long long byReason[R_REASONS];
    long long models, walked, walkedFailed;
    long long texrects, setcimgs;
} Census;

/* Per display list: what the walk is doing while commands stream past. */
typedef struct {
    Table *table;
    const GbiMemory *mem;
    uint32_t dataSize, texBase;
    uint8_t pending;    /* 1 = a load has not been accounted for yet */
    int loadTile;       /* the tile the pending load wrote */
} WalkCtx;

static Census g_census;
static const char *g_outdir;
static int g_curAsset;
static int g_curMip;         /* geo 0x10 mode in force: 0 none, 1 or 2 */
static uint32_t g_curDl;     /* byte offset of the display list being run */
static long long g_order;

/* --------------------------------------------------------------- utilities --- */

static void ensure_dir(const char *path)
{
    char tmp[512];
    size_t i;

    snprintf(tmp, sizeof(tmp), "%s", path);
    for (i = 1; tmp[i] != '\0'; i++) {
        if (tmp[i] == '/') {
            tmp[i] = '\0';
            mkdir(tmp, 0755);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, 0755);
}

/* The format map, the wrap names, the RGBA8 decode and the alpha class live in
 * src/texdump.c (include/texdump.h), shared with tests/test_texdump.c. */

/* --------------------------------------------------------------- the table --- */

static Entry *table_find(Table *t, uint64_t key)
{
    int i;

    for (i = 0; i < t->n; i++) {
        if (t->v[i].key == key) {
            return &t->v[i];
        }
    }
    return NULL;
}

static Entry *table_add(Table *t, uint64_t key)
{
    Entry *e;

    if (t->n == t->cap) {
        int cap = t->cap ? t->cap * 2 : 1024;
        Entry *v = (Entry *)realloc(t->v, (size_t)cap * sizeof(Entry));
        if (!v) {
            return NULL;
        }
        t->v = v;
        t->cap = cap;
    }
    e = &t->v[t->n++];
    memset(e, 0, sizeof(*e));
    e->key = key;
    e->firstOrder = (uint64_t)g_order++;
    return e;
}

static void entry_add_use(Entry *e, int asset, uint32_t dlOffset, int level)
{
    e->useTotal++;
    if (e->useCount < MAX_USES) {
        e->uses[e->useCount].asset = asset;
        e->uses[e->useCount].dlOffset = dlOffset;
        e->uses[e->useCount].level = level;
        e->useCount++;
    }
}

/* ----------------------------------------------------------- one texture --- */

/* The tile record the decoder keeps, named: gbi_decode.h declares it inline. */
typedef struct {
    uint8_t fmt, siz, line, cms, cmt, maskS, maskT, shiftS, shiftT, palette;
    uint16_t tmem, uls, ult, lrs, lrt;
} Tile;

/* Read n bytes at an image offset (absolute in the RAM image). */
static int read_at(const GbiMemory *mem, uint32_t off, void *out, size_t n)
{
    return gbi_read_bytes(mem, mem->ramBase + off, out, n);
}

/* A segment-2 image address to an image offset: texBase + low 24 bits, as
 * material.c resolves it for the viewer, or 0 when it is unusable. */
static uint32_t resolve_offset(uint32_t addr, uint32_t texBase, uint32_t dataSize)
{
    uint32_t off;

    if (addr == 0 || (addr >> 24) != 0x02) {
        return 0;
    }
    off = texBase + (addr & 0x00FFFFFFu);
    if ((uint64_t)off + 8 > (uint64_t)dataSize) {
        return 0;
    }
    return off;
}

/* Export one (source tile, geometry tile) pairing. The split is material.c's:
 * format, size and image address from `src` (the tile whose image address is
 * set), bounds, wrap, mask and shift from `render` (the window the draw
 * samples). Returns -1 when the texture is accounted for (written, or merged
 * into an existing key), or the R_* reason it could not be. The reason is NOT
 * counted here: one load counts at most one reason. */
static int export_pair(const GbiMemory *mem, uint32_t dataSize, uint32_t texBase,
                       const GbiState *st, int src, int render, Table *t)
{
    const Tile *srcTile = (const Tile *)&st->tile[src];
    const Tile *geo = (const Tile *)&st->tile[render];
    TdFormat fmt;
    int ok, w, h;
    uint32_t off, tlutOff = 0;
    size_t texelBytes, tlutBytes = 0;
    uint8_t *srcBytes = NULL, *tlut = NULL, *rgba = NULL;
    uint64_t key = 0, palKey = 0;
    Entry *e;
    int reason = R_OK;
    size_t n;

    fmt = btd_map_format(srcTile->fmt, srcTile->siz, &ok);
    if (!ok) {
        return R_UNKNOWN_FORMAT;
    }
    /* Tile bounds are 10.2 fixed point texel coordinates. */
    w = material_texel_dim((int)geo->uls, (int)geo->lrs);
    h = material_texel_dim((int)geo->ult, (int)geo->lrt);
    if (w < 1 || h < 1) {
        return R_NO_TILE;
    }
    if ((size_t)w * (size_t)h > MAX_TEXELS) {
        return R_OVER_TMEM;
    }
    texelBytes = td_size_bytes(fmt, w, h);
    if (texelBytes == 0 || texelBytes > TMEM_BYTES) {
        return R_OVER_TMEM;
    }
    off = resolve_offset(st->texImageAddr[src], texBase, dataSize);
    if (off == 0) {
        return R_BAD_ADDR;
    }
    srcBytes = (uint8_t *)malloc(texelBytes);
    if (!srcBytes) {
        return R_SHORT_READ;
    }
    if (read_at(mem, off, srcBytes, texelBytes) != 0) {
        reason = R_SHORT_READ;
        goto out;
    }

    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int entries = (fmt == TD_CI4) ? 16 : 256;

        if (st->tlutAddr == 0) {
            reason = R_NO_TLUT;
            goto out;
        }
        tlutOff = resolve_offset(st->tlutAddr, texBase, dataSize);
        if (tlutOff == 0) {
            reason = R_BAD_ADDR;
            goto out;
        }
        tlutBytes = (size_t)(st->tlutCount > 0 ? st->tlutCount : entries) * 2u;
        if ((uint64_t)tlutOff + (uint64_t)tlutBytes > (uint64_t)dataSize) {
            reason = R_SHORT_READ;
            goto out;
        }
        tlut = (uint8_t *)malloc(tlutBytes);
        if (!tlut || read_at(mem, tlutOff, tlut, tlutBytes) != 0) {
            reason = R_SHORT_READ;
            goto out;
        }
    }

    /* Key first: a load that repeats a texture merges without decoding. DEC-107:
     * the whole computation (the palette key for CI included) is shared with the
     * renderer in src/texkey.c, so a pack the export writes is keyed exactly as
     * the renderer looks it up. */
    key = bt_texkey_compute((uint8_t)srcTile->fmt, (uint8_t)srcTile->siz,
                            (uint16_t)w, (uint16_t)h,
                            srcBytes, texelBytes, tlut, tlutBytes, &palKey);
    e = table_find(t, key);
    if (e != NULL) {
        t->dupMerged++;
        entry_add_use(e, g_curAsset, g_curDl, g_curMip);
        reason = R_OK;
        goto out;
    }

    n = (size_t)w * (size_t)h;
    rgba = (uint8_t *)malloc(n * 4u);
    if (!rgba) {
        reason = R_SHORT_READ;
        goto out;
    }
    if (btd_decode_rgba(fmt, w, h, srcBytes, texelBytes, tlut,
                        (int)((st->othermodeH >> 14) & 3) == 3, rgba) != 0) {
        reason = R_DECODE;
        goto out;
    }
    e = table_add(t, key);
    if (e == NULL) {
        reason = R_WRITE;
        goto out;
    }
    e->fmt = srcTile->fmt;
    e->siz = srcTile->siz;
    e->w = w;
    e->h = h;
    e->greyscale = (fmt == TD_I4 || fmt == TD_I8 || fmt == TD_IA4 ||
                    fmt == TD_IA8 || fmt == TD_IA16);
    e->cms = geo->cms;
    e->cmt = geo->cmt;
    e->maskS = geo->maskS;
    e->maskT = geo->maskT;
    e->shiftS = geo->shiftS;
    e->shiftT = geo->shiftT;
    e->palKey = palKey;
    btd_alpha_class(rgba, n, e->alpha, sizeof(e->alpha));
    {
        char keyStr[24], path[512];

        bt_texkey_format(key, keyStr);
        snprintf(path, sizeof(path), "%s/tex/%s_%d%d_%dx%d.png",
                 g_outdir, keyStr, srcTile->fmt, srcTile->siz, w, h);
        if (!stbi_write_png(path, w, h, 4, rgba, w * 4)) {
            reason = R_WRITE;   /* the row describes it; the PNG is missing */
        }
    }
    entry_add_use(e, g_curAsset, g_curDl, g_curMip);

out:
    free(srcBytes);
    free(tlut);
    free(rgba);
    return reason == R_OK ? -1 : reason;
}

/* Has this tile ever been G_SETTILESIZE'd? The decoder zeroes its state on
 * reset, and a SETTILESIZE at the origin still writes lrs/lrt = 3 (10.2 for
 * one texel), so lrs == 0 && lrt == 0 means only "never set". material.c makes
 * the same test in material_resolve_tile. */
static int tile_sized(const GbiState *st, int tile)
{
    if (tile < 0 || tile > 7) {
        return 0;
    }
    return st->tile[tile].lrs != 0 || st->tile[tile].lrt != 0;
}

/* Export the texture the current decoder state describes, with the two
 * pairings a load can mean, and count at most one skip reason for it:
 *
 *   A - the draw pairing: material_resolve_tile picks the render tile the draw
 *       samples and the source tile whose image address is set. This is the
 *       pairing material.c uses, and it is what a load into the mip tiles
 *       resolves to.
 *   B - the load tile's own geometry: format and address from the tile the
 *       load wrote, bounds from that same tile's SETTILESIZE. This catches a
 *       load whose image address the draw pairing does not reach.
 *
 * Returns 1 when the load is accounted for, -1 when a reason was counted, and
 * 0 when neither geometry tile has been SETTILESIZE'd yet - the size may still
 * be on its way. `loadTile` is -1 when there is no load to fall back on. */
static int export_state(WalkCtx *ctx, const GbiState *st, int loadTile)
{
    const GbiMemory *mem = ctx->mem;
    int render = 0, src = 0, fallback = 0;
    int failed = 0, reason = 0, r;

    if (material_resolve_tile(st, &render, &src, &fallback) &&
        tile_sized(st, render)) {
        r = export_pair(mem, ctx->dataSize, ctx->texBase, st, src, render,
                        ctx->table);
        if (r < 0) {
            return 1;
        }
        failed = 1;
        reason = r;
    }
    if (loadTile >= 0 && loadTile < 8 && tile_sized(st, loadTile)) {
        r = export_pair(mem, ctx->dataSize, ctx->texBase, st, loadTile, loadTile,
                        ctx->table);
        if (r < 0) {
            return 1;
        }
        if (!failed) {
            failed = 1;
            reason = r;
        }
    }
    if (failed) {
        g_census.byReason[reason]++;
        return -1;
    }
    return 0;
}

/* ---------------------------------------------------------------- walking --- */

/* The texture a load brings in. The game issues the load and its size as
 * independent commands, in either order, so the export waits for the second
 * of the two:
 *
 *   0xF3 G_LOADBLOCK, 0xF4 G_LOADTILE - the texels are put in TMEM;
 *        export now if the render tile already carries its SETTILESIZE.
 *   0xF2 G_SETTILESIZE - a tile's bounds; export a waiting load now.
 *   0xFD G_SETTIMG, 0xF5 G_SETTILE, 0xF0 G_LOADTLUT - the source address,
 *        the source tile's format, the palette; likewise, while a load waits.
 *
 * The callback runs after the decoder applied the command, so the state holds
 * everything needed. A load neither geometry tile ever sizes is counted as
 * "no-tile-size" at the next load or at the end of the display list - never
 * guessed at, and counted once. */
static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    WalkCtx *ctx = (WalkCtx *)user;
    int tile, r;

    if (opcode == 0xF3 || opcode == 0xF4) {
        tile = (int)((w1 >> 24) & 7);
        g_census.loads++;
        if (ctx->pending) {
            /* The previous load never received a size: not exported. */
            g_census.byReason[R_NO_TILE]++;
            ctx->pending = 0;
        }
        ctx->pending = 1;
        ctx->loadTile = tile;
        r = export_state(ctx, st, tile);
        if (r != 0) {
            ctx->pending = 0;   /* exported, merged, or the reason counted */
        }
    } else if (opcode == 0xF2 && ctx->pending) {
        r = export_state(ctx, st, ctx->loadTile);
        if (r != 0) {
            ctx->pending = 0;
        }
    } else if ((opcode == 0xFD || opcode == 0xF5 || opcode == 0xF0) &&
               ctx->pending) {
        r = export_state(ctx, st, ctx->loadTile);
        if (r != 0) {
            ctx->pending = 0;
        }
    } else if (opcode == 0xE4 || opcode == 0xE5) {
        g_census.texrects++;        /* G_TEXRECT: drawn without a texture load */
    } else if (opcode == 0xFF) {
        g_census.setcimgs++;        /* G_SETCIMG: a frame-buffer texture */
    }
    (void)w0;
}

/* Geo layout callbacks: which display lists the walk reaches, and the geo 0x10
 * mip-template mode in force (see bt_view.c's on_dl/on_mip). */
typedef struct {
    int indices[MAX_DLS];
    int mipMode[MAX_DLS];
    int curMip;
    int count;
    int overflow;
} DlList;

static void on_dl(void *user, int index)
{
    DlList *l = (DlList *)user;

    if (l->count >= MAX_DLS) {
        l->overflow = 1;
        return;
    }
    l->indices[l->count] = index;
    l->mipMode[l->count] = l->curMip;
    l->count++;
}

static void on_mip(void *user, int mode)
{
    DlList *l = (DlList *)user;

    if (mode == 1 || mode == 2) {
        l->curMip = mode;
    }
}

/* The same seed bt_view runs before every display list: the game sets the
 * model's RDP state before it walks a model, so the model lists never set it.
 * Copied from tools/bt_view.c (see the comment there for the source lines).
 * 0x0C192078 is Z_CMP|Z_UPD|ALPHA_CVG_SEL without CVG_X_ALPHA, which is not a
 * cut-out mode (DEC-118). */
#define SEED_OM_L 0x0C192078u

static void put_be32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)v;
}

static void seed_defaults(uint8_t *ram, size_t at, GbiDecoder *dec,
                          const GbiMemory *mem)
{
    put_be32(ram + at + 0, 0xFA000000u);   /* G_SETPRIMCOLOR */
    put_be32(ram + at + 4, 0xFFFFFFFFu);
    put_be32(ram + at + 8, 0xFB000000u);   /* G_SETENVCOLOR */
    put_be32(ram + at + 12, 0xFFFFFFFFu);
    put_be32(ram + at + 16, 0xF9000000u);  /* G_SETBLENDCOLOR */
    put_be32(ram + at + 20, 0x00000080u);
    put_be32(ram + at + 24, 0xE300010Au);  /* G_SETOTHERMODE_H: 2-cycle */
    put_be32(ram + at + 28, 0x00100000u);
    put_be32(ram + at + 32, 0xE200001Cu);  /* G_SETOTHERMODE_L: 29-bit render mode */
    put_be32(ram + at + 36, SEED_OM_L);
    put_be32(ram + at + 40, 0xDF000000u);  /* G_ENDDL */
    put_be32(ram + at + 44, 0x00000000u);
    (void)gbi_run(dec, mem, (uint32_t)at, NULL);
}

/* The game's mip-setup templates (func_800DCEC8), as bt_view.c runs them: the
 * model's ModelBin+0x0A flag picks one, and geo command 0x10 selects its
 * variant. Copied from tools/bt_view.c; the ROM base there is labelled a
 * guess. GUESS: MIP_ROM_BASE (bt_view.c:693). */
#define MIP_ROM_BASE 0x7E226710u
#define MIP_TEMPLATE_FLAG2 0x80122DF0u
#define MIP_TEMPLATE_FLAG80 0x80122EB0u
#define MIP_TEMPLATE_FLAG100 0x80122F70u
#define MIP_DL_CYCLE1 0x68u

static int run_mip_template(uint8_t *ram, size_t at, size_t ramSize,
                            const uint8_t *src, size_t srcSize,
                            uint32_t templateAddr, int mode,
                            GbiDecoder *dec, const GbiMemory *mem)
{
    uint32_t start = templateAddr + (mode == 1 ? MIP_DL_CYCLE1 : 0u);
    uint32_t romOff;
    size_t n = 0;

    if (src == NULL || start < MIP_ROM_BASE) {
        return -1;
    }
    romOff = start - MIP_ROM_BASE;
    while (romOff + n + 8 <= srcSize) {
        if (src[romOff + n] == 0xDF) {
            n += 8;
            break;
        }
        n += 8;
    }
    if (n == 0 || n > 0x400 || at + n + 8 > ramSize) {
        return -1;
    }
    memcpy(ram + at, src + romOff, n);
    /* No callbacks: the template configures tiles, it draws nothing, and the
     * census counts only what the model's own display lists do. */
    return gbi_run(dec, mem, (uint32_t)at, NULL) < 0 ? -1 : 0;
}

/* Walk one model: geo layout for the display lists, then each list decoded
 * with the state the game would have. Returns 0 when the walk ran. */
static int walk_model(const MbModel *m, Table *table, char *err, size_t errlen)
{
    GbiDecoder *dec = NULL;
    GbiCallbacks cb;
    GbiMemory mem;
    MbVisitor vis;
    WalkCtx ctx;
    DlList *dls = NULL;
    uint8_t *ram = NULL;
    int i;
    int rc = -1;

    dls = (DlList *)calloc(1, sizeof(DlList));
    ram = (uint8_t *)calloc(1, m->size + SYNTHETIC_RAM);
    dec = gbi_create();
    if (!dls || !ram || !dec) {
        snprintf(err, errlen, "out of memory");
        goto done;
    }
    memcpy(ram, m->asset, m->size);
    {
        size_t pos;
        for (pos = m->size; pos + 8 <= m->size + SYNTHETIC_RAM; pos += 8) {
            ram[pos] = 0xDF;
        }
    }
    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramSize = (uint32_t)(m->size + SYNTHETIC_RAM);
    mem.segment[1] = m->vtx + 0x18;
    mem.segment[2] = m->texBase;
    mem.segment[3] = (uint32_t)m->size;
    mem.segment[6] = (uint32_t)m->size;
    mem.segment[7] = (uint32_t)m->size;

    memset(&vis, 0, sizeof(vis));
    vis.user = dls;
    vis.dl = on_dl;
    vis.mip = on_mip;
    if (mb_walk(m, &vis, NULL, err, errlen) != 0) {
        goto done;
    }
    if (dls->overflow) {
        snprintf(err, errlen, "more than %d display lists", MAX_DLS);
        goto done;
    }

    memset(&cb, 0, sizeof(cb));
    memset(&ctx, 0, sizeof(ctx));
    ctx.table = table;
    ctx.mem = &mem;
    ctx.dataSize = (uint32_t)m->size;
    ctx.texBase = m->texBase;
    cb.user = &ctx;
    cb.command = on_command;
    {
        size_t seedAt = m->size + SYNTHETIC_RAM - 64;
        size_t mipAt = seedAt - 0x400;
        uint32_t mipAddr = 0;

        if (m->flags & 0x2) {
            mipAddr = MIP_TEMPLATE_FLAG2;
        } else if (m->flags & 0x80) {
            mipAddr = MIP_TEMPLATE_FLAG80;
        } else if (m->flags & 0x100) {
            mipAddr = MIP_TEMPLATE_FLAG100;
        }
        for (i = 0; i < dls->count; i++) {
            uint32_t start = mb_dl_offset(m, dls->indices[i]);

            if (start == 0) {
                snprintf(err, errlen, "display-list index %d outside the block",
                         dls->indices[i]);
                goto done;
            }
            gbi_reset(dec);
            seed_defaults(ram, seedAt, dec, &mem);
            if (mipAddr != 0) {
                int mode = dls->mipMode[i] != 0 ? dls->mipMode[i] : 2;
                if (run_mip_template(ram, mipAt, m->size + SYNTHETIC_RAM,
                                     m->romImage, m->romSize, mipAddr,
                                     mode, dec, &mem) != 0) {
                    snprintf(err, errlen, "mip template failed for list %d",
                             dls->indices[i]);
                    goto done;
                }
            }
            g_curDl = start;
            g_curMip = dls->mipMode[i];
            if (gbi_run(dec, &mem, start, &cb) < 0) {
                snprintf(err, errlen, "display-list index %d failed to decode",
                         dls->indices[i]);
                goto done;
            }
            if (ctx.pending) {
                /* A load this list never sized: no size to export, no guess. */
                g_census.byReason[R_NO_TILE]++;
                ctx.pending = 0;
            }
        }
    }
    rc = 0;
done:
    if (dec) gbi_destroy(dec);
    free(ram);
    free(dls);
    return rc;
}

/* ---------------------------------------------------------------- manifest --- */

/* One row per key, in first-export order (the walk order), so two runs write
 * the same bytes. JSON: the columns the upscaler needs, then every use. */
static int write_manifest(const Table *t, const char *outdir)
{
    char path[512];
    FILE *f;
    int i, j;

    snprintf(path, sizeof(path), "%s/manifest.json", outdir);
    f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "bt_texdump: cannot write %s\n", path);
        return -1;
    }
    fprintf(f, "{\n \"textures\": [\n");
    for (i = 0; i < t->n; i++) {
        const Entry *e = &t->v[i];
        char keyStr[24];

        bt_texkey_format(e->key, keyStr);
        fprintf(f, "  {\"key\":\"%s\",\"fmt\":%d,\"siz\":%d,\"w\":%d,\"h\":%d,",
                keyStr, e->fmt, e->siz, e->w, e->h);
        if (e->palKey != 0) {
            char palStr[24];
            bt_texkey_format(e->palKey, palStr);
            fprintf(f, "\"palette\":\"%s\",", palStr);
        } else {
            fprintf(f, "\"palette\":null,");
        }
        fprintf(f, "\"greyscale\":%s,", e->greyscale ? "true" : "false");
        fprintf(f, "\"wrapS\":\"%s\",\"wrapT\":\"%s\",",
                btd_wrap_name(e->cms), btd_wrap_name(e->cmt));
        fprintf(f, "\"maskS\":%d,\"maskT\":%d,\"shiftS\":%d,\"shiftT\":%d,",
                e->maskS, e->maskT, e->shiftS, e->shiftT);
        fprintf(f, "\"alpha\":\"%s\",", e->alpha);
        fprintf(f, "\"file\":\"tex/%s_%d%d_%dx%d.png\",",
                keyStr, e->fmt, e->siz, e->w, e->h);
        fprintf(f, "\"uses\":[");
        for (j = 0; j < e->useCount; j++) {
            fprintf(f, "%s{\"asset\":%d,\"dl\":\"0x%08x\",\"level\":%d}",
                    j ? "," : "", e->uses[j].asset, e->uses[j].dlOffset,
                    e->uses[j].level);
        }
        fprintf(f, "],\"useCount\":%lld}%s\n",
                e->useTotal, (i + 1 < t->n) ? "," : "");
    }
    fprintf(f, " ]\n}\n");
    if (fclose(f) != 0) {
        fprintf(stderr, "bt_texdump: failed writing %s\n", path);
        return -1;
    }
    printf("bt_texdump: wrote %s (%d textures)\n", path, t->n);
    return 0;
}

static void print_census(const Table *t)
{
    long long ciPairs = 0, palettes = 0;
    long long skipped = 0;
    int i, j;

    for (i = 0; i < t->n; i++) {
        if (t->v[i].palKey != 0) {
            ciPairs++;
            for (j = 0; j < i; j++) {
                if (t->v[j].palKey == t->v[i].palKey) {
                    break;
                }
            }
            if (j == i) {
                palettes++;
            }
        }
    }
    for (i = 1; i < R_REASONS; i++) {
        skipped += g_census.byReason[i];
    }
    printf("bt_texdump: models=%lld walked=%lld walk-failed=%lld "
           "loads=%lld exported=%lld duplicates-merged=%lld "
           "ci-pairs=%lld ci-palettes=%lld "
           "texrects=%lld setcimgs=%lld skipped=%lld\n",
           g_census.models, g_census.walked, g_census.walkedFailed,
           g_census.loads, (long long)t->n, (long long)t->dupMerged,
           ciPairs, palettes,
           g_census.texrects, g_census.setcimgs, skipped);
    printf("bt_texdump: skipped by reason:");
    for (i = 1; i < R_REASONS; i++) {
        printf(" %s=%lld", REASON_NAME[i], g_census.byReason[i]);
    }
    printf("\n");
}

/* ------------------------------------------------------------------ driver --- */

int main(int argc, char **argv)
{
    BtAssetRom *rom;
    Table table;
    const char *romPath, *outdir;
    char texdir[512];
    int total, id;
    int rc = 0;

    memset(&g_census, 0, sizeof(g_census));
    memset(&table, 0, sizeof(table));
    if (argc != 3) {
        fprintf(stderr, "usage: bt_texdump <rom> <outdir>\n");
        return 2;
    }
    romPath = argv[1];
    outdir = argv[2];
    if (strncmp(outdir, OUT_BASE, strlen(OUT_BASE)) != 0) {
        fprintf(stderr, "bt_texdump: outdir must be under %s\n", OUT_BASE);
        return 2;
    }
    rom = bta_open(romPath);
    if (!rom) {
        fprintf(stderr, "bt_texdump: cannot open ROM %s\n", romPath);
        return 2;
    }
    g_outdir = outdir;
    ensure_dir(outdir);
    snprintf(texdir, sizeof(texdir), "%s/tex", outdir);
    ensure_dir(texdir);

    total = bta_count(rom);
    for (id = 0; id < total; id++) {
        int type = -1;
        uint32_t comp = 0;
        uint8_t *asset = NULL;
        size_t size = 0;
        MbModel model;
        char err[200];

        if (bta_info(rom, id, &type, NULL, NULL, &comp) != 0) {
            continue;
        }
        if (type != 0 || comp == 0) {
            continue;
        }
        g_census.models++;
        asset = bta_load(rom, id, &size);
        if (asset == NULL) {
            continue;
        }
        err[0] = '\0';
        if (mb_parse(asset, size, &model, err, sizeof(err)) != 0) {
            g_census.walkedFailed++;
            free(asset);
            continue;
        }
        model.romImage = bta_rom_bytes(rom, &model.romSize);
        g_curAsset = id;
        if (walk_model(&model, &table, err, sizeof(err)) != 0) {
            g_census.walkedFailed++;
        } else {
            g_census.walked++;
        }
        free(asset);
    }

    if (write_manifest(&table, outdir) != 0) {
        rc = 1;
    }
    print_census(&table);
    bta_close(rom);
    free(table.v);
    return rc;
}