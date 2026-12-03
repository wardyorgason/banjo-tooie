#include "common.h"

extern ActorData D_80800400_chklungoforcefield;
ActorData* chklungoforcefield_entrypoint_0()
{
    return &D_80800400_chklungoforcefield;
}
extern u8 D_80800448_chklungoforcefield[];
extern u32 D_80800460_chklungoforcefield[];
extern f32 rand_fBounded(f32, f32);
extern s32 rand_percentChance(f32);
extern s32 func_800C8A98(void);
extern void func_800C8CB8(s32, f32[3]);
extern void func_800C8E84(s32, u32[3]);
extern u8 func_800E8B74(u32);
extern void func_800E8DB0(u8, s32);
extern void func_800E8D28(u8, f32);
extern void func_800E8D5C(u8, void*, s16);
extern void _subaddiefade_entrypoint_2(Actor*);
extern u32 func_8010A828(Actor*, u32);

void func_8080000C_chklungoforcefield(Actor* arg0)
{
    f32 scale;
    s32 temp_v0;

    if (rand_percentChance(0.5f) != 0) {
        scale = 1.0f;
    } else {
        scale = -1.0f;
    }
    *(f32*)&arg0->actorData[2] = rand_fBounded(30.0f, 45.0f) * scale;
    temp_v0 = func_800C8A98();
    arg0->actorData[0] = temp_v0;
    func_800C8CB8(temp_v0, arg0->position);
    func_800C8E84(arg0->actorData[0], D_80800460_chklungoforcefield);
    temp_v0 = func_800E8B74(0);
    ((u8*)arg0)[0x24] = temp_v0;
    func_800E8DB0((u8)temp_v0, 0xFF);
    func_800E8D28(((u8*)arg0)[0x24], 1.0f);
    func_800E8D5C(((u8*)arg0)[0x24], D_80800448_chklungoforcefield, 3);
    _subaddiefade_entrypoint_2(arg0);
    func_8010A828(arg0, 0x40);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_808000F0_chklungoforcefield.s")

extern void func_800C8B84(s32);
extern void func_800E8C08(u8);

void func_808001D4_chklungoforcefield(Actor* arg0)
{
    Actor* p;
    s32 temp;
    u8 b;

    p = arg0;
    temp = p->actorData[0];
    if (temp != 0) {
        func_800C8B84(temp);
        p->actorData[0] = 0;
    }
    b = ((u8*)p)[0x24];
    if (b != 0) {
        func_800E8C08(b);
        ((u8*)p)[0x24] = 0;
    }
}

extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern void _subaddiefade_entrypoint_3(Actor*);

s32 func_80800228_chklungoforcefield(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    if (arg1 == 0x2C) {
        temp = arg0->actorData[0];
        if (temp != 0) {
            arg0->actorData[0] = _chlightfader_entrypoint_1(temp, 2.4f, 2);
        }
        _subaddiefade_entrypoint_3(arg0);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_80800288_chklungoforcefield.s")
