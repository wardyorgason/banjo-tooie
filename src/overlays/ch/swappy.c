#include "common.h"

extern void func_80102FDC(Actor*, f32);
extern s32 bs_getSplitStatus(void);
extern void _subaddiefade_entrypoint_1(Actor*, s32);
extern void func_80103110(Actor*, u32);
extern s32 actor_enableCollision(Actor*);
extern s32 actor_disableCollision(Actor*);
void func_808000B0_chswappy(Actor* arg0, s32 arg1);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800108_chswappy.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/func_80800300_chswappy.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swappy/chswappy_entrypoint_0.s")

extern ActorData D_808006D4_chswappy;
ActorData* chswappy_entrypoint_1()
{
    return &D_808006D4_chswappy;
}
