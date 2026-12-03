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

typedef struct {
    s32 unk0;
    s32 unk4;
} SkyPair;

typedef struct {
    s32 unk0[2];
    s32 unk8[2];
    s32 unk10[2];
    s32 unk18[2];
    SkyPair unk20[2];
} SkyDll;

s32 map_getCurrent(void);
void func_800D5B24(void);
void *asset_load(s32);
void *func_800B27FC(void *);
s32 _dbtex_entrypoint_0(void *);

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

void gcskyDll_entrypoint_2(SkyDll *arg0, s32 map)
{
    SkyInfo *info;
    s32 i;

    info = func_80800000_gcskyDll(map);
    for (i = 0; i < 2; i++) {
        if (info->models[i].unk0 != 0) {
            func_800D5B24();
            arg0->unk18[i] = _dbtex_entrypoint_0(func_800B27FC(asset_load(info->models[i].unk0)));
        }
    }
}

int gcskyDll_entrypoint_3(void)
{
    return func_80800000_gcskyDll(map_getCurrent()) != NULL;
}
