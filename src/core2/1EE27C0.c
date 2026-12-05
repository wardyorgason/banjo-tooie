#include "core2/1EE27C0.h"

extern s32 D_801245D0;
extern s32 D_801245E4;
extern s32 D_801245F8;
extern s32 D_8012464C;
extern s32 D_8012461C;

typedef struct {
    s16 unk0;
    u8 pad[14];
} Unk801245A0;

extern Unk801245A0 D_801245A0[];

void* func_80108ED0(void)
{
    return &D_801245D0;
}

void* func_80108EDC(void)
{
    return &D_801245E4;
}

void* func_80108EE8(void) 
{
    return &D_801245F8;
}

void func_80109538(Actor*, f32*, Unk80132ED0*, s32);
s32 func_801099D0(f32*, f32, s32, s32, s32, s32);
void func_80109748(f32*, s32, s32, s32, f32, s32, s32, s32);
s32 _subaddiecustomhits_entrypoint_4(Actor*, f32*, s32);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
void func_80103DFC(Actor*, f32*);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void ml_vec3f_copy(f32*, f32*);

s32 func_80108EF4(Prop* arg0, s32 arg1)
{
    return arg0->PropID == 0x23A;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_80108F08.s")
#else
// NONMATCHING: -O0 code: frame 0xA0 vs 0x98 (two unused slots), stack slot offsets, registers, branch direction of the first test, clamp scheduling
extern s32 D_8012460C[];
s32 _glhittableDll_entrypoint_10(s32);
s32 _glhittableDll_entrypoint_7(s32);
s32 _glhittableDll_entrypoint_9(s32);
s32 _glhittableDll_entrypoint_6(s32);
s32 _glhittableDll_entrypoint_8(s32);
s32 func_800F70EC(s32);
void func_800EC398(Unk80132ED0*, f32*);
void _chbounce_entrypoint_3(f32);
void _chbounce_entrypoint_2(f32);
void func_80109600(Actor*, Unk80132ED0*);
void _chflamer_entrypoint_1(Actor*, Unk80132ED0*);
void _chfreezy_entrypoint_1(Actor*, s16*);
s32 func_8010A430(Actor*);
void func_800EB860(s32 (*)(Prop*, s32), Actor*);
void _chbaddiesetup_entrypoint_10(void);
f32 func_800EC708(Unk80132ED0*);
s32 _gccubesearch_entrypoint_16(s32*, s32*, s16**, s32, s32);
void func_800EB874(void);
void func_800C4B7C(s32);
void _subaddiejoy_entrypoint_10(Actor*, f32, f32);

void func_80108F08(Unk80132ED0* arg0, Unk80132ED0* arg1, s32 arg2)
{
    Actor* actor;
    s32 s98;
    s32 s94;
    s32 s90;
    s32 s8C;
    ActorData* adata;
    s32 s80;
    f32 s78;
    f32 sp6C[3];
    s16 sp64[3];
    f32 s60;
    f32 sp54[3];
    s32 sp50;
    s16* sp4C;
    s32 sp40[3];
    f32 s3C;
    u8* p28;

    actor = func_80106790(arg0);
    s98 = _glhittableDll_entrypoint_10(arg2);
    s94 = _glhittableDll_entrypoint_7(arg2);
    s90 = _glhittableDll_entrypoint_9(arg2);
    s8C = _glhittableDll_entrypoint_6(arg2);
    adata = actor_getActorData(actor);
    if (arg1->unk24_22 == 0) {
        s80 = arg1->unk18_5;
        if (func_800F70EC(s80) == 0 || func_800F6C1C(s80) == 0) {
            if (_glhittableDll_entrypoint_8(arg2) != 0) {
                return;
            }
        }
    }
    if (s8C == 0) {
        if (s90 == 0 && arg1->unk24_22 != 0) {
            return;
        }
        if (s90 <= 0) {
            s90 = 1;
        }
    }
    if (s90 != 0) {
        s32 dmg;
        s32 r;

        if (func_80102FA0(adata, 0x80000020)) {
            dmg = s90;
        } else {
            dmg = 100 / s90;
        }
        r = actor->unk5C[s8C] - dmg;
        if (r < 0) {
            r = 0;
        }
        actor->unk5C[s8C] = r;
        if ((u8)r != 0) {
            if (s90 >= 2) {
                s94 = s94 / 2;
            }
        }
    }
    if (s94 != 0) {
        func_800EC398(arg1, sp6C);
        s78 = func_800F1DF4(sp6C, actor->position);
        _chbounce_entrypoint_3(s78);
        _chbounce_entrypoint_2(s78);
        if (actor->unk64_25) {
            _chbounce_entrypoint_5(s94 + 0xA, (s32)actor);
        } else {
            _chbounce_entrypoint_5(s94 + 5, (s32)actor);
        }
    }
    if (s90 == 0) {
        return;
    }
    p28 = (u8*)actor + s8C;
    switch (s8C) {
    case 2:
        if (func_80102FA0(adata, 0x2000000)) {
            func_80109600(actor, arg1);
        }
        break;
    case 1:
        if (func_80102FA0(adata, 0x1000000)) {
            func_80109600(actor, arg1);
        }
        break;
    }
    if (func_80102FA0(adata, 0x80020000)) {
        if (arg1->unk24_22 == 0x26D) {
            _chflamer_entrypoint_1(actor, arg1);
        }
    }
    if (func_80102FA0(adata, 0x200)) {
        if (arg1->unk24_22 == 0x26E) {
            func_800EC370(arg1, sp64);
            _chfreezy_entrypoint_1(actor, sp64);
        }
    }
    if (p28[0x5C] == 0 || (s8C != 0 && func_80102FA0(adata, 0x10000))) {
        if (p28[0x5C] != 0) {
            s8C--;
            p28--;
        }
        if (s8C != 2) {
            p28[0x5C] = 0x63;
        }
        if (s8C == 2 && s98 != 0 && func_8010A430(actor)) {
            s60 = func_8010CD28(actor) + 180.0f;
            ml_vec3f_to_vec3i(sp40, actor->position);
            if (arg0->unk4) {
                func_800DBEFC((void*)arg0->unk4, 0xE, sp54);
            }
            func_800EB860(func_80108EF4, actor);
            if (arg0->unk4 && !(sp54[0] == 0.0f && sp54[1] == 0.0f && sp54[2] == 0.0f)) {
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, s98 + 2, ((s32*)sp54)[0], ((s32*)sp54)[1], ((s32*)sp54)[2], *(s32*)&s60);
            } else if (func_80102FA0(adata, 0x81000000) &&
                       _gccubesearch_entrypoint_16(sp40, &sp50, &sp4C, 3, (s32)(func_800EC708(arg0) * 4.0f))) {
                ml_vec3s_to_vec3f(sp54, sp4C);
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, s98 + 2, ((s32*)sp54)[0], ((s32*)sp54)[1], ((s32*)sp54)[2], *(s32*)&s60);
            } else {
                s3C = func_800EC708(arg0) + actor->position[1];
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, s98 + 2, ((s32*)actor->position)[0], *(s32*)&s3C, ((s32*)actor->position)[2], *(s32*)&s60);
            }
            func_800EB874();
        }
        func_800EB210(arg0, arg1, s8C);
    }
    if (s8C == 0) {
        return;
    }
    if (s94 == 0) {
        return;
    }
    func_800C4B7C(actor->unk6C_9 == 0x31E ? 0x41F : 0x415);
    func_8010D930(1, actor->unk70_0, actor->position, D_8012460C);
    if (func_80102FA0(adata, 0x2000000) || func_80102FA0(adata, 0x1000000)) {
        _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
    }
}
#endif

void func_801094E0(f32* arg0, f32 arg1)
{
    func_800BBCB8(arg0, arg0, arg1, 3, &D_8012461C);
}

void* func_80109518(void)
{
    return &D_8012464C;
}

s16 func_80109524(s32 arg0)
{
    return D_801245A0[arg0].unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_80109538.s")
#else
// NONMATCHING: frame 0x40 vs 0x38 (stack slots) and flag-branch direction
void func_80109538(Actor* arg0, f32* arg1, Unk80132ED0* arg2, s32 arg3)
{
    f32 sp2C[3];
    s32 flag;
    s32 r;

    if (_subaddiecustomhits_entrypoint_4(arg0, sp2C, 0) == 0)
    {
        ml_vec3f_copy(sp2C, arg1);
    }
    flag = 0;
    if (arg2 != 0)
    {
        if ((*(u32*)((u8*)arg2 + 0x24) >> 22) != 0)
        {
            flag = 1;
        }
        else
        {
            flag = 0;
        }
    }
    if (arg3 != 0)
    {
        r = func_800B53A4(0xA);
        func_800BA3FC(r, func_80109524(flag));
        func_800BABB8(r, sp2C, sp2C, 1.0f, (s32*)func_80109518());
    }
    func_801094E0(sp2C, 1.0f);
}
#endif

void func_80109600(Actor* arg0, Unk80132ED0* arg1)
{
    f32 sp1C[3];

    func_80103DFC(arg0, sp1C);
    func_80109538(arg0, sp1C, arg1, 1);
}

void func_8010963C(Actor* arg0, f32* arg1, Unk80132ED0* arg2)
{
    func_80109538(arg0, arg1, arg2, 1);
}

void func_8010965C(Actor* arg0)
{
    f32 sp2C[3];
    s32 r;

    if (_subaddiecustomhits_entrypoint_4(arg0, sp2C, 0) != 0)
    {
        r = func_800B53A4(0xA);
        func_800BA3FC(r, func_80109524(2));
        func_800BABB8(r, sp2C, sp2C, 1.0f, (s32*)func_80109518());
    }
}

void func_801096C8(Actor* arg0, Unk80132ED0* arg1)
{
    f32 sp1C[3];

    func_80103DFC(arg0, sp1C);
    func_80109538(arg0, sp1C, arg1, 0);
}

void func_80109704(f32* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    func_80109748((f32*)((u8*)arg0 + 4), arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

extern s32 D_80124688[];
extern void func_800B4470(f32 *, f32 *, s32 *, s32, f32, f32, s32, s32, s32);
extern f32 rand_fBounded(f32, f32);
extern s32 rand_iBounded(s32, s32);

void func_80109748(f32* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    f32 vec2[3];
    f32 vec[3];
    s32 i;

    vec[0] = arg0[0];
    vec[2] = arg0[2];
    for (i = 0; i < arg1; i++)
    {
        vec[1] = arg0[1] + rand_fBounded((f32)arg2, (f32)arg3);
        vec2[1] = rand_fBounded(4.0f, 10.0f);
        vec2[0] = rand_fBounded(-8.0f, 8.0f);
        vec2[2] = rand_fBounded(-8.0f, 8.0f);
        func_800B4470(vec, vec2, D_80124688, 1, arg4, 50.0f, arg5, rand_iBounded(arg6, arg7), 0);
    }
}

typedef struct {
    u8 pad0[0xC];
    void *unkC;
} Unk801098D0;

s32 func_801098D0(f32 *, f32, Unk801098D0 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_801098D0.s")
#else
// NONMATCHING: frame 8 bytes too big, register numbers, add.s operand order
s32 func_801098D0(f32 *arg0, f32 arg1, Unk801098D0 *arg2)
{
    f32 vec[3];
    f32 out[3];
    f32 dist;
    Unk801098D0 *r;
    s32 res;
    s32 ret;
    u8 *p;

    p = (u8 *)arg2;
    if (arg2->unkC != 0)
    {
        r = ((Unk801098D0 * (*)())arg2->unkC)(arg0);
        if (r->unkC != 0)
        {
            res = ((s32 (*)())r->unkC)(arg2, arg0, *(s32 *)&arg1, out, (*(u32 *)(p + 0x18) << 27) >> 28);
            ret = 0;
            if (res != 0)
            {
                p[0x19] = (p[0x19] & 0xFFE1) | ((res << 1) & 0x1E);
                ret = 1;
            }
            return ret;
        }
    }
    dist = func_800EC75C(arg2, vec) + arg1;
    ml_vec3f_subtract(vec, arg0);
    ret = 0;
    if (ml_vec3f_magnitude_sq(vec) < dist * dist)
    {
        ret = 1;
    }
    return ret;
}
#endif

typedef struct {
    Unk80132ED0* unk0;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 unk8_3 : 1;
    u32 unk8_2 : 1;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Unk80109CC4_Item;

typedef struct {
    u8 pad0[0x10];
    s32 (*unk10)(Unk80132ED0*, Unk80132ED0*);
} Unk80109CC4_Cb;

typedef union {
    f32 f;
    s32 i;
} Unk80109CC4_F32Bits;

s16** func_800BE444(f32*);
s32 func_800CB854(s32*);
Unk80109CC4_Item* func_800E9E88(s16*);
Unk80109CC4_Item* func_800E9EB4(s16*);
s32 _glhittableDll_entrypoint_1(Unk80132ED0*, Unk80132ED0*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_801099D0.s")
#else
// NONMATCHING: the spilled list pointer is at sp+76 instead of sp+72; operand order of the actor==arg5 compare
s32 func_801099D0(f32* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s16** list;
    Unk80109CC4_Item* p;
    Unk80109CC4_Item* end;
    Unk80109CC4_Cb* cb;
    Unk80132ED0* obj;
    Actor* actor;
    u32 mask;
    s32 ret;

    ret = 0;
    list = func_800BE444(arg0);
    if (func_800CB854(NULL) != 0)
    {
        mask = 1 << (func_800CB854(NULL) + 0x1F);
    }
    else
    {
        mask = 0;
    }
    while (*list != 0)
    {
        p = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; p < end; p++)
        {
            if (p->unk8_4 == 0)
            {
                continue;
            }
            if (p->unk8_0 == 0)
            {
                continue;
            }
            obj = p->unk0;
            if ((Unk80132ED0*)arg5 == obj)
            {
                continue;
            }
            if (obj->unk28_9 == 0)
            {
                continue;
            }
            if ((*(u16*)((u8*)obj + 0x18) & 1) == 0)
            {
                continue;
            }
            if (obj->unk14 == 0)
            {
                continue;
            }
            if (obj->unk14 == 0xFFFF)
            {
                continue;
            }
            actor = func_80106790(obj);
            if (actor->unk64_17)
            {
                continue;
            }
            if ((*(u16*)((u8*)actor + 0x66) & mask) != 0)
            {
                continue;
            }
            if (arg3 != 0)
            {
                if (((s32 (*)(Actor*, s32))arg3)(actor, arg4) == 0)
                {
                    continue;
                }
            }
            if (func_801098D0(arg0, arg1, (Unk801098D0*)obj) == 0)
            {
                continue;
            }
            cb = (Unk80109CC4_Cb*)func_800EC3C4(obj);
            if (cb->unk10 != 0)
            {
                if (cb->unk10(obj, (Unk80132ED0*)arg5) == 0)
                {
                    continue;
                }
            }
            ret = 1;
            if (_glhittableDll_entrypoint_1((Unk80132ED0*)arg5, obj) == 0)
            {
                func_800EB210(obj, (Unk80132ED0*)arg5, arg2);
            }
        }
        list++;
    }
    return ret;
}
#endif

void func_80109BEC(f32* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    func_801099D0(arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_80109C20(f32* arg0, f32 arg1, s32 arg2, s32 arg3)
{
    func_801099D0(arg0, arg1, arg2, arg3, 0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_80109C4C.s")
#else
// NONMATCHING: register numbers and one spill slot (hi at 40(sp) vs 44(sp))
s32 func_801099D0(f32*, f32, s32, s32, s32, s32);

void func_80109C4C(f32* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, Unk80132ED0* arg5, s32 arg6)
{
    u32 hi;

    hi = *(u32*)((u8*)arg5 + 0x24) >> 22;
    *(u16*)((u8*)arg5 + 0x24) = (arg6 << 6) | (*(u16*)((u8*)arg5 + 0x24) & 0x3F);
    func_801099D0(arg0, arg1, arg2, arg3, arg4, arg5);
    *(u16*)((u8*)arg5 + 0x24) = (hi << 6) | (*(u16*)((u8*)arg5 + 0x24) & 0x3F);
}
#endif

f32 func_800F0C68(s32, f32*, f32, f32);
s32 func_800F0BD0(f32*, f32*, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_80109CC4.s")
#else
// NONMATCHING: f32 arg spilled (swc1/lw) instead of mfc1 -> frame 0x60 vs 0x50, register numbers
s32 func_80109CC4(f32* arg0, f32 arg1, Unk80132ED0* arg2)
{
    s16** list;
    Unk80109CC4_Item* p;
    Unk80109CC4_Item* end;
    Unk80109CC4_Cb* cb;
    Unk80109CC4_F32Bits bits;
    Unk80132ED0* obj;
    Actor* actor;
    u32 mask;
    s32 ret;

    ret = 0;
    list = func_800BE444(arg0);
    mask = 0;
    if (func_800CB854(NULL) != 0)
    {
        mask = 1 << (func_800CB854(NULL) + 0x1F);
    }
    while (*list != 0)
    {
        p = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; p < end; p++)
        {
            if (p->unk8_4 == 0)
            {
                continue;
            }
            if (p->unk8_0 == 0)
            {
                continue;
            }
            obj = p->unk0;
            if (obj == arg2)
            {
                continue;
            }
            if (obj->unk28_9 == 0)
            {
                continue;
            }
            if ((*(u16*)((u8*)obj + 0x18) & 1) == 0)
            {
                continue;
            }
            if (obj->unk14 == 0)
            {
                continue;
            }
            if (obj->unk14 == 0xFFFF)
            {
                continue;
            }
            if ((*(u32*)((u8*)arg2 + 0x24) >> 22) == (*(u32*)((u8*)obj + 0x24) >> 22))
            {
                continue;
            }
            actor = func_80106790(obj);
            if (actor->unk64_17)
            {
                continue;
            }
            if ((*(u16*)((u8*)actor + 0x66) & mask) != 0)
            {
                continue;
            }
            bits.f = arg1;
            if (func_801098D0(arg0, bits.f, (Unk801098D0*)obj) == 0)
            {
                continue;
            }
            cb = (Unk80109CC4_Cb*)func_800EC3C4(obj);
            if (cb->unk10 != 0)
            {
                if (cb->unk10(obj, arg2) == 0)
                {
                    continue;
                }
            }
            ret = 1;
            *(u8*)((u8*)actor + 0x73) |= 2;
            if (_glhittableDll_entrypoint_1(arg2, obj) == 0)
            {
                func_800EB210(obj, arg2, 1);
            }
        }
        list++;
    }
    return ret;
}
#endif

s32 func_80109EE0(Actor* arg0, s32 arg1)
{
    return arg0->unk64_0 & arg1;
}

void func_80109EEC(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 = arg1;
}

void func_80109EF4(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 &= ~arg1;
}

void func_80109F08(Actor* arg0, s32 arg1)
{
    arg0->unk64_0 |= arg1;
}

void func_80109F18(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, EVENT_3E_ACTOR_TOUCHED, arg1);
    if (arg1) {}
}

void func_80109F40(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x3F, arg1);
    if (arg1) {}
}

void func_80109F68(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x40, arg1);
    if (arg1) {}
}

void func_80109F90(s32 arg0, s32 arg1)
{
    func_8010114C(arg0, 0x41, arg1);
    if (arg1) {}
}

void func_80109FB8(Unk80132ED0* arg0, Unk80132ED0* arg1)
{
    func_80106790(arg1)->unk3C = arg0;
    if (arg1) {}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_80109FE8.s")
#else
// NONMATCHING: register numbers only in the clear-bit path (t8/t9 vs t9/t0)
void func_80109FE8(Actor* arg0, s32 arg1)
{
    u8* p;

    if (arg1 != 0)
    {
        p = (u8*)arg0->unk0;
        p[0x1B] &= ~1;
    }
    else
    {
        p = (u8*)arg0->unk0;
        p[0x1B] |= 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_8010A01C.s")
#else
// NONMATCHING: frame 0xC8 vs 0xD0, registers, branch-likely, .rodata vs D_801264B0
s32 func_8010A01C(f32* arg0, f32* arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 dir[3];
    f32 one[3];
    f32 copy[3];
    f32 diff[3];
    s16** list;
    Unk80109CC4_Item* p;
    Unk80109CC4_Item* end;
    Unk80132ED0* obj;
    Actor* actor;
    f32* vec;
    f32 best;
    f32 d;
    f32 norm;
    u32 mask;
    Unk80132ED0* ret;
    s32 n;

    list = func_800BE444(arg0);
    mask = 0;
    if (func_800CB854(NULL) != 0)
    {
        mask = 1 << (func_800CB854(NULL) + 0x1F);
    }
    ml_vec3f_copy(dir, arg1);
    norm = func_800F0C68((s32)arg0, dir, arg2, arg3);
    best = 100000000.0f;
    ret = 0;
    while (*list != 0)
    {
        p = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; p < end; p++)
        {
            if (p->unk8_4 == 0)
            {
                continue;
            }
            if (p->unk8_0 == 0)
            {
                continue;
            }
            obj = p->unk0;
            if (arg4 + 1 != 0 && arg4 != (s32)(*(u32*)((u8*)obj + 0x24) >> 22))
            {
                continue;
            }
            if (obj->unk28_9 == 0)
            {
                continue;
            }
            if (obj->unk14 == 0)
            {
                continue;
            }
            if (obj->unk14 == 0xFFFF)
            {
                continue;
            }
            if ((*(u16*)((u8*)obj + 0x18) & 1) == 0)
            {
                continue;
            }
            actor = func_80106790(obj);
            if (actor->unk94_17 == 0)
            {
                continue;
            }
            if (actor->unk64_17)
            {
                continue;
            }
            if ((*(u16*)((u8*)actor + 0x66) & mask) != 0)
            {
                continue;
            }
            n = event_sendToActor(actor, 0xA2, 0);
            if (n > 0)
            {
                vec = (f32*)func_80101080();
            }
            else
            {
                vec = one;
                func_80103DFC(actor, vec);
                n = 1;
            }
            for (; n != 0; n--)
            {
                ml_vec3f_copy(copy, vec);
                ml_getdiff_vec3f(diff, copy, arg0);
                d = ml_vec3f_magnitude_sq(diff);
                if (d < best)
                {
                    if (func_800F0BD0(diff, dir, arg2, norm))
                    {
                        best = d;
                        ret = obj;
                    }
                }
                vec += 3;
            }
        }
        list++;
    }
    return (s32)ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_8010A2FC.s")
#else
// NONMATCHING: frame 8 bytes too big, registers, dead move v1, .rodata label
void func_8010A2FC(Actor *arg0, f32 *arg1, f32 *arg2)
{
    f32 vec[3];
    f32 *p;
    f32 best;
    f32 d;
    s32 i;

    i = event_sendToActor(arg0, 0xA2, 0);
    if (i > 0)
    {
        p = func_80101080();
        best = 100000000.0f;
        for (i = i - 1; i != 0; i--)
        {
            ml_vec3f_copy(vec, p);
            d = ml_vec3f_distance_sq(vec, arg2);
            if (d < best)
            {
                ml_vec3f_copy(arg1, vec);
                best = d;
            }
            p += 3;
        }
    }
    else
    {
        func_800EC75C(arg0->unk0, arg1);
    }
}
#endif

void func_8010A3E8(Actor* arg0, f32 arg1)
{
    arg0->unk92 = (s16)(256.0f * arg1);
}

f32 func_8010A40C(Actor* arg0)
{
    return (f32)arg0->unk92 * 0.00390625f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE27C0/func_8010A430.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only; code identical
extern u8 D_8012762C;
s32 func_8010A430(Actor* arg0)
{
    if (func_80102F74(arg0, 0x8000)) {
        return 1;
    }
    switch (D_8012762C) {
    case 19:
        return rand_percentChance(1.0f);
    case 16:
        return rand_percentChance(0.8999938965f);
    case 15:
        return rand_percentChance(0.799987793f);
    case 18:
        return rand_percentChance(0.6999969482f);
    case 20:
        return rand_percentChance(0.5999908447f);
    case 21:
        return rand_percentChance(0.5f);
    case 22:
        return rand_percentChance(0.3999938965f);
    case 23:
        return rand_percentChance(0.299987793f);
    case 24:
        return rand_percentChance(0.1999969482f);
    case 25:
        return rand_percentChance(0.09999084473f);
    case 26:
        return rand_percentChance(0.8999938965f);
    case 17:
    default:
        return 1;
    }
}
#endif

s32 actor_disableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,0);
}

s32 actor_enableCollision(Actor* arg0)
{
    return actor_setCollision(arg0,1);
}

s32 actor_setCollision(Actor* arg0, s32 arg1)
{
    s32 currentState;

    currentState = actor_getCollision(arg0);
    if (arg1 != 0)
    {
        arg0->unk0->unk28_9 = 1;
    }
    else
    {
        arg0->unk0->unk28_9 = 0;
    }
    return currentState;
}

u32 actor_getCollision(Actor* arg0)
{
    return arg0->unk0->unk28_9;
}

void func_8010A624(Actor* arg0)
{
    arg0->unk0->unk0->unkA_3 = 0;
}

void func_8010A63C(Actor* arg0)
{
    arg0->unk0->unk0->unkA_3 = 1;
}

u32 func_8010A654(Actor* arg0, s32 arg1)
{
    s32 returnVal;
    returnVal = arg0->unk0->unk0->unkA_3;
    if (arg1 != 0)
    {
        arg0->unk0->unk0->unkA_3 = 1;
    }
    else
    {
        arg0->unk0->unk0->unkA_3 = 0;
    }
    return returnVal;
}

u32 func_8010A698(Actor* arg0)
{
    return arg0->unk0->unk0->unkA_3;
}

s32 func_8010A6B0(Actor* arg0, s32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    if (func_800F4B4C(arg1) == 0)
    {
        return 0;
    }
    func_800F57F0(arg1, &sp28);
    func_80103DFC(arg0, &sp34);
    if (func_800C6A7C(sp28, sp34, sp1C, 0x4A0021) != 0)
    {
        return 0;
    }
    return 1;
}
