#include "common.h"

extern int func_800DB9B0(void);
extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void flag_setValue(s32, s32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _glcutDll_entrypoint_20(void);
extern void _subaddielink_entrypoint_0(s32*);
extern void func_80800000_chcanarymarycage(Actor*, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800000_chcanarymarycage.s")

extern void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern void func_8008FB10(f32*, f32, f32, f32);
extern void func_8008FAC8(f32*, f32, f32, f32);
extern void func_80800000_chcanarymarycage(Actor*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_8080018C_chcanarymarycage.s")
#else
// NONMATCHING: frame size only (8 bytes too big); instruction stream identical
void func_8080018C_chcanarymarycage(Actor* arg0)
{
    u32 state;
    f32* sp18;

    state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
    switch (state)
    {
    case 1:
        sp18 = (f32*)((u8*)arg0 + 0x18);
        ml_vec3f_getVecFromYaw(sp18, arg0->rotation[1] + 180.0f, 60.0f);
        ml_vec3f_add(sp18, arg0->position);
        func_8008FB10(sp18, 440.0f, 0.0f, 280.0f);
        ml_vec3f_getVecFromYaw(sp18, arg0->rotation[1], 145.0f);
        ml_vec3f_add(sp18, arg0->position);
        *(f32*)&arg0->actorData[1] += 150.0f;
        func_8008FAC8(sp18, 150.0f, 300.0f, 50.0f);
        break;
    case 2:
        func_80800000_chcanarymarycage(arg0, 3);
        break;
    case 4:
        break;
    }
}
#endif

void func_80800284_chcanarymarycage(Actor* arg0)
{
    void* sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(0x66) != 0 || _glcutDll_entrypoint_20() != 0)
    {
        func_80800000_chcanarymarycage(arg0, 4);
    }
    _subaddielink_entrypoint_0(sp1C);
}

void func_808002E0_chcanarymarycage(u8 arg0)
{
    if (func_800DB9B0() == 0 && flag_getValue(1) != 0 && flag_getValue(0x507) == 0)
    {
        flag_setValueTrue(0x66);
        flag_setValueTrue(0x507);
    }
}

extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern void _chexploder_entrypoint_4(Actor*, s32*, s32);
extern s32 D_80800628_chcanarymarycage;
extern s32 D_80800668_chcanarymarycage;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800338_chcanarymarycage.s")
#else
// NONMATCHING: frame size and spill-slot offsets only (8 bytes too big)
void func_80800338_chcanarymarycage(Actor* arg0, s32** arg1)
{
    f32* dst;

    dst = (f32*)arg0->actorData;
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800668_chcanarymarycage);
    ml_vec3f_getVecFromYaw(dst, arg0->rotation[1] - 100.0f, 300.0f);
    *(f32*)&arg0->actorData[1] = 180.0f;
    ml_vec3f_add(dst, arg0->position);
    func_800BBCB8(dst, NULL, 1.0f, 0xA, &D_80800628_chcanarymarycage);
    _chexploder_entrypoint_4(arg0, (s32*)((u8*)*arg1 + 4), 0x44);
    arg0->unk64_16 = 1;
    flag_setValueTrue(1);
    func_80800000_chcanarymarycage(arg0, 2);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800410_chcanarymarycage.s")

extern ActorData D_80800674_chcanarymarycage;
ActorData* chcanarymarycage_entrypoint_0()
{
    return &D_80800674_chcanarymarycage;
}
