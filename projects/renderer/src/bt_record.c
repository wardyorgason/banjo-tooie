/* Host draw record ring and G_NOOP marker dispatch. C99. */
#include "bt_record.h"

#include <string.h>

#if defined(__GNUC__) || defined(__clang__)
#define BT_LOAD_ACQUIRE(p) __atomic_load_n((p), __ATOMIC_ACQUIRE)
#define BT_STORE_RELEASE(p, v) __atomic_store_n((p), (v), __ATOMIC_RELEASE)
#define BT_FETCH_ADD(p, v) __atomic_fetch_add((p), (v), __ATOMIC_RELAXED)
#else
#error "bt_record requires compiler atomic builtins"
#endif

#define BT_REC_SEQ_MASK 0xffffu

typedef struct {
    BtRecord record;
    uint32_t sequence;
} BtRecordSlot;

static BtRecordSlot g_slots[BT_REC_MAX];
static uint32_t g_writePosition;
static uint32_t g_errorCount;
static uint32_t g_skippedCount;
static BtRecordDrawHook g_drawHook;

typedef char BtRecordMustBe64Bytes[(sizeof(BtRecord) == 64) ? 1 : -1];

void bt_record_reset(void)
{
    memset(g_slots, 0, sizeof(g_slots));
    __atomic_store_n(&g_writePosition, 0u, __ATOMIC_RELAXED);
    __atomic_store_n(&g_errorCount, 0u, __ATOMIC_RELAXED);
    __atomic_store_n(&g_skippedCount, 0u, __ATOMIC_RELAXED);
    g_drawHook = NULL;
}

uint32_t bt_record_push(const BtRecord *r)
{
    uint32_t position, slot, sequence;
    BtRecordSlot *entry;
    if (!r) return 0;

    position = __atomic_load_n(&g_writePosition, __ATOMIC_RELAXED);
    slot = position % BT_REC_MAX + 1u;
    sequence = position + 1u;
    entry = &g_slots[slot - 1u];
    memcpy(&entry->record, r, sizeof(*r));
    __atomic_store_n(&entry->sequence, sequence, __ATOMIC_RELEASE);
    BT_STORE_RELEASE(&g_writePosition, position + 1u);
    return ((sequence & BT_REC_SEQ_MASK) << 16) | slot;
}

int bt_record_count(void)
{
    uint32_t position = BT_LOAD_ACQUIRE(&g_writePosition);
    return (int)(position < BT_REC_MAX ? position : BT_REC_MAX);
}

uint32_t bt_record_errors(void)
{
    return __atomic_load_n(&g_errorCount, __ATOMIC_RELAXED);
}

uint32_t bt_record_skipped(void)
{
    return __atomic_load_n(&g_skippedCount, __ATOMIC_RELAXED);
}

void bt_record_skip(void)
{
    BT_FETCH_ADD(&g_skippedCount, 1u);
}

void bt_record_set_draw_hook(BtRecordDrawHook hook)
{
    g_drawHook = hook;
}

/* DEC-111: the phase B marker ring is per-process, so a capture saved by one
 * process (the port harness) and replayed by another (bt_replay) must carry the
 * ring with it. The export is a raw host-endian snapshot: 4-byte write position
 * followed by every slot, written slot by slot so the struct layout on either
 * side never has to match. */
size_t bt_record_export(void *buf, size_t cap)
{
    uint8_t *p = (uint8_t *)buf;
    uint32_t position = BT_LOAD_ACQUIRE(&g_writePosition);
    unsigned i;

    if (cap < 4u + (size_t)BT_REC_MAX * sizeof(BtRecordSlot))
        return 0;

    p[0] = (uint8_t)(position >> 24);
    p[1] = (uint8_t)(position >> 16);
    p[2] = (uint8_t)(position >> 8);
    p[3] = (uint8_t)position;
    p += 4;
    for (i = 0; i < BT_REC_MAX; i++) {
        const BtRecordSlot *slot = &g_slots[i];
        uint32_t sequence = __atomic_load_n(&slot->sequence, __ATOMIC_ACQUIRE);
        size_t j;

        for (j = 0; j < sizeof(BtRecord); j++)
            p[j] = ((const uint8_t *)&slot->record)[j];
        p += sizeof(BtRecord);
        p[0] = (uint8_t)(sequence >> 24);
        p[1] = (uint8_t)(sequence >> 16);
        p[2] = (uint8_t)(sequence >> 8);
        p[3] = (uint8_t)sequence;
        p += 4;
    }
    return 4u + (size_t)BT_REC_MAX * sizeof(BtRecordSlot);
}

int bt_record_import(const void *buf, size_t len)
{
    const uint8_t *p = (const uint8_t *)buf;
    uint32_t position;
    unsigned i;

    if (!p || len != 4u + (size_t)BT_REC_MAX * sizeof(BtRecordSlot))
        return -1;

    position = ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
               ((uint32_t)p[2] << 8) | (uint32_t)p[3];
    p += 4;
    for (i = 0; i < BT_REC_MAX; i++) {
        BtRecordSlot *slot = &g_slots[i];
        uint32_t sequence;
        size_t j;

        for (j = 0; j < sizeof(BtRecord); j++)
            ((uint8_t *)&slot->record)[j] = p[j];
        p += sizeof(BtRecord);
        sequence = ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
                   ((uint32_t)p[2] << 8) | (uint32_t)p[3];
        p += 4;
        __atomic_store_n(&slot->sequence, sequence, __ATOMIC_RELEASE);
    }
    BT_STORE_RELEASE(&g_writePosition, position);
    return 0;
}

/* DEC-112: the slot/sequence check, shared by bt_record_peek and
 * bt_record_draw. Returns the record, or NULL; the caller counts the error. */
static const BtRecord *lookup(uint32_t w1)
{
    uint32_t slot = w1 & 0xffffu;
    uint32_t markerSequence = (w1 >> 16) & BT_REC_SEQ_MASK;
    uint32_t position = BT_LOAD_ACQUIRE(&g_writePosition);
    uint32_t sequence;

    if (slot == 0u || slot > BT_REC_MAX || position == 0u) {
        return NULL;
    }
    sequence = __atomic_load_n(&g_slots[slot - 1u].sequence, __ATOMIC_ACQUIRE);
    if (sequence == 0u || sequence > position ||
        position - sequence >= BT_REC_MAX ||
        (sequence & BT_REC_SEQ_MASK) != markerSequence) {
        return NULL;
    }
    return &g_slots[slot - 1u].record;
}

int bt_record_peek(uint32_t w1, BtRecord *out)
{
    const BtRecord *r;

    /* While a draw hook is set (tests), the hook owns the drawing: return 0
     * so a frame.c caller falls through to bt_record_draw, exactly as before
     * DEC-112. */
    if (g_drawHook) {
        return 0;
    }
    r = lookup(w1);
    if (!r || !out) {
        return 0;
    }
    memcpy(out, r, sizeof(*out));
    return 1;
}

void bt_record_draw(uint32_t w1)
{
    const BtRecord *r = lookup(w1);

    if (!r) {
        BT_FETCH_ADD(&g_errorCount, 1u);
        return;
    }
    if (g_drawHook) {
        g_drawHook(r);
        return;
    }
    switch ((BtRecKind)r->kind) {
    case BT_REC_FILL: {
        /* a[] holds the GBI rectangle (ulx, uly, lrx, lry), DEC-112; the
         * backend draws x, y, w, h. frame.c routes fill markers itself (the
         * frame path, with the flush), so this branch only serves callers that
         * draw a fill record directly. */
        uint8_t rgba[4] = { (uint8_t)(r->rgba >> 24), (uint8_t)(r->rgba >> 16),
                            (uint8_t)(r->rgba >> 8), (uint8_t)r->rgba };
        int w = r->a[2] - r->a[0] + 1;
        int h = r->a[3] - r->a[1] + 1;
        if (w < 0) w = 0;
        if (h < 0) h = 0;
        bt_draw_fill(r->a[0], r->a[1], w, h, rgba);
        break;
    }
    case BT_REC_QUAD: {
        uint8_t rgba[4] = { (uint8_t)(r->rgba >> 24), (uint8_t)(r->rgba >> 16),
                            (uint8_t)(r->rgba >> 8), (uint8_t)r->rgba };
        bt_draw_material_quad((BtMaterial){ r->tex }, (float)r->a[0], (float)r->a[1],
                              (float)r->a[2], (float)r->a[3], r->uv[0], r->uv[1],
                              r->uv[2], r->uv[3], rgba);
        break;
    }
    case BT_REC_SCISSOR:
        bt_scissor(r->a[0], r->a[1], r->a[2], r->a[3]);
        break;
    case BT_REC_TARGET:
        bt_target_bind((BtTarget){ r->target });
        break;
    case BT_REC_STATE:
        /* State records are defined by the later frame-setup step. */
        break;
    default:
        BT_FETCH_ADD(&g_errorCount, 1u);
        break;
    }
}
