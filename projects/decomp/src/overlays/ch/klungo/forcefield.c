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

extern u32 D_8080046C_chklungoforcefield[];
extern f32 time_getDelta(void);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern void _subaddieaudioloop_entrypoint_1(Actor*, s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern void func_800C8E54(s32, f32, f32);

void func_808000F0_chklungoforcefield(Actor* arg0)
{
    f32 f;

    *(f32*)((u8*)arg0 + 0x1C) = (*(f32*)((u8*)arg0 + 0x20) * time_getDelta()) + *(f32*)((u8*)arg0 + 0x1C);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_8080046C_chklungoforcefield);
    _subaddieaudioloop_entrypoint_1(arg0, (s32)func_800F12D4((f32)_subaddiefade_entrypoint_0(arg0), 0.0f, 255.0f, 8000.0f, 32767.0f));
    if (arg0->actorData[0] != 0) {
        f = func_800F12D4((f32)_subaddiefade_entrypoint_0(arg0), 0.0f, 255.0f, 300.0f, 800.0f);
        func_800C8E54(arg0->actorData[0], f, f + f);
    }
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_80800288_chklungoforcefield.s")
#else
// NONMATCHING: the two lwc1 (68(sp) / 28(s0)) come in the other order and the sp2C temp lands at 48(sp) instead of 44(sp)
extern s32 func_800E8C58(u8);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800E3A58(Vec3f*);
extern void func_80101970(Actor*);
extern void func_800DF47C(s32 (*)(Actor*), Actor*);
extern f32* func_801018D8(Actor*);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);
extern s32 func_8010347C(Unk80132ED0*);
extern s32 func_801015D0(Actor*);

void func_80800288_chklungoforcefield(Actor* arg0, void* arg1)
{
    Vec3f sp3C;
    f32 sp38;
    s32 sp34;
    f32* sp2C;
    u32 a;

    sp34 = arg0->alpha;
    sp38 = ml_map_f((f32)func_800E8C58(((u8*)arg0)[0x24]), 0.0f, 255.0f, 0.6f, 1.0f);
    func_800E3A58(&sp3C);
    func_80101970(arg0);
    sp3C.f[2] = sp3C.f[2] + ((f32*)arg0)[7];
    a = (u32)((f32)sp34 * sp38);
    arg0->alpha = a;
    func_800DF47C(func_801015D0, arg0);
    sp2C = func_801018D8(arg0);
    func_800DE448(arg0->position, sp3C.f, arg0->scale, sp2C, func_8010347C(arg0->unk0));
    arg0->alpha = sp34;
}
#endif
