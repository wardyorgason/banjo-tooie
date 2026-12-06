/*
 * btasset: the Banjo-Tooie ROM asset table and deflate. C99.
 *
 * Every ROM offset below was derived from the decomp build in
 * /home/ward/source/bt-bench/workers/gate; the trail is written down here so
 * the numbers can be checked again without repeating the search.
 *
 * 1. Table pointer. The game's asset code reads the word at D_8011B900 and
 *    treats it as a ROM byte offset (src/core2/1EAED30.c:198, e.g.
 *    "rom_read_word(D_8011B900 + arg0 * 4, &D_8012B440)"; rom_read_word adds
 *    D_B0000000 to its first argument, asm/core1/1E35920.s).
 *    build/us/banjotooie_decompressed.map puts D_8011B900 in section .core2,
 *    which the map lists as
 *        .core2  0x800815c0  0xa5170  load address 0x01e5aeb0
 *    so its ROM offset is 0x01e5aeb0 + (0x8011B900 - 0x800815c0) = 0x01EF51F0.
 *    The extracted data file agrees: asm/data/core2/1EF1590.data.s has
 *    "dlabel D_8011B900" at 1EF51F0 with ".word 0x00005188".
 * 2. Table base. That word is 0x5188, i.e. assets_ROM_START (0x5180, from the
 *    map's "assets_ROM_START = 0x5180") + 8. The two words in front of the
 *    table are 0x00003667 (entry count + 1, the terminator) and 0xFFFFFFFF.
 * 3. Data base. func_800D5D70 sets "D_8012B448 = (u32)assets_ROM_START +
 *    0xD9A4", so 0x5180 + 0xD9A4 = 0x12B24. The entry offsets are byte
 *    offsets from there (func_800D5B34 does rom_dma_read(ret, D_8012B448 +
 *    (word >> 6), size)).
 * 4. Entry count. func_800D593C returns 0x3666.
 *
 * Entry word: offset << 6 | flags << 4 | type, big-endian.
 *   - flags bit 0 set: raw deflate after a 2-byte header whose big-endian
 *     value << 4 is the allocation size (func_800D5B34: "D_8012B440.unk0_4 & 1"
 *     calls func_800E6950, which reads the high halfword of the first word
 *     and allocates (word >> 16) << 4).
 *   - flags bit 0 clear: stored as-is, no header (the plain rom_dma_read
 *     branch of func_800D5B34). There are 3 such entries.
 *   - type 10: CIC-NUS-6105 XOR-encrypted, then the same 2-byte header and
 *     deflate. func_800D5B34 sends type 10 to _gldbDll_entrypoint_0, which
 *     XORs the raw bytes with the 16-byte key func_808000E8_gldbDll builds
 *     from a CIC challenge keyed by "id - 0x955", then inflates from byte 2.
 *     All 235 type-10 entries in the retail ROM decrypt and inflate.
 */

#include "btasset.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <zlib.h>

/* ROM offsets; see the comment at the top of this file. */
#define BTA_TABLE_ROM 0x5188u    /* *(u32 *)0x01EF51F0 (D_8011B900) */
#define BTA_DATA_ROM 0x12B24u    /* assets_ROM_START + 0xD9A4 */
#define BTA_ENTRY_COUNT 0x3666   /* func_800D593C */

#define BTA_TYPE_CIC 0xAu        /* type handled by _gldbDll_entrypoint_0 */
#define BTA_CIC_ID_BASE 0x955u   /* gldbDll_entrypoint_0(id - 0x955) */
#define BTA_CIC_KEY_MOD 14u      /* func_808000E8_gldbDll: key[i % 14] */

struct BtAssetRom {
    uint8_t *rom;
    size_t size;
};

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

/*
 * CIC-NUS-6105 challenge/response, the algorithm the PIF runs when byte 0x3F
 * of PIF RAM has bit 0x02 set. Same tables and steps as the emulator
 * implementations (e.g. mupen64plus n64_cic_nus_6105).
 */
static void cic_6105(const uint8_t chl[30], uint8_t rsp[30])
{
    static const uint8_t lut0[16] = { 4, 7, 10, 7, 14, 5, 14, 1,
                                      12, 15, 8, 15, 6, 3, 6, 9 };
    static const uint8_t lut1[16] = { 4, 1, 10, 7, 14, 5, 14, 1,
                                      12, 9, 8, 5, 6, 3, 12, 9 };
    const uint8_t *lut = lut0;
    uint8_t key = 0xB;
    int i;

    for (i = 0; i < 30; i++) {
        uint8_t r = (uint8_t)((key + 5 * chl[i]) & 0xFu);
        int sgn = (r >> 3) & 1;
        int mag = (sgn ? ~r : r) & 7;
        int mod = (mag % 3 == 1) ? sgn : 1 - sgn;

        rsp[i] = r;
        key = lut[r];
        if (lut == lut1 && (r == 0x1 || r == 0x9))
            mod = 1;
        if (lut == lut1 && (r == 0xB || r == 0xE))
            mod = 0;
        lut = mod ? lut1 : lut0;
    }
}

/*
 * The 16-byte XOR key for one asset id.
 * func_80800000_gldbDll builds a 16-byte challenge: byte i (i even) holds
 * "id >> i | id << (16 - i)" truncated to 8 bits; the odd bytes are the low
 * byte of "t & 0xFF00", i.e. 0; the last two bytes are 0x00 and 0x02.
 * The PIF answers with 15 bytes (pif[0x30..0x3E]), which func_8001E170 copies
 * out, and pif[0x3F] is zeroed. func_808000E8_gldbDll XORs with key[i % 14].
 */
static void cic_key(uint32_t id, uint8_t key[16])
{
    uint8_t buf[16];
    uint8_t chl[30];
    uint8_t rsp[30];
    int i;

    memset(buf, 0, sizeof buf);
    for (i = 0; i < 14; i += 2) {
        uint32_t t = ((uint32_t)((int32_t)id >> i)) |
                     (uint32_t)(id << (16 - i));
        buf[i] = (uint8_t)t;
    }
    buf[14] = 0x00;
    buf[15] = 0x02;
    for (i = 0; i < 15; i++) {
        chl[2 * i] = (uint8_t)(buf[i] >> 4);
        chl[2 * i + 1] = (uint8_t)(buf[i] & 0xFu);
    }
    cic_6105(chl, rsp);
    for (i = 0; i < 15; i++)
        key[i] = (uint8_t)((rsp[2 * i] << 4) | rsp[2 * i + 1]);
    key[15] = 0; /* pif[0x3F], the PIF command byte, is zeroed */
}

/*
 * Raw deflate one buffer. The caller knows the output size from the entry's
 * 2-byte header (allocation size = header << 4, at least the real length).
 * 67 ROM entries have a header of 0 and a stream that decodes to nothing;
 * those succeed with *outLen 0. Returns NULL on any zlib error, including a
 * stream that does not end inside cap.
 */
static uint8_t *inflate_raw(const uint8_t *src, size_t srcLen, size_t cap,
                            size_t *outLen)
{
    z_stream s;
    uint8_t *out;
    int ret;

    *outLen = 0;
    /* zlib refuses a zero-sized output buffer, so give it one scratch byte. */
    out = (uint8_t *)malloc(cap != 0 ? cap : 1);
    if (out == NULL)
        return NULL;
    memset(&s, 0, sizeof s);
    if (inflateInit2(&s, -15) != Z_OK) {
        free(out);
        return NULL;
    }
    s.next_in = (Bytef *)src;
    s.avail_in = (uInt)srcLen;
    s.next_out = out;
    s.avail_out = (uInt)(cap != 0 ? cap : 1);
    ret = inflate(&s, Z_FINISH);
    *outLen = (size_t)s.total_out;
    inflateEnd(&s);
    if (ret != Z_STREAM_END) {
        free(out);
        *outLen = 0;
        return NULL;
    }
    return out;
}

BtAssetRom *bta_open(const char *romPath)
{
    BtAssetRom *r;
    FILE *f;
    long n;

    if (romPath == NULL)
        return NULL;
    f = fopen(romPath, "rb");
    if (f == NULL)
        return NULL;
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    n = ftell(f);
    /*
     * bta_info reads the entry word and the next word (the terminator at id
     * 0x3666), so the table spans 0x5188..0x12B24 + 4. Require that much.
     */
    if (n <= 0 || (unsigned long)n < (unsigned long)(BTA_DATA_ROM + 4)) {
        fclose(f);
        return NULL;
    }
    if (fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return NULL;
    }
    r = (BtAssetRom *)calloc(1, sizeof *r);
    if (r == NULL) {
        fclose(f);
        return NULL;
    }
    r->rom = (uint8_t *)malloc((size_t)n);
    if (r->rom == NULL || fread(r->rom, 1, (size_t)n, f) != (size_t)n) {
        free(r->rom);
        free(r);
        fclose(f);
        return NULL;
    }
    r->size = (size_t)n;
    fclose(f);
    return r;
}

void bta_close(BtAssetRom *r)
{
    if (r == NULL)
        return;
    free(r->rom);
    free(r);
}

/*
 * Added by T7 for the web page: the ROM arrives as bytes, not as a file. The
 * buffer is copied, so the caller keeps ownership of its own.
 */
BtAssetRom *bta_open_memory(const void *bytes, size_t size)
{
    BtAssetRom *r;

    if (bytes == NULL || size < (size_t)(BTA_DATA_ROM + 4))
        return NULL;
    r = (BtAssetRom *)calloc(1, sizeof *r);
    if (r == NULL)
        return NULL;
    r->rom = (uint8_t *)malloc(size);
    if (r->rom == NULL) {
        free(r);
        return NULL;
    }
    memcpy(r->rom, bytes, size);
    r->size = size;
    return r;
}

int bta_count(const BtAssetRom *r)
{
    return r != NULL ? BTA_ENTRY_COUNT : 0;
}

const uint8_t *bta_rom_bytes(const BtAssetRom *r, size_t *size)
{
    if (r == NULL) {
        if (size != NULL)
            *size = 0;
        return NULL;
    }
    if (size != NULL)
        *size = r->size;
    return r->rom;
}

int bta_info(const BtAssetRom *r, int id, int *type, int *flags,
             uint32_t *romOffset, uint32_t *compSize)
{
    uint32_t w, next;
    uint32_t off, end;

    if (r == NULL || id < 0 || id >= BTA_ENTRY_COUNT)
        return -1;
    w = be32(r->rom + BTA_TABLE_ROM + (size_t)id * 4);
    next = be32(r->rom + BTA_TABLE_ROM + (size_t)(id + 1) * 4);
    off = w >> 6;
    end = next >> 6;
    if (type != NULL)
        *type = (int)(w & 0xFu);
    if (flags != NULL)
        *flags = (int)((w >> 4) & 3u);
    if (romOffset != NULL)
        *romOffset = BTA_DATA_ROM + off;
    if (compSize != NULL)
        *compSize = end > off ? end - off : 0;
    return 0;
}

uint8_t *bta_load(const BtAssetRom *r, int id, size_t *size)
{
    int type, flags;
    uint32_t off, comp;
    const uint8_t *src;
    uint8_t *out, *dec;
    size_t len, cap;

    if (size != NULL)
        *size = 0;
    if (r == NULL)
        return NULL;
    if (bta_info(r, id, &type, &flags, &off, &comp) != 0)
        return NULL;
    if (comp == 0)
        return NULL; /* empty entry */
    if ((size_t)off + comp > r->size)
        return NULL; /* table points past the end of the file */
    src = r->rom + off;

    if (type == BTA_TYPE_CIC) {
        uint8_t key[16];
        uint32_t i;

        if (comp < 2)
            return NULL;
        dec = (uint8_t *)malloc(comp);
        if (dec == NULL)
            return NULL;
        cic_key((uint32_t)id - BTA_CIC_ID_BASE, key);
        for (i = 0; i < comp; i++)
            dec[i] = (uint8_t)(src[i] ^ key[i % BTA_CIC_KEY_MOD]);
        cap = (size_t)be16(dec) << 4;
        out = inflate_raw(dec + 2, comp - 2, cap, &len);
        free(dec);
    } else if (flags & 1) {
        if (comp < 2)
            return NULL;
        cap = (size_t)be16(src) << 4;
        out = inflate_raw(src + 2, comp - 2, cap, &len);
    } else {
        /* Stored: no header, no compression. */
        out = (uint8_t *)malloc(comp);
        if (out == NULL)
            return NULL;
        memcpy(out, src, comp);
        len = comp;
    }
    if (out == NULL)
        return NULL;
    if (size != NULL)
        *size = len;
    return out;
}
