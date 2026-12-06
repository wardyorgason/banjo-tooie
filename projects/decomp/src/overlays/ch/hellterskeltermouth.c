#include "common.h"

extern ActorData D_80800330_chhellterskeltermouth;
extern u32 D_80800384_chhellterskeltermouth[];

s32 flag_getValue(s32 index);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
extern s32 D_80800378_chhellterskeltermouth[];
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800EFE50(f32*, f32*, f32*, f32);
s32 timer_reachedZero(f32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void func_80101FDC(Actor*, u32);
void func_80102FE8(Actor*, s32);
void func_80103110(Actor*, u32);
s32 actor_enableCollision(Actor*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
ActorData* chhellterskeltermouth_entrypoint_0()
{
    return &D_80800330_chhellterskeltermouth;
}
void func_808002E4_chhellterskeltermouth(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskeltermouth/func_8080000C_chhellterskeltermouth.s")
#else
// NONMATCHING: stack slot offsets, .rodata vs R_ labels
void func_8080000C_chhellterskeltermouth(Actor* arg0)
{
    s32 done;
    s32 done2;
    f32* pos;

    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        done = timer_reachedZero(&arg0->unk58);
        pos = arg0->position;
        func_800EFE50(pos, (f32*)((u8*)arg0 + 0x28), (f32*)arg0->actorData, func_800F12D4(arg0->unk58, 0.0f, 2.5f, 1.0f, 0.0f));
        if (done)
        {
            arg0->unk58 = 0.7f;
            func_80101FDC(arg0, 3);
            _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800378_chhellterskeltermouth);
        }
        func_808002E4_chhellterskeltermouth(arg0);
        break;
    case 3:
        if (timer_reachedZero(&arg0->unk58))
        {
            arg0->unk58 = 2.5f;
            func_80101FDC(arg0, 4);
        }
        break;
    case 4:
        done2 = timer_reachedZero(&arg0->unk58);
        pos = arg0->position;
        func_800EFE50(pos, (f32*)((u8*)arg0 + 0x28), (f32*)arg0->actorData, func_800F12D4(arg0->unk58, 0.0f, 2.5f, 0.0f, 1.0f));
        if (done2)
        {
            arg0->unk58 = 0.7f;
            func_80101FDC(arg0, 5);
            _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800378_chhellterskeltermouth);
        }
        func_808002E4_chhellterskeltermouth(arg0);
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58))
        {
            arg0->unk58 = 2.5f;
            func_80101FDC(arg0, 2);
        }
        break;
    }
}
#endif

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10[3];
} chhellterskeltermouthData;

void func_808001BC_chhellterskeltermouth(Actor* arg0)
{
    ml_vec3f_copy(((chhellterskeltermouthData*)arg0->actorData)->unk0, arg0->position);
    ml_vec3f_copy(((chhellterskeltermouthData*)arg0->actorData)->unk10, arg0->position);
    ((chhellterskeltermouthData*)arg0->actorData)->unk10[1] -= 350.0f;
    if (flag_getValue(0xA4))
    {
        actor_enableCollision(arg0);
        func_80102FE8(arg0, 0);
        func_80101FDC(arg0, 4);
        arg0->unk58 = 2.5f;
    }
    else
    {
        func_80103110(arg0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskeltermouth/func_80800258_chhellterskeltermouth.s")
#else
// NONMATCHING: result kept in $v1 and copied to $v0 at the end (`move v0,v1`) instead of
// being built straight in $v0; branch shape, frame and all 5 jal targets identical
s32 func_80800258_chhellterskeltermouth(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg1 == 0xA) {
        _capod_entrypoint_13(arg0->unk0, NULL, 0x1A, 0x2010);
        actor_enableCollision(arg0);
        func_80103110(arg0, 1);
        func_80102FE8(arg0, 0);
        func_80101FDC(arg0, 4);
        arg0->unk58 = 2.5f;
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

void func_808002E4_chhellterskeltermouth(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800384_chhellterskeltermouth);
}
