#include "common.h"

extern ActorData D_808005D0_changlerbossbubble;
ActorData* changlerbossbubble_entrypoint_0()
{
    return &D_808005D0_changlerbossbubble;
}
extern f32 func_800EC75C(s32, f32*);
extern void ml_vec3s_clear(s16*);
extern void ml_vec3f_copy(f32 *, f32 *);
extern void func_800E3980(f32 *);
extern void func_800F18FC(f32 *, f32 *, f32 *);
extern void func_800EEBF0(f32 *, f32 *, f32);
extern void ml_vec3f_add(f32 *, f32 *);
extern f32 ml_remainder_f(f32, f32);
extern f32 func_80013970(f32);
extern f32 func_800138D0(f32);
extern s32 _chbubble_entrypoint_0(s32, f32 *, f32 *, f32, f32);
extern f32 time_getDelta(void);
extern s32 func_8010B990(Actor *, s32);
extern s32 character_getControllerIndex(s32);
extern s32 func_80015E80(s32, s32 *);
extern s32 timer_reachedZero(f32 *);
extern s32 func_800F7B9C(s32, u32);
extern s32 func_8010114C(Unk80132ED0 *, s32, s32);
extern void func_80800334_changlerbossbubble(Actor *);
extern void func_80800450_changlerbossbubble(Actor *);

void func_8080000C_changlerbossbubble(Actor* arg0)
{
    f32 sp1C[3];

    func_800EC75C((s32)arg0->unk0, &sp1C);
    ml_vec3s_clear((s16*)((u8*)arg0->unk0 + 0x1E));
    *(f32*)((u8*)arg0 + 0x34) = 0.75f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800054_changlerbossbubble.s")
#else
// NONMATCHING: register allocation, stack slots and frame size only (buf has 6 words: func_80015E80 writes 6)
void func_80800054_changlerbossbubble(Actor *arg0)
{
    s32 buf[6];
    s32 ctrl;
    s32 t;
    u32 state;

    arg0->unk58 += time_getDelta();
    ml_vec3s_clear((s16 *)((u8 *)arg0->unk0 + 0x1E));
    switch ((u32)(*(u16 *)((u8 *)arg0 + 0x72)) >> 10) {
    case 1:
        if (func_8010B990(arg0, 0x400007) & 0x20) {
            func_80800334_changlerbossbubble(arg0);
        }
        break;
    case 2:
        ctrl = character_getControllerIndex(*(s32 *)((u8 *)arg0 + 0x6C) & 0x1FF);
        func_80800450_changlerbossbubble(arg0);
        func_80015E80(ctrl, buf);
        if (buf[0] == 1 || buf[1] == 1) {
            t = *(s32 *)((u8 *)arg0 + 0x1C) + 1;
            *(s32 *)((u8 *)arg0 + 0x1C) = t;
            if (t >= 0xA) {
                func_800F7B9C(*(s32 *)((u8 *)arg0 + 0x6C) & 0x1FF, 0x70);
                break;
            }
            func_800F7B9C(*(s32 *)((u8 *)arg0 + 0x6C) & 0x1FF, 0x7B);
        }
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x18)) && arg0->unk3C != NULL) {
            func_8010114C(arg0->unk3C, 0xA, 0);
        }
        break;
    }
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800200_changlerbossbubble.s")
#else
// NONMATCHING: arg2 kept in a stack slot and reloaded (original holds it in s1: extra sw s1/lw s1, frame same), .rodata vs R_808005B0 label
extern s32 func_800F7BC8(s32, s32, Unk80132ED0*);
extern s32 actor_disableCollision(Actor*);
extern void func_80101FDC(Actor*, u32);
extern void func_80102FDC(Actor*, f32);
extern f32 func_800F5BF0(s32, f32*);

s32 func_80800200_changlerbossbubble(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    switch (arg1) {
    case 0x2C:
        func_80800334_changlerbossbubble(arg0);
        break;
    case 0x3E:
        if (arg2->unk24_22 == 0) {
            if (func_80800194_changlerbossbubble(arg2->unk18_5)) {
                if (func_800F7BC8(arg2->unk18_5, 0x6F, arg0->unk0) == 2) {
                    actor_disableCollision(arg0);
                    func_80101FDC(arg0, 2);
                    ((f32*)arg0->actorData)[0] = 3.0f;
                    arg0->unk6C_0 = arg2->unk18_5;
                    func_80102FDC(arg0, func_800F5BF0(arg0->unk6C_0, arg0->position) * 0.015f);
                    break;
                }
            }
        }
        func_80800334_changlerbossbubble(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/bubble/func_80800480_changlerbossbubble.s")
#else
// NONMATCHING: float literal rodata label and register choice in the tail
void func_80800480_changlerbossbubble(Actor *arg0, s32 arg1)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp30_34[2];

    ml_vec3f_copy(sp38, arg0->position);
    func_800E3980(sp44);
    func_800F18FC(sp38, sp44, sp30_34 + 0);
    func_800EEBF0(sp44, sp30_34 + 0, 75.0f);
    ml_vec3f_add(sp38, sp44);
    sp30_34[0] = func_80013970(ml_remainder_f(arg0->unk58, *(f32 *)((u8 *)arg0 + 0x34)) /
                               *(f32 *)((u8 *)arg0 + 0x34) * 360.0f) * 0.1f + 1.0f;
    sp30_34[1] = func_800138D0(ml_remainder_f(arg0->unk58, *(f32 *)((u8 *)arg0 + 0x34)) /
                               *(f32 *)((u8 *)arg0 + 0x34) * 360.0f) * 0.15f + 1.0f;
    *(u8 *)((u8 *)arg0 + 0x7E) = ((_chbubble_entrypoint_0(arg1, sp38, sp30_34, arg0->scale, 0.0f) << 4) & 0x10) |
                                 (*(u8 *)((u8 *)arg0 + 0x7E) & 0xFFEF);
}
#endif

