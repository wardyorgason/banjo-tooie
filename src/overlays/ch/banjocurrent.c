#include "common.h"

/* prototypes used by this file's functions */
extern s32 func_800F4C24(s32);
extern u32 character_getActiveIndex(void);
extern s32 func_800BEB28(s32);
extern s32 func_800B2840(void*);
extern f32 time_getDelta(void);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern f32 ml_vec3f_magnitude(f32*);
extern f32 func_800136D0(f32);
extern f32 func_800137D4(f32);
extern f32 ml_cos2f();
extern s32 func_8008FF94(void);
extern void func_80090794(f32*);
extern void func_800907C0(f32*);
extern void* func_800F5E50(s32);
extern f32 func_800F5E7C(s32);
extern f32 func_800F5F7C(s32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_normalizeMagnitude(f32*);
extern void ml_vec3f_clear(f32*);
extern void ml_vec3f_subtract(f32*, f32*);
extern void ml_vec3f_cross_product(f32*, f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern void ml_vec3f_translate_scale(f32*, f32*, f32);
extern f32 func_80013A7C(f32);

void func_80800000_chbanjocurrent()
{
    func_800F4C24(character_getActiveIndex());
}

extern ActorData D_808007D0_chbanjocurrent;
ActorData* chbanjocurrent_entrypoint_0()
{
    return &D_808007D0_chbanjocurrent;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800034_chbanjocurrent.s")
#else
// NONMATCHING: register choice only ($v1/$a1 vs $t6/$t7)
void func_80800034_chbanjocurrent(u32* arg0)
{
    u32 a = arg0[1];
    u32 b = arg0[2];
    u32 c = arg0[0];

    arg0[0] = a;
    arg0[1] = b;
    arg0[2] = c;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800050_chbanjocurrent.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_808001D0_chbanjocurrent.s")

extern ActorData D_80800818_chbanjocurrent;
ActorData* chbanjocurrent_entrypoint_1()
{
    return &D_80800818_chbanjocurrent;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_80800514_chbanjocurrent.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjocurrent/func_808005F4_chbanjocurrent.s")
