#include "common.h"
#include "core2/1EB3750.h"

extern s32 func_800BEB28(s32);
extern void *func_800B2720(u8 *);
extern void *func_800AAD80(u8 *);

void gcwater_entrypoint_0(void) {
    void *p;
    void *q;
    s32 flag;

    p = NULL;
    q = (void *)func_800BEB28(1);
    if (q != NULL) {
        q = func_800B2720(q);
        if (q != NULL) {
            p = func_800AAD80(q);
        }
    }
    if (p == NULL) {
        q = (void *)func_800BEB28(0);
        if (q != NULL) {
            q = func_800B2720(q);
            if (q != NULL) {
                p = func_800AAD80(q);
            }
        }
    }
    if (p != NULL) {
        flag = 1;
    } else {
        flag = 0;
    }
    flag_setValue(0x6B5, flag);
}
