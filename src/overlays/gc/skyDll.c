#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
} SkyModel;

typedef struct {
    s16 map;
    s16 pad2;
    SkyModel models[2];
} SkyInfo;

extern SkyInfo D_80800510_gcskyDll[];

s32 map_getCurrent(void);

SkyInfo *func_80800000_gcskyDll(s32 map)
{
    SkyInfo *p;

    for (p = D_80800510_gcskyDll; p->map != 0; p++) {
        if (map == p->map) {
            return p;
        }
    }
    return p;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/skyDll/gcskyDll_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/skyDll/gcskyDll_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/skyDll/gcskyDll_entrypoint_2.s")

int gcskyDll_entrypoint_3(void)
{
    return func_80800000_gcskyDll(map_getCurrent()) != NULL;
}
