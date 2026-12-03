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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_0.s")

void *asset_load(s32 a0);
void *func_800B274C(u8 *arg0);

void *glidmake_entrypoint_1(void *arg0)
{
    return func_800B274C(asset_load(*(s32 *)arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_3.s")

void glidmake_entrypoint_4(void* arg0) 
{
    heap_free(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/idmake/glidmake_entrypoint_5.s")
