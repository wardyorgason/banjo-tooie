/* Host draw records used by renderer phase B. C99. */
#ifndef BTREND_BT_RECORD_H
#define BTREND_BT_RECORD_H

#include <stdint.h>

#include "bt_gfx.h"

#define BT_REC_MAX 8192u

typedef enum {
    BT_REC_FILL,
    BT_REC_QUAD,
    BT_REC_SCISSOR,
    BT_REC_TARGET,
    BT_REC_STATE
} BtRecKind;

typedef struct {
    uint8_t kind;
    uint8_t blend;
    int16_t pad;
    int32_t a[4];
    uint32_t tex;
    uint32_t target;
    uint32_t rgba;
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

#endif /* BTREND_BT_RECORD_H */
