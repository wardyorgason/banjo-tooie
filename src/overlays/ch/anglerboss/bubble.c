#include "common.h"

extern ActorData D_808005D0_changlerbossbubble;
ActorData* changlerbossbubble_entrypoint_0()
{
    return &D_808005D0_changlerbossbubble;
}
extern f32 func_800EC75C(s32, f32*);
extern void ml_vec3s_clear(s16*);

void func_8080000C_changlerbossbubble(Actor* arg0)
{
    f32 sp1C[3];

    func_800EC75C((s32)arg0->unk0, &sp1C);
    ml_vec3s_clear((s16*)((u8*)arg0->unk0 + 0x1E));
    *(f32*)((u8*)arg0 + 0x34) = 0.75f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800054_changlerbossbubble.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800194_changlerbossbubble.s")
#else
// NONMATCHING: register choice (v1 vs v0) and basic-block order/branch direction only
extern s32 character_includedInTransformMask(s32, s32);
extern s32 func_800F6D24(s32);
extern s32 bs_getSplitStatus(void);

s32 func_80800194_changlerbossbubble(s32 arg0)
{
    s32 ret;

    if (character_includedInTransformMask(arg0, 0xA01)) {
        if (func_800F6D24(arg0)) {
            if (bs_getSplitStatus() != 3) {
                ret = 0;
            } else {
                ret = 1;
            }
        } else {
            ret = 1;
        }
    } else {
        ret = 0;
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800200_changlerbossbubble.s")

extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 rand_iBounded(s32, s32);
extern s32 func_800B53A4(s32);
extern s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern void func_800BA568(s32, s16);
extern void func_800BA7C4(s32, f32, f32);
extern void func_800BA7FC(s32, f32, f32);
extern void func_800BA22C(s32, s32);
extern void func_800FFA88(Unk80132ED0*);
extern s32 D_80800618_changlerbossbubble;
extern s32 D_80800668_changlerbossbubble;

void func_80800334_changlerbossbubble(Actor* arg0)
{
    s32 i;
    s32 obj;
    f32 scale;

    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800668_changlerbossbubble);
    i = rand_iBounded(3, 4);
    obj = func_800B53A4(i);
    scale = arg0->scale;
    func_800BABB8(obj, arg0->position, arg0->position, 1.0f, &D_80800618_changlerbossbubble);
    func_800BA568(obj, (s16)(s32)(arg0->position[1] + 1000.0f));
    func_800BA7C4(obj, 0.25f * scale, 0.6f * scale);
    func_800BA7FC(obj, 0.1f * scale, 0.2f * scale);
    func_800BA22C(obj, i);
    func_800FFA88(arg0->unk0);
}

extern f32 func_800F5BF0(s32, f32*);

void func_80800450_changlerbossbubble(Actor* arg0)
{
    func_800F5BF0(*(s32*)((u8*)arg0 + 0x6C) & 0x1FF, arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800480_changlerbossbubble.s")
