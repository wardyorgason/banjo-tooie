#include "common.h"

/* prototypes for ch/statuebossbits */
s32 flag_getValue(s32 flag);
s32 _glcutDll_entrypoint_20(void);
void func_80101FDC(Actor* arg0, u32 arg1);
void _chdoormake_entrypoint_3(Actor* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5);
void _chdoormake_entrypoint_5(s32 arg0, f32 arg1);
void _chdoormake_entrypoint_8(s32 arg0, s32 arg1);

extern ActorData D_808006F0_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_0()
{
    return &D_808006F0_chstatuebossbits;
}
extern ActorData D_80800738_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_1()
{
    return &D_80800738_chstatuebossbits;
}
extern ActorData D_80800780_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_2()
{
    return &D_80800780_chstatuebossbits;
}
extern ActorData D_808007C8_chstatuebossbits;
ActorData* chstatuebossbits_entrypoint_3()
{
    return &D_808007C8_chstatuebossbits;
}
void func_80800030_chstatuebossbits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800038_chstatuebossbits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_80800224_chstatuebossbits.s")
#else
// NONMATCHING: only register/slot/order differs (arg2 spill, v1 vs v0 tail)
s32 func_80800224_chstatuebossbits(s32* arg0, s32 arg1, s32 arg2) {
    s32 ret;

    ret = 0;
    if (arg1 == 0x40) {
        func_80800270_chstatuebossbits(arg0, arg1, arg2);
        func_800FFA88((Unk80132ED0*)arg0[0]);
        ret = 1;
    }
    return ret;
}
#endif

extern f32 D_80800810_chstatuebossbits[];
extern f32 D_8080084C_chstatuebossbits[];
void func_8010D930(s32 arg0, s32 arg1, s32 arg2, f32* arg3);
s32 func_800BBCB8(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s32* arg4);

void func_80800270_chstatuebossbits(u8* arg0) {
    func_800BBCB8((f32*)(arg0 + 4), NULL, *(f32*)(arg0 + 0x38), 2, (s32*)D_80800810_chstatuebossbits);
    func_8010D930(4, -1, (s32)(arg0 + 4), D_8080084C_chstatuebossbits);
}

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 flag_getValue(s32 flag);
void func_80101FDC(Actor* arg0, u32 arg1);
s32 actor_enableCollision(Actor* arg0);

void func_808002CC_chstatuebossbits(u8* arg0) {
    s32 idx;

    idx = flag_getValue(0x88);
    ml_vec3f_copy((f32*)(arg0 + 0x18), (f32*)(arg0 + 4));
    ml_vec3f_copy((f32*)(arg0 + 0x28), (f32*)(arg0 + 4));
    *(s32*)(arg0 + 0x54) = 0;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x2C) - 180.0f;
    if (idx != 0) {
        func_80101FDC((Actor*)arg0, 1);
        actor_enableCollision((Actor*)arg0);
    } else {
        *(f32*)(arg0 + 8) = *(f32*)(arg0 + 0x2C);
    }
}

s32 timer_reachedZero(f32*);
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800EFE50(f32*, f32*, f32*, f32);
void func_80103110(Actor*, u32);
void func_800EC398(s32 arg0, f32* arg1);
void func_80800604_chstatuebossbits(s32 arg0, s32 arg1);
s32 func_808004D8_chstatuebossbits(Actor*, s32, s32*);

void func_80800360_chstatuebossbits(Actor* arg0) {
    s32 reached;
    u32 state;

    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    if (state == 1) {
        return;
    }
    if (state == 2) {
        return;
    }
    if (state != 3) {
        return;
    }
    reached = timer_reachedZero(&arg0->unk58);
    func_800EFE50(arg0->position, (f32*)(arg0->actorData + 4), (f32*)arg0->actorData,
                  func_800F12D4(arg0->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
    if (reached) {
        func_80101FDC(arg0, 1);
        func_80103110(arg0, 0);
        actor_enableCollision(arg0);
    }
}

void func_800DF744(s32, s32);
void func_80101870(Actor* arg0, void* arg1);

void func_8080040C_chstatuebossbits(Actor* arg0, void* arg1) {
    func_800DF744(1, (arg0->unk54s == 0) ? 1 : 0);
    func_800DF744(2, (arg0->unk54s == 1) ? 1 : 0);
    func_800DF744(3, (arg0->unk54s == 2) ? 1 : 0);
    func_800DF744(4, (arg0->unk54s == 3) ? 1 : 0);
    func_800DF744(5, 0);
    func_80101870(arg0, arg1);
}

void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_3(Actor*, f32*, s32);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_8080085C_chstatuebossbits;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statuebossbits/func_808004D8_chstatuebossbits.s")
#else
// NONMATCHING: branch direction (beqz vs bnez), result in v1 vs v0, sw a2 hoisted
s32 func_808004D8_chstatuebossbits(Actor* arg0, s32 arg1, s32* arg2) {
    Actor* ex;
    s32 ret;

    ret = 0;
    switch (arg1) {
    case 0x40:
        arg0->unk54s++;
        func_80800604_chstatuebossbits((s32)arg0, (s32)arg2);
        if (arg0->unk54s < 3) {
            ret = 1;
            break;
        }
        func_800EC398((s32)arg2, (f32*)arg0->actorData);
        *(f32*)(arg0->actorData + 1) = *(f32*)((u8*)arg0 + 8);
        _chexploder_entrypoint_3(arg0, (f32*)arg0->actorData, 0xC);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080085C_chstatuebossbits);
        ret = 1;
        break;
    case 0x7:
        func_80101FDC(arg0, 3);
        func_80103110(arg0, 1);
        arg0->unk58 = 3.0f;
        ret = 1;
        break;
    case 0x90:
        ex = func_80106790(func_80101080());
        _chexploder_entrypoint_9(ex, 2, 0);
        _chexploder_entrypoint_9(ex, 5, 1);
        ret = 1;
        break;
    }
    return ret;
}
#endif

extern s32 D_80800864_chstatuebossbits;

void func_80800604_chstatuebossbits(s32 arg0, s32 arg1) {
    f32 sp[3];

    func_800EC398(arg1, sp);
    func_800BBCB8(sp, sp, 1.0f, 4, &D_80800864_chstatuebossbits);
}

void func_8080064C_chstatuebossbits(Actor* arg0) {
    s32 ret;

    ret = flag_getValue(0x88) != 0;
    if (!ret) {
        ret = _glcutDll_entrypoint_20() != 0;
    }
    if (ret) {
        func_80101FDC(arg0, 1);
    }
    _chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 180.0f, 0x102, -1);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_8(arg0, 0xD);
}
