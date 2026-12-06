#include "common.h"

typedef struct {
    s16 unk0;
    s16 pad2;
    f32 unk4;
    f32 unk8;
    s32 unkC;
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
    s32 unk30[60];
    f32 unk120[2];
    f32 unk128[2];
    f32 unk130;
    f32 unk134;
    s32 unk138[2];
} SkyDll;

s32 map_getCurrent(void);
void func_800D5B24(void);
void *asset_load(s32);
void *func_800B27FC(void *);
s32 _dbtex_entrypoint_0(void *);
void _dbtex_entrypoint_1(s32);
void func_800DBFD8(s32);
void _glidmake_entrypoint_4(s32);
void func_800B23E0(s32);
s32 func_800D70F8(s32, s32);
s32 func_800D721C(s32, s32);
s32 func_800D6CEC(s32);
void ml_vec3f_clear(f32 *);
f32 ml_vec3f_magnitude(f32 *);
f32 mlAbsF(f32);
void func_800D70D0(s32);
void func_800D71F4(s32);
s32 func_800B274C(s32);
s32 _glidmake_entrypoint_5(s32, s32);
void _idworldmake_entrypoint_0(s32, s32);
s32 func_800DBFF8(void);
s32 func_800B2840(s32);
void func_800B2198(s32, s32 *, s32 *);
s32 func_800B2400(s32, s32);
void func_800BFCD0(s32, s32);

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

void gcskyDll_entrypoint_0(SkyDll *arg0)
{
    SkyInfo *info;
    s32 i;

    info = func_80800000_gcskyDll(map_getCurrent());
    for (i = 0; i < 2; i++) {
        if (arg0->unk0[i] != 0) {
            func_800DBFD8(arg0->unk0[i]);
            arg0->unk0[i] = 0;
        }
        if (arg0->unk8[i] != 0) {
            _glidmake_entrypoint_4(arg0->unk8[i]);
            arg0->unk8[i] = 0;
        }
        if (arg0->unk18[i] != 0) {
            _dbtex_entrypoint_1(arg0->unk18[i]);
            arg0->unk18[i] = 0;
        }
        if (arg0->unk20[i].unk4 != 0) {
            func_800B23E0(arg0->unk20[i].unk4);
            arg0->unk20[i].unk4 = 0;
        }
        arg0->unk20[i].unk0 = 0;
        if (arg0->unk10[i] != 0) {
            func_800D70F8(info->models[i].unk0, 0);
            func_800D721C(info->models[i].unk0, 0);
            func_800D6CEC(info->models[i].unk0);
            arg0->unk10[i] = 0;
        }
    }
}

void gcskyDll_entrypoint_1(SkyDll *arg0)
{
    s32 i;
    f32 max[3];
    s32 j;
    SkyInfo *info;
    s32 lo[3];
    s32 hi[3];

    info = func_80800000_gcskyDll(map_getCurrent());
    ml_vec3f_clear(max);
    for (i = 0; i < 2; i++) {
        arg0->unk8[i] = 0;
        arg0->unk10[i] = 0;
        arg0->unk0[i] = 0;
        arg0->unk20[i].unk0 = 0;
        arg0->unk20[i].unk4 = 0;
        arg0->unk138[i] = 0;
        if (info->models[i].unk0 != 0) {
            arg0->unk10[i] = (s32)asset_load(info->models[i].unk0);
            if (arg0->unk18[i] == 0) {
                arg0->unk18[i] = _dbtex_entrypoint_0(func_800B27FC((void *)arg0->unk10[i]));
            }
            func_800D70D0(1);
            func_800D71F4(1);
            if (func_800B274C(arg0->unk10[i])) {
                arg0->unk8[i] = _glidmake_entrypoint_5(info->models[i].unk0, 0);
                _idworldmake_entrypoint_0(arg0->unk8[i], 3);
            }
            arg0->unk0[i] = func_800DBFF8();
            arg0->unk20[i].unk0 = func_800B2840(arg0->unk10[i]);
            func_800B2198(arg0->unk20[i].unk0, lo, hi);
            lo[0] = mlAbsF(lo[0]);
            lo[1] = mlAbsF(lo[1]);
            lo[2] = mlAbsF(lo[2]);
            hi[0] = mlAbsF(hi[0]);
            hi[1] = mlAbsF(hi[1]);
            hi[2] = mlAbsF(hi[2]);
            for (j = 0; j < 3; j++) {
                if (max[j] < lo[j]) {
                    max[j] = lo[j];
                }
                if (max[j] < hi[j]) {
                    max[j] = hi[j];
                }
            }
            arg0->unk128[i] = info->models[i].unk4;
            arg0->unk120[i] = info->models[i].unk8;
            if (info->models[i].unkC != 0) {
                func_800D5B24();
                arg0->unk20[i].unk4 = func_800B2400(arg0->unk20[i].unk0, 1);
            }
        }
    }
    for (i = 0; i < 60; i++) {
        arg0->unk30[i] = 1;
    }
    func_800BFCD0(1, 1);
    arg0->unk130 = (s32)ml_vec3f_magnitude(max) + 100;
    arg0->unk134 = 0.0f;
}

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
