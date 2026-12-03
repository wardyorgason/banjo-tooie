#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/func_80800000_glidmake.s")
#else
// NONMATCHING: frame 8 bytes too big / spill slot 4 off
int ml_vec3f_is_zero(f32 *);

void *func_80800000_glidmake(u8 *arg0)
{
    u8 *p = arg0 + 8;

    if (ml_vec3f_is_zero((f32 *)p) != 0) {
        return NULL;
    }
    return p;
}
#endif

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 unk14;
} GlIdMake;

void glidmake_entrypoint_2(GlIdMake *arg0, s32 arg1, s16 *arg2, s16 *arg3);

void glidmake_entrypoint_0(void *arg0, s32 arg1, s16 *arg2)
{
    s16 max[3];
    s16 min[3];

    glidmake_entrypoint_2(arg0, arg1, max, min);
    arg2[0] = (max[0] + min[0]) / 2;
    arg2[1] = (max[1] + min[1]) / 2;
    arg2[2] = (max[2] + min[2]) / 2;
}

void *asset_load(s32 a0);
void *func_800B274C(u8 *arg0);

void *glidmake_entrypoint_1(void *arg0)
{
    return func_800B274C(asset_load(*(s32 *)arg0));
}

s16 *_dbid_entrypoint_2(s16 *arg0, s32 arg1);
u8 *func_800B2190(s32);
void ml_vec3s_clear(s16 *vec);
void ml_vec3s_add_3f(s16 *target, f32 *modifier);
void *func_80800000_glidmake(void *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_2.s")
#else
// NONMATCHING: vertex loop scheduled/allocated differently; frame 24 smaller
s16 *_dbid_entrypoint_2(s16 *arg0, s32 arg1);
u8 *func_800B2190(s32);
void ml_vec3s_clear(s16 *vec);
void ml_vec3s_add_3f(s16 *target, f32 *modifier);
void *func_80800000_glidmake(void *arg0);

void glidmake_entrypoint_2(GlIdMake *arg0, s32 arg1, s16 *arg2, s16 *arg3)
{
    u8 *vtx;
    u8 *p;
    u8 *end;
    u8 *q;
    u8 *min;
    u8 *max;
    s32 i;

    ml_vec3s_clear(arg2);
    ml_vec3s_clear(arg3);
    if (_dbid_entrypoint_2(func_800B274C(asset_load(arg0->unk0)), arg1) != NULL) {
        vtx = func_800B2190(arg0->unk14);
        end = vtx + 4 + *(s16 *)(vtx + 2) * 2;
        for (p = vtx + 4; p < end; p += 2) {
            q = vtx + *(s16 *)p * 16;
            min = (u8 *)arg2;
            max = (u8 *)arg3;
            for (i = 0; i < 6; i += 2) {
                if (p - 4 != vtx) {
                    *(s16 *)min = (*(s16 *)q < *(s16 *)min) ? *(s16 *)q : *(s16 *)min;
                    *(s16 *)max = (*(s16 *)q > *(s16 *)max) ? *(s16 *)q : *(s16 *)max;
                } else {
                    *(s16 *)max = *(s16 *)q;
                    *(s16 *)min = *(s16 *)q;
                }
                q += 2;
                min += 2;
                max += 2;
            }
        }
        vtx = func_80800000_glidmake(arg0);
        if (vtx != NULL) {
            ml_vec3s_add_3f(arg2, (f32 *)vtx);
            ml_vec3s_add_3f(arg3, (f32 *)vtx);
        }
    }
}
#endif

s32 glidmake_entrypoint_3(void *arg0, s32 arg1)
{
    s16 *p = _dbid_entrypoint_2(func_800B274C(asset_load(*(s32 *)arg0)), arg1);

    return (p != NULL) ? p[1] : 0;
}

void glidmake_entrypoint_4(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_5.s")
