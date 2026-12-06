#include "common.h"

extern ActorData D_808002A0_chfloater;
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _mlwave_entrypoint_1(void*);
extern f32 _mlwave_entrypoint_5(void*, f32, f32);
extern f32 ml_normalizeAngle_f(f32);

typedef struct {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    s16 unk4[3];
    u8 unkA;
    u8 unkB_7 : 1;
    u8 unkB_6 : 1;
    u8 unkB_5 : 1;
    u8 unkB_4 : 1;
    u8 unkB_0 : 4;
} FloaterProp;

extern s32 _gccubesearch_entrypoint_16(s32*, s32*, FloaterProp**, s32, s32);
extern s32 _gsproplookup_entrypoint_0(FloaterProp*);
extern void ml_vec3f_to_vec3i(s32*, f32*);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern void _mlwave_entrypoint_0(void*, f32, f32);
extern void _mlwave_entrypoint_2(void*, f32, f32);
extern void func_80102FDC(Actor*, f32);
extern void func_80103140(Actor*, u16, u16);
extern void func_8010A800(Actor*, s32);
extern void func_80104E78(Actor*);

ActorData* chfloater_entrypoint_0()
{
    return &D_808002A0_chfloater;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floater/func_8080000C_chfloater.s")
#else
// NONMATCHING: frame 0x38 vs 0x30; mem/p1 stack slots shifted by 8, otherwise identical
void func_8080000C_chfloater(Actor* arg0) {
    u8* mem;
    u8* p1;

    mem = actor_getAdditionalMem(arg0, 0);
    _mlwave_entrypoint_1(mem);
    p1 = mem + 0x1C;
    _mlwave_entrypoint_1(p1);
    _mlwave_entrypoint_1(mem + 0x38);
    arg0->rotation[2] = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x28) + _mlwave_entrypoint_5(p1, -7.5f, 7.5f));
    arg0->rotation[0] = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x2C) + _mlwave_entrypoint_5(mem, -3.0f, 3.0f));
    arg0->position[1] = *(f32*)((u8*)arg0 + 0x30) + _mlwave_entrypoint_5(mem + 0x38, -20.0f, 20.0f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/floater/func_808000C0_chfloater.s")
#else
// NONMATCHING: frame 0x58 vs 0x50 (ivec 8 bytes higher), float uses .rodata not R_80800290_chfloater
void func_808000C0_chfloater(Actor* arg0)
{
    void* mem;
    s32 sp48;
    FloaterProp* sp44;
    s32 ivec[3];
    f32* pos;
    FloaterProp* prop;
    f32 ang;

    mem = actor_getAdditionalMem(arg0, 0);
    pos = arg0->position;
    ml_vec3f_to_vec3i(ivec, pos);
    if (_gccubesearch_entrypoint_16(ivec, &sp48, &sp44, 2, 0x1F4) != 0) {
        prop = sp44;
        prop->unkB_5 = 1;
        prop->unkB_4 = 0;
        ml_vec3s_to_vec3f(pos, prop->unk4);
        arg0->rotation[1] = ml_normalizeAngle_f((f32)(u32)prop->unk2 * 2.0f);
        ang = ml_normalizeAngle_f((f32)(u32)prop->unk3 * 2.0f);
        arg0->rotation[0] = ang;
        *(f32*)((u8*)arg0 + 0x2C) = ang;
        *(f32*)((u8*)arg0 + 0x28) = 0.0f;
        *(f32*)((u8*)arg0 + 0x30) = arg0->position[1];
        func_80102FDC(arg0, (f32)(u32)prop->unkA * 0.01f);
        func_80103140(arg0, _gsproplookup_entrypoint_0(prop), 0);
        _mlwave_entrypoint_0(mem, 100.0f, 30.0f);
        _mlwave_entrypoint_0((u8*)mem + 0x1C, 100.0f, 20.0f);
        _mlwave_entrypoint_0((u8*)mem + 0x38, 100.0f, 20.0f);
        _mlwave_entrypoint_2(mem, 0.0f, 5.0f);
        _mlwave_entrypoint_2((u8*)mem + 0x1C, 5.0f, 10.0f);
        _mlwave_entrypoint_2((u8*)mem + 0x38, 3.0f, 7.0f);
        func_8010A800(arg0, 2);
        func_80104E78(arg0);
    }
}
#endif
