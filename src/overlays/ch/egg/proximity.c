#include "ch/egg/proximity.h"

extern ActorData D_80800CE0_cheggproximity;

void _subaddiedraw25d_entrypoint_1();
void* actor_getAdditionalMem();
s32 timer_reachedZero();
void func_80800874_cheggproximity();
void func_80800AFC_cheggproximity();
void func_80800718_cheggproximity();
s32 func_80800BF4_cheggproximity();
Actor* func_80106790(Unk80132ED0*);
s32 _gcegg_entrypoint_0(u32);
void _cheggsplode_entrypoint_1(Actor*, s32, s32);
void _suegg_entrypoint_4(Actor*, s32);

typedef struct {
    /* 0x00 */ s32 unk0[16];
    /* 0x40 */ s32 unk40[24];
    /* 0xA0 */ s32 unkA0;
} EggProxMem;

ActorData* cheggproximity_entrypoint_0()
{
    return &D_80800CE0_cheggproximity;
}
void _sueggmove_entrypoint_10(s32);
void _sueggmove_entrypoint_5(Actor*, s32);
void _sueggmove_entrypoint_6(Actor*, f32, f32);
void _sueggmove_entrypoint_7(Actor*, s32);
Actor* _suegg_entrypoint_11(s32, s32, s32);
void _suegg_entrypoint_1(Actor*, f32);
f32 func_80013B7C(f32, f32);

Actor* cheggproximity_entrypoint_1(s32 arg0, s32 arg1, f32* arg2, s32 arg3)
{
    Actor* a;

    _sueggmove_entrypoint_10(arg0);
    a = _suegg_entrypoint_11(0x160, arg1, arg3);
    a->scale = 0.25f;
    a->rotation[1] = func_80013B7C(arg2[0], arg2[2]);
    _sueggmove_entrypoint_5(a, 0);
    _sueggmove_entrypoint_6(a, 0.0f, -22000.0f);
    _sueggmove_entrypoint_7(a, (s32)arg2);
    _suegg_entrypoint_1(a, 30.0f);
    return a;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808000A8_cheggproximity.s")

void func_80800164_cheggproximity(Actor* arg0)
{
    s32 v;

    v = *(u16*)((u8*)arg0 + 0x78) & 3;
    if (arg0->alpha != 0xFF) {
        arg0->unk79_0 = 1;
    }
    _subaddiedraw25d_entrypoint_1(arg0);
    arg0->unk79_0 = v;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808001CC_cheggproximity.s")

void cheggproximity_entrypoint_2(Unk80132ED0* arg0)
{
    Actor* actor;
    s32 egg;
    s32 v;

    actor = func_80106790(arg0);
    v = *(s16*)((u8*)actor_getAdditionalMem(actor, 0) + 0x3A);
    egg = _gcegg_entrypoint_0(arg0->unk24_22);
    _cheggsplode_entrypoint_1((Actor*)&actor, v, egg);
    _suegg_entrypoint_4(actor, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800330_cheggproximity.s")

void func_808001CC_cheggproximity(Actor*);
s32 ml_vec3f_is_zero(f32*);
void _suegg_entrypoint_16(Actor*);
s32 _suegg_entrypoint_14(Actor*);

void func_8080048C_cheggproximity(Actor* arg0, u8* arg1)
{
    if (ml_vec3f_is_zero((f32*)((u8*)arg0 + 0x28))) {
        func_80800718_cheggproximity(arg0, 3);
        return;
    }
    func_808001CC_cheggproximity(arg0);
    _suegg_entrypoint_16(arg0);
    if (0.1999969482421875f < *(f32*)(arg1 + 0x30)) {
        func_80800718_cheggproximity(arg0, 2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800510_cheggproximity.s")
#else
// NONMATCHING: only the register numbers of the last three instructions differ (t6/t7 vs t7/t8)
void func_80800510_cheggproximity(Actor* arg0, u8* arg1)
{
    s32 v;

    if (ml_vec3f_is_zero((f32*)((u8*)arg0 + 0x28))) {
        func_80800718_cheggproximity(arg0, 3);
        return;
    }
    func_808001CC_cheggproximity(arg0);
    _suegg_entrypoint_16(arg0);
    v = _suegg_entrypoint_14(arg0);
    if (v != 0) {
        arg1[0x39] |= 0x80;
    }
}
#endif

void func_80800588_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 4);
    }
}

void func_808005EC_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 5);
    }
}

void func_80800650_cheggproximity(Actor* arg0, s32 arg1)
{
    func_80800874_cheggproximity(arg0);
    func_80800AFC_cheggproximity(arg0);
    if (arg0->alpha < 0x79) {
        func_80800718_cheggproximity(arg0, 6);
    } else {
        arg0->alpha -= 8;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808006A4_cheggproximity.s")
#else
// NONMATCHING: only the register numbers of the last three instructions differ (t2/t3 vs t3/t4)
void func_808006A4_cheggproximity(Actor* arg0, u8* arg1)
{
    EggProxMem* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 1);
    idx = mem->unkA0;
    func_80800874_cheggproximity(arg0);
    func_80800AFC_cheggproximity(arg0);
    if (mem->unk40[idx] == 1) {
        arg1[0x39] |= 0x80;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800718_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800874_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800AFC_cheggproximity.s")

void _sueggmisc_entrypoint_2(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_800F7664(u32, s32, s32);
void actor_mark_delete(Actor*);

s32 func_80800BF4_cheggproximity(Actor* arg0)
{
    u8* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 1);
    idx = *(s32*)(mem + 0xA0);
    if (idx >= 0 && *(s32*)(mem + 0x40 + idx * 4) == 2) {
        mem = actor_getAdditionalMem(arg0, 1);
        if (*(s32*)(mem + 0xA8) != 0) {
            event_sendToActorsOfType(0x2C4, 0x74, *(s32*)arg0);
        }
        func_800F7664(idx, 0x45, 1);
        _sueggmisc_entrypoint_2((s32)((u8*)arg0 + 4), 6);
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}
