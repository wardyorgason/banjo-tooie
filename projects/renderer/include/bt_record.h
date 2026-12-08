/* Host draw records used by renderer phase B. C99. */
#ifndef BTREND_BT_RECORD_H
#define BTREND_BT_RECORD_H

#include <stddef.h>
#include <stdint.h>

#include "bt_gfx.h"

#define BT_REC_MAX 8192u

typedef enum {
    BT_REC_FILL,
    BT_REC_QUAD,
    BT_REC_SCISSOR,
    BT_REC_TARGET,
    BT_REC_STATE,
    BT_REC_MESH   /* phase C: a[0]=asset id, a[1]=DL index, a[2]=geo opcode */
} BtRecKind;

typedef struct {
    uint8_t kind;
    uint8_t blend;
    int16_t pad;
    int32_t a[4];     /* x, y, w, h, or the group fields. BT_REC_FILL (DEC-112)
                       * is the exception: it holds the GBI rectangle as the
                       * FILLRECT command carries it (ulx, uly, lrx, lry, in
                       * pixels, the lower-right edge inclusive), so frame.c
                       * can hand the same words to frame_rdp_fill_raw that
                       * gDPScisFillRectangle wrote. */
    uint32_t tex;
    uint32_t target;
    uint32_t rgba;    /* for BT_REC_FILL: the raw G_SETFILLCOLOR word */
    float uv[4];
    uint32_t reserved[4];
} BtRecord;

typedef void (*BtRecordDrawHook)(const BtRecord *record);

/* Reset is for boot and tests only, never at the start of a task. */
void bt_record_reset(void);
/* Returns marker w1 (sequence in the high half, slot in the low half), or
 * zero if r is NULL. The ring overwrites its oldest slots when full. */
uint32_t bt_record_push(const BtRecord *r);
int bt_record_count(void);
uint32_t bt_record_errors(void);
uint32_t bt_record_skipped(void);
void bt_record_skip(void);
void bt_record_draw(uint32_t w1);
void bt_record_set_draw_hook(BtRecordDrawHook hook);

/* DEC-112: the record a marker names, without drawing it: 1 and a copy in
 * *out when the slot and sequence check out; 0 otherwise. It touches no
 * counters: a caller that falls through to bt_record_draw on 0 still gets the
 * one error a bad marker deserves. It also returns 0 while a draw hook is set
 * (bt_record_set_draw_hook), because then the hook owns the drawing and the
 * caller should fall through to bt_record_draw. frame.c uses it to route a
 * fill record through the frame path (frame_rdp_fill_raw), which keeps the
 * draw order with the triangles around it. */
int bt_record_peek(uint32_t w1, BtRecord *out);

/* Phase B capture save/load (DEC-111). Export writes a 4-byte host-endian
 * write position followed by every slot (record plus sequence), in ring order,
 * and returns the bytes written, or 0 if cap is too small. Import restores the
 * ring from such a buffer: 0 on success, -1 on a bad length. Export then reset
 * then import leaves the ring able to serve the exported markers. */
size_t bt_record_export(void *buf, size_t cap);
int bt_record_import(const void *buf, size_t len);

#endif /* BTREND_BT_RECORD_H */
