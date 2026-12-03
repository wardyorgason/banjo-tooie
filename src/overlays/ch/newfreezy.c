#include "common.h"

extern void func_800ADFE0(s16);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _subaddielink_entrypoint_4(s32*);
extern u32 func_8010A828(Actor*, u32);

void func_80800000_chnewfreezy()
{
    _sufreezy_entrypoint_1();
}

void func_80800020_chnewfreezy(Actor* arg0)
{
    Actor* a;
    s16 v;

    a = arg0;
    v = a->unk0->unk10;
    if (v != 0)
    {
        func_800ADFE0(v);
        a->unk0->unk10 = 0;
    }
}

void func_80800068_chnewfreezy(Actor* arg0)
{
    Actor* p;

    p = actor_getAdditionalMem(arg0, 1);
    p = (Actor*)_subaddielink_entrypoint_4((s32*)p);
    func_8010A828(p, ((u32)*(u8*)((u8*)arg0 + 0x79)) >> 4);
}

void func_808000AC_chnewfreezy(s32 arg0)
{
    _sufreezy_entrypoint_2();
    actor_disableCollision(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808000D4_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808002C0_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800824_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800974_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800AA4_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800BFC_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800D28_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_80800E74_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808011A8_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808012F8_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/chnewfreezy_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808016B4_chnewfreezy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808017FC_chnewfreezy.s")

extern ActorData D_80801978_chnewfreezy;
ActorData* chnewfreezy_entrypoint_1()
{
    return &D_80801978_chnewfreezy;
}
