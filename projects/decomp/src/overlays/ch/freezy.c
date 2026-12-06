#include "common.h"

extern ActorData D_80800700_chfreezy;
ActorData* chfreezy_entrypoint_0()
{
    return &D_80800700_chfreezy;
}
extern void _sufreezy_entrypoint_1(void);
extern void _sufreezy_entrypoint_2(Actor*);
extern void actor_mark_delete(Actor*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _subaddielink_entrypoint_4(s32*);
extern u32 func_8010A828(Actor*, u32);

typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} FreezyActor;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} FreezyArg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_8080000C_chfreezy.s")
#else
// NONMATCHING: float load relocates to .rodata instead of R_808006F0_chfreezy
void func_8080000C_chfreezy(Actor* arg0)
{
    _sufreezy_entrypoint_1();
    arg0->scale = 0.2f;
}
#endif

void func_8080003C_chfreezy(Actor* arg0)
{
    void* p;
    s32 v;

    p = actor_getAdditionalMem(arg0, 1);
    p = (void*)_subaddielink_entrypoint_4(p);
    v = ((u32)*(u8*)((u8*)arg0 + 0x79)) >> 4;
    func_8010A828(p, v);
}

extern f32 func_800F15F8(f32, f32, f32);
extern void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern s32 _sufreezy_entrypoint_4(void*, s32);
extern s32 timer_reachedZero(f32*);
extern void func_80800538_chfreezy(Actor*);
extern void func_808006C0_chfreezy(Actor*);

void func_80800080_chfreezy(Actor* arg0)
{
    Actor* p;
    f32 f12;
    f32 f14;

    p = (Actor*)_subaddielink_entrypoint_4((s32*)actor_getAdditionalMem(arg0, 1));
    if (!arg0->unk64_17)
    {
        if (p == NULL || p->unk64_17)
        {
            func_808006C0_chfreezy(arg0);
            return;
        }
        f12 = arg0->scale;
        f14 = arg0->unk50;
        arg0->scale = func_800F15F8(f12, f14, (f14 - f12) * 0.1f);
        if (!((FreezyActor*)p)->unk78_2)
        {
            func_808006C0_chfreezy(arg0);
            return;
        }
        _sudeflect_entrypoint_0(arg0->position, 0.0f, arg0->scale * 100.0f, 2);
        func_80800538_chfreezy(arg0);
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            _sufreezy_entrypoint_4(arg0->unk0, 0x10);
            func_808006C0_chfreezy(arg0);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_80800190_chfreezy.s")
#else
// NONMATCHING: arg2 spilled at entry vs inside the case; extra move a0,s0; beq before sw ra
extern void _sufreezy_entrypoint_5(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_6(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_7(Unk80132ED0*, s32);
extern s32 _subaddielink_entrypoint_3(void*);
extern void func_808006C0_chfreezy(Actor*);

s32 func_80800190_chfreezy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v = arg2;

    switch (arg1)
    {
    case 0x3E:
        func_8080003C_chfreezy(arg0);
        _sufreezy_entrypoint_5(arg0->unk0, v);
        _sufreezy_entrypoint_4(arg0->unk0, 0x10);
        func_808006C0_chfreezy(arg0);
        break;
    case 0x3F:
        _sufreezy_entrypoint_6(arg0->unk0, v);
        break;
    case 0x40:
        func_8080003C_chfreezy(arg0);
        _sufreezy_entrypoint_7(arg0->unk0, v);
        _sufreezy_entrypoint_4(arg0->unk0, 0x10);
        actor_mark_delete(arg0);
        break;
    case 0x95:
        if (_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 1)) == 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/chfreezy_entrypoint_1.s")
#else
// NONMATCHING: v0/v1 and t6/t7/t8 swapped between the flag temp and the byte read

extern s32 D_80800748_chfreezy[];
extern void _chfreezy_entrypoint_2();
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern void func_80102190(Actor*, s32);
extern s32 actor_disableCollision(Actor*);
extern s32 event_sendToActor(Actor*, s32, s32);
extern void _sufreezy_entrypoint_3(Actor*);

void chfreezy_entrypoint_1(Actor* arg0, FreezyArg* arg1)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    u8 b;
    u32 v;

    v = *(u32*)((u8*)arg0 + 0x64) << 14 >> 31;
    if (v != 0)
    {
        return;
    }
    b = *(u8*)((u8*)arg0 + 0x74);
    if (b & 1)
    {
        *(u8*)((u8*)arg0 + 0x74) = b & 0xFFFE;
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800748_chfreezy);
        return;
    }
    if (v != 0)
    {
        return;
    }
    if (!((FreezyActor*)arg0)->unk78_2)
    {
        sp34 = arg1->unk0;
        sp30 = arg1->unk2;
        sp2C = arg1->unk4;
        *(u8*)((u8*)arg0 + 0x7B) |= 4;
        func_80102190(arg0, 1);
        actor_disableCollision(arg0);
        event_sendToActor(arg0, 3, 0);
        _sufreezy_entrypoint_3(arg0);
        _chbaddiesetup_entrypoint_5((s32)_chfreezy_entrypoint_2, (s32)arg0->unk0, 0, sp34, sp30, sp2C);
    }
}
#endif

extern Actor* func_80106790(Unk80132ED0*);
extern Actor* func_801084B0(s32, Actor**);
extern Actor* _chnewfreezy_entrypoint_0(Unk80132ED0*, s32, s32, s32);
extern u32 func_8010A848(Actor*);
extern void _subaddielink_entrypoint_1(s32*, s32);
extern void func_8080044C_chfreezy(Actor*, Actor*, s32);

void chfreezy_entrypoint_2(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* sp2C;
    Actor* ret;

    sp2C = func_80106790(arg0);
    ret = _chnewfreezy_entrypoint_0(sp2C->unk0, arg2, arg3, arg4);
    if (ret == 0)
    {
        ret = func_801084B0(0x363, &sp2C);
    }
    else
    {
        sp2C = func_80106790(arg0);
    }
    if (ret != 0)
    {
        _subaddielink_entrypoint_1((s32*)actor_getAdditionalMem(ret, 1), (s32)arg0);
        func_8080044C_chfreezy(ret, sp2C, arg1);
        ret->unk79_4 = func_8010A848(sp2C);
        func_8010A828(sp2C, 1);
    }
}

extern void ml_vec3f_copy(f32*, f32*);
extern void func_80103DFC(Actor*, f32*);
extern void func_808004B8_chfreezy(Actor*, Actor*, s32);

void func_8080044C_chfreezy(Actor* arg0, Actor* arg1, s32 arg2)
{
    if (arg0->unk0->unk24_22 == 0x2F6)
    {
        ml_vec3f_copy(arg0->rotation, arg1->rotation);
        func_80103DFC(arg1, arg0->position);
        func_808004B8_chfreezy(arg0, arg1, arg2);
    }
}

extern f32 func_800EC708(Unk80132ED0*);

void func_808004B8_chfreezy(Actor* arg0, Actor* arg1, s32 arg2)
{
    f32 a;
    f32 b;
    f32 c;

    if (arg0->unk0->unk24_22 == 0x2F6)
    {
        a = func_800EC708(arg1->unk0);
        b = func_800EC708(arg0->unk0);
        c = b / arg0->scale;
        arg0->unk50 = a / c;
        if (arg2 != 0)
        {
            arg0->scale = arg0->unk50;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_80800538_chfreezy.s")
#else
// NONMATCHING: temp registers in the bitfield update, pos spill slot sp+0x44 vs 0x48, .rodata vs R_ label
extern void func_800E3980(f32*);
extern void func_800F18FC(f32*, f32*, f32*);
extern void func_800EEBF0(f32*, f32*, f32);
extern void ml_vec3f_sum(f32*, f32*, f32*);
extern f32 rand_fBounded(f32, f32);
extern s32 func_800D9058(f32);
extern void _fxtwinkle_entrypoint_1(f32*, s32);

void func_80800538_chfreezy(Actor* arg0)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp54[2];
    f32* pos;
    s32 n;

    n = arg0->unk6C_0;
    if (n != 0)
    {
        arg0->unk6C_0 = n - 1;
    }
    if (arg0->unk7C_12 == 0)
    {
        return;
    }
    if (arg0->unk58 < 1.0f)
    {
        return;
    }
    if (arg0->unk6C_0 != 0)
    {
        return;
    }
    func_800E3980(sp68);
    pos = arg0->position;
    func_800F18FC(pos, sp68, sp54);
    n = 0;
    do
    {
        sp54[n] += rand_fBounded(0.0f, 160.0f) - 80.0f;
        n++;
    } while (n < 2);
    func_800EEBF0(sp5C, sp54, arg0->scale * 100.0f);
    ml_vec3f_sum(sp74, pos, sp5C);
    _fxtwinkle_entrypoint_1(sp74, 0x9E5);
    arg0->unk6C_0 = func_800D9058(rand_fBounded(0.5f, 0.8f));
}
#endif

void func_808006C0_chfreezy(Actor* arg0)
{
    _sufreezy_entrypoint_2(arg0);
    actor_mark_delete(arg0);
}
