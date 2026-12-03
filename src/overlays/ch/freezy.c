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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_80800080_chfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_80800190_chfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/chfreezy_entrypoint_1.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/freezy/func_80800538_chfreezy.s")

void func_808006C0_chfreezy(Actor* arg0)
{
    _sufreezy_entrypoint_2(arg0);
    actor_mark_delete(arg0);
}
