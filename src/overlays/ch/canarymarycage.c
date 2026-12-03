#include "common.h"

/* prototypes for this unit */
extern int func_800DB9B0(void);
extern s32 flag_getValue(s32);
extern void flag_setValue(s32, s32);
extern void flag_setValueTrue(s32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _glcutDll_entrypoint_20(void);
extern void _subaddielink_entrypoint_0(s32*);
extern void func_80800000_chcanarymarycage(Actor*, s32);
extern void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern void _chexploder_entrypoint_4(Actor*, s32*, s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern void func_8008FB10(f32*, f32, f32, f32);
extern void func_8008FAC8(f32*, f32, f32, f32);
extern void func_80101FDC(Actor*, u32);
extern s32 func_800F6438(s32);
extern void character_getCoords(s32, f32[3]);
extern s32 position_isWithinRangeOf(f32*, f32, f32*);
extern void func_800F497C(s32);
extern void func_800F49A8(s32, s32);
extern void func_800F4A00(s32, s32);
extern void func_800F49D4(s32, void*, s32);
extern void func_800F4AC0(s32, s32*, f32);
extern s32 func_8010D5DC(s32, s32);
extern s32 actor_disableCollision(Actor*);
extern void func_801015D0(Actor*);
extern void func_800DF744(s32, s32);
extern s32 func_80090270(void);
extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0*);
extern void func_801018A4();
extern s32 func_8010114C(Unk80132ED0*, s32, s32);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern void _chexploder_entrypoint_9(Actor*, s32, s32);
extern void _subaddielink_entrypoint_1(s32*, s32);
extern s32* _subaddielink_entrypoint_4(s32*);
extern void func_80800338_chcanarymarycage(Actor*, s32**);

extern s32 D_80800610_chcanarymarycage;
extern s32 D_8080061C_chcanarymarycage;
extern s32 D_80800628_chcanarymarycage;
extern s32 D_80800668_chcanarymarycage;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800000_chcanarymarycage.s")
#else
// NONMATCHING: register allocation (s4/s5/s6) and order of two lui/addiu pairs only
void func_80800000_chcanarymarycage(Actor* arg0, s32 arg1)
{
    f32 sp54[3];
    s32 i;

    func_80101FDC(arg0, arg1);
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10)
    {
    case 2:
        break;
    case 3:
        for (i = 0; i != 8; i++)
        {
            if (func_800F6438(i) != 0)
            {
                character_getCoords(i, sp54);
                if (position_isWithinRangeOf(sp54, 420.0f, &D_80800610_chcanarymarycage) != 0)
                {
                    func_800F497C(i);
                    func_800F49A8(i, 1);
                    func_800F4A00(i, 1);
                    func_800F49D4(i, func_8010D5DC, (s32)arg0->unk0);
                    func_800F4AC0(i, &D_8080061C_chcanarymarycage, 200.0f);
                    arg0->unk79_4++;
                }
            }
        }
        if (arg0->unk79_4 == 0)
        {
            func_80800000_chcanarymarycage(arg0, 4);
        }
        break;
    case 4:
        flag_setValue(0, 1);
        actor_disableCollision(arg0);
        break;
    }
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/canarymarycage/func_80800410_chcanarymarycage.s")
#else
// NONMATCHING: register choice, instruction order and branch-likely vs plain branch
s32 func_80800410_chcanarymarycage(Actor* arg0, s32 arg1, s32** arg2)
{
    s32* sp24;
    Actor* sp20;
    s32* sp1C;
    void* mem;
    s32 v;

    v = arg1;
    mem = actor_getAdditionalMem(arg0, 0);
    switch (v)
    {
    case 0x90:
        sp24 = (s32*)mem;
        sp20 = func_80106790((Unk80132ED0*)func_80101080());
        _chexploder_entrypoint_9(sp20, 1, 0);
        _chexploder_entrypoint_9(sp20, 2, 1);
        _chexploder_entrypoint_9(sp20, 3, 0);
        _chexploder_entrypoint_6(sp20, 200.0f, 300.0f);
        _subaddielink_entrypoint_1(sp24, *(s32*)sp20);
        return 1;
    case 0xAB:
        sp1C = _subaddielink_entrypoint_4((s32*)mem);
        func_801018A4(arg0, func_80101080());
        if (sp1C != NULL)
        {
            func_8010114C(*(Unk80132ED0**)sp1C, 0xAB, 0);
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 1)
        {
            func_800DF744(1, 1);
            func_800DF744(2, 0);
        }
        else
        {
            func_800DF744(1, 2);
            func_800DF744(2, 0);
        }
        func_800DF744(3, 1);
        return 1;
    case 0x32:
        arg0->unk79_4--;
        if (arg0->unk79_4 == 0)
        {
            func_80800000_chcanarymarycage(arg0, 4);
        }
        return 1;
    case 0x40:
        if (func_80090270() == 0)
        {
            func_80800338_chcanarymarycage(arg0, arg2);
        }
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80800674_chcanarymarycage;
ActorData* chcanarymarycage_entrypoint_0()
{
    return &D_80800674_chcanarymarycage;
}
