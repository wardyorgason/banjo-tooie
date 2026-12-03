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

void glidmake_entrypoint_2(void *arg0, s32 arg1, s16 *arg2, s16 *arg3);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_2.s")

s16 *_dbid_entrypoint_2(s16 *arg0, s32 arg1);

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
