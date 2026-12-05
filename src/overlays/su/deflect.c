#include "common.h"

typedef struct {
    Unk80132ED0* unk0;
    s32 unk4;
    u32 unk8;
} SuDeflectNode;

typedef struct {
    s32 unk0;
    s32 unk4[8];
    s32 unk24;
} SuDeflectState;

typedef struct {
    struct Unk800E9E88_s** unk0;
    s32 unk4;
    u32 pad8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Unk800E9E88;

extern SuDeflectState B_80801020_sudeflect;

s32 func_800F6438(u32);
s32 func_80800630_sudeflect(s32);
s32 func_800F4E5C(s32, f32*, f32*, s32*, s32*);
s32 func_800F4D18(s32, s32, s32);
s32 character_getTransform(s32);
s32 func_800F6720();
s32 func_800F7700(u32, s32, f32*);
s32 func_800F52B8(s32, s32);
Unk800E9E88* func_800E9E88(s32);
Unk800E9E88* func_800E9EB4(s32);
Actor* func_80106790(Unk80132ED0*);
s32 event_sendToActor(Actor*, s32, s32);
void ml_vec3f_copy(f32*, f32*);
s32 func_800F0008(f32*, f32, f32*, f32);
s32 func_800F0064(f32*, f32, f32*);
s32 _sueggmisc_entrypoint_0(Unk80132ED0*);
s32* func_800BE3F8(f32*);
s32 func_800F4F34(s32, f32*, f32, f32);
void func_800A52E0(s32, f32, f32);
s32 func_800F4EC8(s32, f32*, f32, f32, f32);
void func_800A5298(s32, f32, f32, f32);
s32 func_808006A4_sudeflect(f32*, f32, f32);
s32 func_808007F4_sudeflect(f32*, f32, f32, f32);
s32 func_80800940_sudeflect(f32*, f32, f32);
s32 func_80800A98_sudeflect(f32*, f32, f32, f32);
s32 func_80800E44_sudeflect(f32*, f32, f32, f32, f32*, f32);
s32 func_80800ECC_sudeflect(void*, void*, f32*, f32);
s32 func_80800BEC_sudeflect(void*, void*);
s32 func_80800D14_sudeflect(void*, void*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/sudeflect_entrypoint_0.s")
#else
// NONMATCHING: B_80801020_sudeflect base is hoisted into $s1 in the prologue; mine materialises it later (extra lui/addiu), plus t-register numbering and one beqz vs beqzl
s32 sudeflect_entrypoint_0(f32* arg0, f32 arg1, f32 arg2, s32 arg3)
{
    s32 i;
    s32 ret;

    ret = 0;
    if (arg3 & 0x18)
    {
        B_80801020_sudeflect.unk24 = 0;
        B_80801020_sudeflect.unk0 = (Unk80132ED0*)func_800BE3F8(arg0);
    }
    if (arg3 & 2)
    {
        for (i = 0; i < 8; i++)
        {
            if (func_800F6438(i))
            {
                if (func_800F4F34(i, arg0, arg1, arg2))
                {
                    ret |= 2;
                    B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                    B_80801020_sudeflect.unk24++;
                }
            }
        }
    }
    if (arg3 & 4)
    {
        func_800A52E0((s32)arg0, arg1, arg2);
    }
    if (arg3 & 8)
    {
        if (func_808006A4_sudeflect(arg0, arg1, arg2))
        {
            ret |= 8;
        }
    }
    if (arg3 & 0x10)
    {
        if (func_80800940_sudeflect(arg0, arg1, arg2))
        {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.unk0 = NULL;
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/sudeflect_entrypoint_1.s")
#else
// NONMATCHING: B_80801020_sudeflect address materialised lazily instead of hoisted into $s1 in the prologue; sw zero,0x24(s1) lands in the jal delay slot; t-register numbering
s32 sudeflect_entrypoint_1(f32* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    s32 i;
    s32 ret;

    ret = 0;
    if (arg4 & 0x18)
    {
        B_80801020_sudeflect.unk24 = 0;
        B_80801020_sudeflect.unk0 = (Unk80132ED0*)func_800BE3F8(arg0);
    }
    if (arg4 & 2)
    {
        for (i = 0; i < 8; i++)
        {
            if (func_800F6438(i))
            {
                if (func_800F4EC8(i, arg0, arg1, arg2, arg3))
                {
                    ret |= 2;
                    B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                    B_80801020_sudeflect.unk24++;
                }
            }
        }
    }
    if (arg4 & 4)
    {
        func_800A5298((s32)arg0, arg1, arg2, arg3);
    }
    if (arg4 & 8)
    {
        if (func_808007F4_sudeflect(arg0, arg1, arg2, arg3))
        {
            ret |= 8;
        }
    }
    if (arg4 & 0x10)
    {
        if (func_80800A98_sudeflect(arg0, arg1, arg2, arg3))
        {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.unk0 = NULL;
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/sudeflect_entrypoint_2.s")
#else
// NONMATCHING: B_80801020_sudeflect address re-materialised (extra lui/addiu) instead of kept in $s1; s2/s3 swapped; prologue scheduling
s32 sudeflect_entrypoint_2(f32* arg0, f32* arg1, s32 arg2)
{
    f32 sp4C[3];
    s32 i;
    s32 ret;

    for (i = 0; i != 3; i++)
    {
        sp4C[i] = arg0[i] + (arg1[i] - arg0[i]) * 0.5f;
    }
    ret = 0;
    if (arg2 & 0x18)
    {
        B_80801020_sudeflect.unk24 = 0;
        B_80801020_sudeflect.unk0 = (Unk80132ED0*)func_800BE3F8(sp4C);
    }
    if (arg2 & 2)
    {
        for (i = 0; i < 8; i++)
        {
            if (func_800F6438(i))
            {
                if (func_800F4D18(i, (s32)arg0, (s32)arg1))
                {
                    ret |= 2;
                    B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                    B_80801020_sudeflect.unk24++;
                }
            }
        }
    }
    if (arg2 & 8)
    {
        if (func_80800BEC_sudeflect(arg0, arg1))
        {
            ret |= 8;
        }
    }
    if (arg2 & 0x10)
    {
        if (func_80800D14_sudeflect(arg0, arg1))
        {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.unk0 = NULL;
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/sudeflect_entrypoint_3.s")
#else
// NONMATCHING: only register allocation and instruction order differ (t8/t9/t0 vs t9/t0/t1); the address of B_80801020_sudeflect is computed later than the original's prologue
s32 sudeflect_entrypoint_3(f32* arg0, f32* arg1, f32* arg2, s32* arg3, s32 arg4)
{
    s32 i;
    s32 ret;

    ret = 0;
    if (arg4 & 2)
    {
        B_80801020_sudeflect.unk24 = 0;
        for (i = 0; i < 8; i++)
        {
            if (func_800F6438(i))
            {
                if (func_800F4E5C(i, arg0, arg1, arg2, arg3))
                {
                    ret |= 2;
                    B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                    B_80801020_sudeflect.unk24++;
                }
            }
        }
    }
    return ret;
}
#endif

void sudeflect_entrypoint_4(f32* arg0, f32* arg1)
{
    s32 i;
    s32 chr;

    for (i = 0; i < B_80801020_sudeflect.unk24; i++)
    {
        chr = B_80801020_sudeflect.unk4[i];
        if (func_80800630_sudeflect(chr))
        {
            func_800F7700(chr, (s32)arg0, arg1);
        }
    }
}

s32 func_80800630_sudeflect(s32 arg0)
{
    s32 var;

    if (func_800F6720())
    {
        return 1;
    }
    if (character_getTransform(arg0) == 0x11)
    {
        return 1;
    }
    var = func_800F52B8(arg0, 0);
    if (var == 1 || var == 0xB)
    {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/func_808006A4_sudeflect.s")
#else
// NONMATCHING: stack slots/frame size only (frame 104 vs 112; local Vec3f at sp+100 instead of sp+88)
s32 func_808006A4_sudeflect(f32* arg0, f32 arg1, f32 arg2)
{
    f32 sp58[3];
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    ml_vec3f_copy(sp58, arg0);
    sp58[1] += arg1;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if (_sueggmisc_entrypoint_0(cur))
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_800F0008(sp58, arg2, actor->position, 38.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, 0);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/func_808007F4_sudeflect.s")
#else
// NONMATCHING: FP register numbering only (original uses $f20/$f22/$f24 for args and $f26 for 38.0f; IDO assigns $f22/$f24/$f26 and $f20)
s32 func_808007F4_sudeflect(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if (_sueggmisc_entrypoint_0(cur))
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_80800E44_sudeflect(arg0, arg1, arg2, arg3, actor->position, 38.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, 0);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/func_80800940_sudeflect.s")
#else
// NONMATCHING: stack slot and register numbering only (local Vec3f at sp+104 vs sp+96; f20/f22 swapped; s4/s5 swapped). f32 sp60[4] is what gives the right 120-byte frame
s32 func_80800940_sudeflect(f32* arg0, f32 arg1, f32 arg2)
{
    f32 sp60[4];
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    ml_vec3f_copy(sp60, arg0);
    sp60[1] += arg1;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if ((cur->unk24_22) == 0x27A)
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_800F0008(sp60, arg2, actor->position, 40.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, -1);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}
#endif

s32 func_80800A98_sudeflect(f32* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if ((cur->unk24_22) == 0x27A)
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_80800E44_sudeflect(arg0, arg1, arg2, arg3, actor->position, 40.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, -1);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}

s32 func_80800BEC_sudeflect(void* arg0, void* arg1)
{
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if (_sueggmisc_entrypoint_0(cur))
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_80800ECC_sudeflect(arg0, arg1, actor->position, 38.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, 0);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}

s32 func_80800D14_sudeflect(void* arg0, void* arg1)
{
    s32* list;
    s32 next;
    Unk800E9E88* start;
    Unk800E9E88* end;
    Unk80132ED0* cur;
    Actor* actor;
    s32 count;

    list = (s32*)B_80801020_sudeflect.unk0;
    count = 0;
    next = *list;
    if (next != 0)
    {
        do
        {
            start = func_800E9E88(next);
            end = func_800E9EB4(*list);
            if (start < end)
            {
                do
                {
                    if (start->unk8_0)
                    {
                        cur = (Unk80132ED0*)start->unk0;
                        if ((cur->unk24_22) == 0x27A)
                        {
                            actor = func_80106790(cur);
                            if (!(actor->unk64_17))
                            {
                                if (func_80800ECC_sudeflect(arg0, arg1, actor->position, 40.0f))
                                {
                                    count++;
                                    event_sendToActor(actor, 5, -1);
                                }
                            }
                        }
                    }
                    start++;
                } while (start < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
    }
    return count;
}

s32 func_80800E44_sudeflect(f32* arg0, f32 arg1, f32 arg2, f32 arg3, f32* arg4, f32 arg5)
{
    f32 dy;

    dy = arg4[1] - arg0[1];
    if (arg1 < dy - arg5)
    {
        return 0;
    }
    if (dy + arg5 < arg2)
    {
        return 0;
    }
    return func_800F0064(arg0, arg3 + arg5, arg4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/deflect/func_80800ECC_sudeflect.s")
#else
// NONMATCHING: instruction scheduling and FP register numbers of the x/z sub.s/compare section only
s32 func_80800ECC_sudeflect(void* arg0, void* arg1, f32* arg2, f32 arg3)
{
    f32 dlo;
    f32 dhi;
    f32 min[3];
    f32 max[3];
    s32 i;

    ml_vec3f_copy(min, arg2);
    ml_vec3f_copy(max, arg2);
    for (i = 0; i < 3; i++) {
        min[i] -= arg3;
        max[i] += arg3;
    }
    if (((f32*)arg1)[1] <= min[1] || max[1] <= ((f32*)arg0)[1]) {
        return 0;
    }
    dlo = min[0] - ((f32*)arg1)[0];
    dhi = max[0] - ((f32*)arg0)[0];
    if (0.0f <= dlo || dhi <= 0.0f) {
        return 0;
    }
    dlo = min[2] - ((f32*)arg1)[2];
    dhi = max[2] - ((f32*)arg0)[2];
    if (0.0f <= dlo || dhi <= 0.0f) {
        return 0;
    }
    return 1;
}
#endif
