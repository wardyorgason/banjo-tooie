#include "common.h"

extern void func_80102FDC(Actor*, f32);
extern s32 bs_getSplitStatus(void);
extern void _subaddiefade_entrypoint_1(Actor*, s32);
extern void func_80103110(Actor*, u32);
extern s32 actor_enableCollision(Actor*);
extern s32 actor_disableCollision(Actor*);
void func_808000B0_chswappy(Actor* arg0, s32 arg1);
void chswappy_entrypoint_0(Actor*, s32);
void character_getCoords(s32, f32[3]);
s32 _character_findCharOfTransform(s32);
s32 position_isWithinRangeOf(f32*, f32, f32[3]);
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
s32 character_existsAtIndex(s32);
s32 func_800F7B9C(s32, u32);
void func_80800234_chswappy(Actor* arg0, Unk80132ED0* arg1);
void _subaddiefade_entrypoint_2(Actor*);
void _subaddiefade_entrypoint_5(Actor*);

void func_80800000_chswappy(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.6f);
    if (bs_getSplitStatus() == 2)
    {
        _subaddiefade_entrypoint_1(arg0, 0xFF);
        func_80103110(arg0, 1);
        actor_enableCollision(arg0);
        func_808000B0_chswappy(arg0, 1);
    }
    else
    {
        _subaddiefade_entrypoint_1(arg0, 0);
        func_80103110(arg0, 0);
        actor_disableCollision(arg0);
        func_808000B0_chswappy(arg0, 1);
    }
}

extern void func_80101FDC(Actor*, u32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);

void func_808000B0_chswappy(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg1)
    {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
        case 2:
            break;
        case 3:
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800108_chswappy.s")
#else
// NONMATCHING: registers, stack slots, and the (state == 2) bool computed at the call site
void func_80800108_chswappy(Actor* arg0)
{
    s32 sp44;
    s32 idx;
    s32 state;
    f32 sp38[3];

    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    sp44 = (state == 2);
    switch (state)
    {
        case 1:
            idx = _character_findCharOfTransform(0xA);
            if (idx != -1)
            {
                character_getCoords(idx, sp38);
                if (position_isWithinRangeOf(arg0->position, 100.0f, sp38))
                {
                    _sudeflect_entrypoint_1(sp38, 125.0f, 0.0f, 40.0f, 0x1C);
                }
            }
            break;
        case 2:
            func_808000B0_chswappy(arg0, 3);
            break;
        case 3:
            if (character_existsAtIndex(arg0->unk79_4) == 0 || func_800F7B9C(arg0->unk79_4, 0x41) == 2)
            {
                func_808000B0_chswappy(arg0, 1);
            }
            break;
    }
    if (bs_getSplitStatus() == 2)
    {
        chswappy_entrypoint_0(arg0, sp44);
    }
    *(u8*)((u8*)arg0 + 0x7E) &= ~0x40;
}
#endif

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_15 : 11;
    u16 unk1A_4 : 5;
} LocalUnk80132ED0;

extern s32 character_includedInTransformMask(s32, s32);
extern s32 func_800F55D0(s32);
extern s32 func_800F7CF4(s32, s32, f32*);

void func_80800234_chswappy(Actor* arg0, Unk80132ED0* arg1)
{
    s32 idx;

    if (arg1->unk24_22 == 0)
    {
        idx = ((LocalUnk80132ED0*)arg1)->unk1A_15;
        if (character_includedInTransformMask(idx, 0x600))
        {
            if (arg0->unk74_7 != 0x32 || func_800F55D0(idx))
            {
                if (arg0->unk70_10 == 3 || func_800F7CF4(idx, 0x40, arg0->position) == 2)
                {
                    arg0->unk79_4 = idx;
                    func_808000B0_chswappy(arg0, 2);
                }
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800300_chswappy.s")
#else
// NONMATCHING: same switch chain; registers and scheduling only (a2 vs lw a1,40(sp))
s32 func_80800300_chswappy(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    switch (arg1)
    {
        case 0x16:
            func_808000B0_chswappy(arg0, 1);
            func_80103110(arg0, 1);
            actor_enableCollision(arg0);
            _subaddiefade_entrypoint_2(arg0);
            return 1;
        case 0x17:
            func_808000B0_chswappy(arg0, 1);
            func_80103110(arg0, 0);
            actor_disableCollision(arg0);
            _subaddiefade_entrypoint_5(arg0);
            return 1;
        case 0x3E:
            func_80800234_chswappy(arg0, arg2);
            return 1;
        case 0x95:
            func_808000B0_chswappy(arg0, 1);
            return 1;
    }
    return 0;
}
#endif

extern s32 func_800E3E8C(f32*, f32);
extern void func_8010A73C(Actor*, s32);
extern s32 bs_getSplitStatus(void);
extern void func_800E3980(f32*);
extern f32 ml_vec3f_distance_sq(f32*, f32*);

void func_808003DC_chswappy(Actor* arg0, s32 arg1)
{
    s32 sp34;
    f32 sp28[3];

    sp34 = func_800E3E8C(arg0->position, 300.0f);
    func_8010A73C(arg0, arg1);
    if (sp34 && bs_getSplitStatus() == 2)
    {
        func_800E3980(sp28);
        if (ml_vec3f_distance_sq(arg0->position, sp28) < 6250000.0f)
        {
            arg0->unk7C_12 = 1;
        }
        arg0->unk7C_14 = 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/chswappy_entrypoint_0.s")
#else
// NONMATCHING: frame 184 vs 176 (stack offsets of locals), add.s operand order
extern u16 D_808006CC_chswappy[];
extern s32 D_80800690_chswappy[];
s32 func_800B5BE4(s32);
void func_800BA3FC(s32, s32);
void func_800F18FC(f32*, f32*, f32*);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);

void chswappy_entrypoint_0(Actor* arg0, s32 arg1)
{
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp7C[3];
    void* s6;
    s32 s0;
    s32 i;

    if (arg0->unk7C_12 == 0)
    {
        return;
    }
    if (arg1 != 0)
    {
        s6 = (void*)func_800B5BE4(0x1D);
        func_800BA3FC(s6, 0x9DE);
    }
    else
    {
        s0 = rand_iBounded(0, 3);
        s6 = (void*)func_800B5BE4(s0 + 0x1E);
        func_800BA3FC(s6, D_808006CC_chswappy[s0]);
    }
    func_800E3980(spA4);
    func_800F18FC(arg0->position, spA4, sp7C);
    ml_vec3f_copy(sp98, arg0->position);
    sp98[1] -= 200.0f;
    for (i = 0; i < 2; i++)
    {
        ml_vec3f_getVecFromYaw(sp8C, rand_fBounded(-90.0f, 90.0f) + sp7C[0], 50.0f);
        ml_vec3f_add(sp8C, arg0->position);
        sp8C[1] += -30.0f + rand_fBounded(0.0f, 100.0f);
        func_800BABB8(s6, sp8C, sp98, 1.0f, D_80800690_chswappy);
    }
}
#endif

extern ActorData D_808006D4_chswappy;
ActorData* chswappy_entrypoint_1()
{
    return &D_808006D4_chswappy;
}
