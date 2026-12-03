#include "common.h"

extern void func_800ADFE0(s16);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _subaddielink_entrypoint_4(s32*);
extern u32 func_8010A828(Actor*, u32);
extern f32 ml_vec3f_distance(f32*, f32*);
extern void func_80800068_chnewfreezy(Actor*);
extern void func_808000D4_chnewfreezy(Actor*);
extern void func_808000AC_chnewfreezy(s32);
extern void _sufreezy_entrypoint_5(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_6(Unk80132ED0*, s32);
extern void _sufreezy_entrypoint_7(Unk80132ED0*, s32);
extern s32 _subaddielink_entrypoint_3(void*);
extern void actor_mark_delete(Actor*);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808012F8_chnewfreezy.s")
#else
// NONMATCHING: only temp register numbers differ ($t6/$t7/$t9 vs $t7/$t8/$t1)
typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x10];
    s8 unk5C;
    u8 pad5D[3];
} NewfreezyEntry;

f32 func_808012F8_chnewfreezy(Actor* arg0)
{
    NewfreezyEntry* e;
    f32 ret;
    f32 d;
    u32 i;

    e = actor_getAdditionalMem(arg0, 0);
    ret = 0.0f;
    i = 0;
    if ((arg0->unk6C_0 & 0x1FF) != 0)
    {
        do
        {
            if (e->unk5C != 3)
            {
                d = ml_vec3f_distance((f32*)((u8*)arg0 + 0x28), (f32*)e) + (25.0f * e->unk48);
                if (ret < d)
                {
                    ret = d;
                }
            }
            i++;
            e++;
        } while (i < (u32)(arg0->unk6C_0 & 0x1FF));
    }
    return ret;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/chnewfreezy_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808016B4_chnewfreezy.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/newfreezy/func_808017FC_chnewfreezy.s")
#else
// NONMATCHING: extra move a0,s0 before c.lt.s; arg2 spilled late instead of at entry
s32 func_808017FC_chnewfreezy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v = arg2;

    switch (arg1)
    {
    case 0x3E:
        if (0.75f < arg0->unk50)
        {
            func_80800068_chnewfreezy(arg0);
            _sufreezy_entrypoint_5(arg0->unk0, v);
            func_808000D4_chnewfreezy(arg0);
            func_808000AC_chnewfreezy((s32)arg0);
        }
        break;
    case 0x3F:
        _sufreezy_entrypoint_6(arg0->unk0, v);
        break;
    case 0x40:
        func_80800068_chnewfreezy(arg0);
        _sufreezy_entrypoint_7(arg0->unk0, v);
        func_808000D4_chnewfreezy(arg0);
        func_808000AC_chnewfreezy((s32)arg0);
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

extern ActorData D_80801978_chnewfreezy;
ActorData* chnewfreezy_entrypoint_1()
{
    return &D_80801978_chnewfreezy;
}
