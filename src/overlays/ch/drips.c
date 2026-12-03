#include "common.h"

/* ---- prototypes needed by this unit ---- */
void func_800C4140(u32, f32*, u32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
void _fxripple_entrypoint_0(s32, f32*);
u32* func_80100074(Actor*, u32, u32);
void* actor_getAdditionalMem(Actor*, u32);
s32 func_800B53A4(s32);
void func_800BA544(s32, s32);
void func_800BA4D0(s32, s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32[]);
void func_800BA22C(s32, s32);
void func_800BA6B0(s32, s16, s16, s16, s16, s16, s16);
void func_800FFA88(Unk80132ED0*);
s32 func_800CC5F4(s32);
void* func_800CC63C(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 _subaddie3d_entrypoint_0(f32*, f32, f32, f32*);
s32 _subaddie3d_entrypoint_1(f32*, f32, f32, f32*);

extern ActorData D_80800610_chdrips;
extern s32 D_80800658_chdrips;
extern s32 D_80800698_chdrips;
extern void _chdrips_entrypoint_1(s32, f32*);
extern void _chdrips_entrypoint_2(s32, f32*);

ActorData* chdrips_entrypoint_0()
{
    return &D_80800610_chdrips;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/drips/chdrips_entrypoint_1.s")
#else
// NONMATCHING: register allocation (missing move t7,a0; sll t8 vs t7 after ctc1) and float literals in .rodata vs R_ labels
void chdrips_entrypoint_1(s32 arg0, f32* arg1)
{
    func_800C4140((((u16)(rand_fBounded(1.0f, 1.4f) * 1023.0f)) << 21) + 0xBBD53, arg1, 0x5DC012C);
    _fxripple_entrypoint_0(0, arg1);
}
#endif
void chdrips_entrypoint_2(s32 arg0, f32* arg1)
{
    s32 obj;

    obj = func_800B53A4(5);
    func_800BA6B0(obj, -0x32, 0, -0x32, 0x32, 0, 0x32);
    func_800BA4D0(obj, (s16)(s32)arg1[1]);
    func_800BABB8(obj, arg1, 0, 1.0f, &D_80800658_chdrips);
    func_800C4140((((u16)(rand_fBounded(1.0f, 1.4f) * 1023.0f)) << 21) + 0xBBD52, arg1, 0x5DC012C);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/drips/func_80800260_chdrips.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/drips/func_80800394_chdrips.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/drips/func_808005CC_chdrips.s")
