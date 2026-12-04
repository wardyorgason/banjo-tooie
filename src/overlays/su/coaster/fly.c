#include "su/coasterfly.h"

extern u8 D_80802280_sucoasterfly[];
void *actor_getAdditionalMem(Actor *, u32);
u32 character_getActiveIndex(void);
f32 func_800F5BF0(s32, f32 *);
void _suexpression_entrypoint_18(s32, s32);
Actor *func_80106790(Unk80132ED0 *);
s32 func_801021BC(Actor *, s32);
void func_808014AC_sucoasterfly(Actor *, s32);
void func_80802080_sucoasterfly(Actor *);
void func_80802128_sucoasterfly(Actor *);
extern void _subaddieDll_entrypoint_4(Actor *, u32);
s32 func_800F20BC(f32, f32, f32);
s32 func_80101E14(Actor *, f32);
f32 func_8010CD28(Actor *);
s32 _subaddiejoy_entrypoint_6(Actor *, s32);
void func_80801CD0_sucoasterfly(Actor *, s32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_max_f(f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 func_80107C00(void);
s32 _suexpression_entrypoint_1(u8);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
s32 func_8010C500(Actor *);
s32 _suchase_entrypoint_1(Actor *);
s32 _sueggmisc_entrypoint_0(Unk80132ED0 *);
void _suegg_entrypoint_19(Actor *, f32 *);
f32 time_getDelta(void);
void ml_vec3f_apply_scale(f32[3], f32);
f32 ml_vec3f_magnitude(f32 *);
void ml_vec3f_set_length(f32[3], f32);
void func_800F5D70(s32, f32 *);
f32 ml_vec3f_magnitude_sq(f32[3]);
void character_getCoords(s32, f32[3]);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_clear(f32[3]);
s32 _glhittableDll_entrypoint_10(s32);
s32 _glhittableDll_entrypoint_9(s32);
s32 _glhittableDll_entrypoint_6(s32);
s32 _glhittableDll_entrypoint_8(s32);
s32 func_800F70EC(s32);
s32 func_800F6C1C(s32);
s32 ml_max_i(s32, s32);
void func_80109600(Actor *, Unk80132ED0 *);
void func_800EC370(Unk80132ED0 *, s16[3]);
void _chfreezy_entrypoint_1(Actor *, void *);
void _chflamer_entrypoint_1(Actor *, Unk80132ED0 *, void *);
s32 func_8010A430(Actor *);
f32 func_800F5F24(u32);
void func_800EB860(s32, s32);
f32 func_800EC708(Unk80132ED0 *);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void func_800EB874(void);
void func_8010D930(s32, s32, f32 *, s32 *);
void _subaddiejoy_entrypoint_10(Actor *, f32, f32);
extern void func_80108EF4(void);
extern void _chbaddiesetup_entrypoint_10(void);
extern u8 D_80802294_sucoasterfly[];

typedef struct {
    u8 pad0[0x10];
    u32 pad10 : 12;
    u32 unk10_19 : 1;
    u32 pad10b : 19;
} FlyMem2;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} FlyActor;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} FlyDataEntry;

FlyDataEntry *_sucoasterflydata_entrypoint_1(s32);

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10;
    u8 unk11_4 : 4;
    u8 unk11_0 : 4;
} FlyMem;

typedef struct {
    u32 pad0 : 29;
    u32 unk2 : 1;
    u32 pad3 : 2;
} FlyFlags;

void *sucoasterfly_entrypoint_0(void)
{
    return D_80802280_sucoasterfly;
}

u32 *func_80100074(Actor *, u32, u32);
s32 _sucoasterflydata_entrypoint_0(Actor *);
void _subaddierouteDll_entrypoint_3(Actor *, void *, f32 *);
s32 func_80801FE4_sucoasterfly(Actor *, f32 *, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_1.s")
#else
// NONMATCHING: local float slot only (sp+0x24 vs sp+0x20)
s32 sucoasterfly_entrypoint_1(Actor *arg0, s32 arg1)
{
    f32 sp20;
    u8 *mem;

    mem = (u8 *)func_80100074(arg0, 0, arg1 + 0x1C);
    ((FlyMem *)mem)->unk11_4 = _sucoasterflydata_entrypoint_0(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    *(f32 *)(mem + 0xC) = 0.0f;
    sp20 = arg0->position[1] - 400.0f;
    func_80801FE4_sucoasterfly(arg0, &sp20, 50.0f, -1500.0f);
    *(s16 *)(mem + 0x18) = (s16)(s32)(arg0->position[1] - sp20);
    return 1;
}
#endif

void sucoasterfly_entrypoint_2(Actor* arg0)
{
    func_80802128_sucoasterfly(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_3.s")

void *_sucoasterflydata_entrypoint_2(s32, s32 *);
void _suexpression_entrypoint_13(void *, f32 *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_4.s")
#else
// NONMATCHING: branch-likely vs plain branch + nop layout, andi 0xF0 vs 0xFFF0, scheduling of the 0x8F stores (same behaviour)
s32 sucoasterfly_entrypoint_4(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];
    s32 sp20;

    switch (arg1) {
    case 1:
        func_808014AC_sucoasterfly(arg0, 1);
        return 1;
    case 2:
        if (arg0->unk70_10 == 0xB) {
            return 1;
        }
        if (!_subaddieDll_entrypoint_3(arg0) && !func_80107070(arg0, 1)) {
            _subaddiefade_entrypoint_3(arg0);
            func_808014AC_sucoasterfly(arg0, 0xF);
            *(u8 *)((u8 *)arg0 + 0x64) &= ~1;
        }
        return 1;
    case 0x8F:
        if (arg2) {
            return 1;
        }
        *(u8 *)((u8 *)arg0 + 0x77) = (*(u8 *)((u8 *)arg0 + 0x77) & 0xF0) | 1;
        *(u8 *)((u8 *)arg0 + 0x64) |= 2;
        func_808014AC_sucoasterfly(arg0, 3);
        return 1;
    case 0x29:
        func_80802080_sucoasterfly(arg0);
        return 1;
    case 0x2A:
        func_80802128_sucoasterfly(arg0);
        return 1;
    case 0x4D:
        _subaddieDll_entrypoint_4(arg0, 0);
        if (func_80107070(arg0, 3)) {
            return 1;
        }
        return 0;
    case 0x94:
        if (actor_getAdditionalMem(arg0, 1) == NULL) {
            return 0;
        }
        sp24[2] = 0.0f;
        _suexpression_entrypoint_13(actor_getAdditionalMem(arg0, 1), &sp24[1], &sp24[0]);
        func_80101010(&sp24[0]);
        return 1;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        return 1;
    case 0x38:
        func_80101074(_sucoasterflydata_entrypoint_2(((FlyMem *)actor_getAdditionalMem(arg0, 0))->unk11_4, &sp20));
        return sp20;
    }
    return 0;
}
#endif

void func_80800EF0_sucoasterfly(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (arg1->unk24_22 == 0 && actor->unk70_10 == 6)
    {
        func_808014AC_sucoasterfly(actor, 7);
    }
}

void func_80800F44_sucoasterfly(Unk80132ED0 *arg0, s32 arg1)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (actor->unk70_10 != 0xA && !((FlyFlags *)((u8 *)actor + 0x78))->unk2)
    {
        if (func_801021BC(actor, 0xA))
        {
            func_808014AC_sucoasterfly(actor, 0xA);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80800FA8_sucoasterfly.s")
#else
// NONMATCHING: only extra argument-home stores (sw a0,64(sp)/sw a1,68(sp)) and register choice differ
void func_80800FA8_sucoasterfly(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    Actor *actor;
    f32 sp30[3];
    f32 sp20[4];

    actor = func_80106790(arg1);
    if (_sueggmisc_entrypoint_0(arg1))
    {
        _suegg_entrypoint_19(func_80106790(arg1), sp30);
        ml_vec3f_apply_scale(sp30, 1.0f / time_getDelta());
        if (ml_vec3f_magnitude(sp30) > 400.0f)
        {
            ml_vec3f_set_length(sp30, 400.0f);
        }
    }
    else
    {
        if (arg1->unk24_22 == 0)
        {
            func_800F5D70((u32)*(u16 *)((u8 *)arg1 + 0x1A) >> 5, sp30);
            if (ml_vec3f_magnitude_sq(sp30) < 100.0f)
            {
                character_getCoords((u32)*(u16 *)((u8 *)arg1 + 0x1A) >> 5, sp20);
                ml_getdiff_vec3f(sp30, actor->position, sp20);
                ml_vec3f_set_length(sp30, 200.0f);
                sp30[1] += 150.0f;
            }
        }
        else
        {
            ml_vec3f_clear(sp30);
        }
    }
    func_808014AC_sucoasterfly(actor, 0xB);
    ml_vec3f_add((f32 *)((u8 *)actor + 0x28), sp30);
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801108_sucoasterfly.s")
#else
// NONMATCHING: frame size (104 vs 96), stack slot offsets, register choice and branch encoding differ
void func_80801108_sucoasterfly(Unk80132ED0 *arg0, Unk80132ED0 *arg1, s32 arg2)
{
    Actor *actor;
    s32 hit10;
    s32 hit9;
    s32 hit6;
    s32 sp4C;
    s32 isTwo;
    s32 idx;
    u8 *p;
    s32 pos;
    s16 sp38[3];
    f32 sp34;
    f32 sp30;

    actor = func_80106790(arg0);
    hit10 = _glhittableDll_entrypoint_10(arg2);
    hit9 = _glhittableDll_entrypoint_9(arg2);
    hit6 = _glhittableDll_entrypoint_6(arg2);
    idx = (u32)*(u16 *)((u8 *)arg1 + 0x1A) >> 5;
    if ((arg1->unk24_22 != 0) || (func_800F70EC(idx) && func_800F6C1C(idx)) ||
        (_glhittableDll_entrypoint_8(arg2) == 0))
    {
        if (hit6 == 0)
        {
            if ((hit9 == 0) && (arg1->unk24_22 != 0))
            {
                return;
            }
        }
        if (hit9 <= 0)
        {
            hit9 = 1;
        }
        pos = hit6;
        p = (u8 *)actor + hit6;
        *(u8 *)(p + 0x5C) = ml_max_i(0, *(u8 *)(p + 0x5C) - (100 / hit9));
        isTwo = (pos == 2);
        if (isTwo != 0)
        {
            sp4C = (*(u8 *)(p + 0x5C) == 0);
        }
        else
        {
            sp4C = 0;
        }
        if (hit9 != 0)
        {
            if (isTwo != 0)
            {
                func_80109600(actor, arg1);
                if (arg1->unk24_22 == 0x26D)
                {
                    _chflamer_entrypoint_1(actor, arg1, p);
                }
            }
            else if (pos == 1)
            {
                func_80109600(actor, arg1);
                if (arg1->unk24_22 == 0x26E)
                {
                    func_800EC370(arg1, sp38);
                    _chfreezy_entrypoint_1(actor, sp38);
                }
            }
        }
        if ((*(u8 *)(p + 0x5C) == 0) || (pos != 0))
        {
            if (*(u8 *)(p + 0x5C) != 0)
            {
                pos--;
                isTwo = (pos == 2);
                p--;
            }
            if (pos != 2)
            {
                *(u8 *)(p + 0x5C) = 0x63;
            }
            if (isTwo && hit10 != 0 && func_8010A430(actor))
            {
                sp34 = func_800F5F24(character_getActiveIndex());
                func_800EB860((s32)&func_80108EF4, (s32)actor);
                sp30 = func_800EC708(arg0) + actor->position[1];
                _chbaddiesetup_entrypoint_5((s32)&_chbaddiesetup_entrypoint_10, hit10 + 2,
                                            *(s32 *)&actor->position[0], *(s32 *)&sp30,
                                            *(s32 *)&actor->position[2], *(s32 *)&sp34);
                func_800EB874();
            }
            if (pos == 0)
            {
                func_80800EF0_sucoasterfly(actor->unk0, arg1);
            }
            else if (pos == 1)
            {
                func_80800F44_sucoasterfly(actor->unk0, arg1);
            }
            else if (isTwo)
            {
                func_80800FA8_sucoasterfly(actor->unk0, arg1);
            }
        }
        if (sp4C != 0)
        {
            func_8010D930(1, actor->unk70_0, actor->position, (s32 *)D_80802294_sucoasterfly);
            _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808014AC_sucoasterfly.s")
#else
// NONMATCHING: float spill slots sp2C/sp28 land 8 bytes higher (0x34/0x30); jump table rodata label
extern s32 rand_iBounded(s32, s32);
extern void ml_vec3f_to_vec3s(s16[3], f32[3]);
extern void ml_vec3s_to_vec3f(f32[3], s16[3]);
extern f32 func_80102D78(Actor *, f32 *);
extern s32 actor_disableCollision(Actor *);
extern void func_80102424(Actor *, s32);
extern void _subaddieDll_entrypoint_4(Actor *, u32);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
extern s32 _sucoasterflydata_entrypoint_3(s32);
extern s32 _sucoasterflydata_entrypoint_4(s32);
extern s32 _sucoasterflydata_entrypoint_5(s32);
extern s32 D_808022AC_sucoasterfly[];
void func_80801A80_sucoasterfly(Actor *);

void func_808014AC_sucoasterfly(Actor *arg0, s32 arg1)
{
    u8 *mem;
    u8 *data;
    s32 prev;
    f32 sp38[3];
    f32 sp2C;
    f32 sp28;

    mem = actor_getAdditionalMem(arg0, 0);
    data = (u8 *)_sucoasterflydata_entrypoint_1(((FlyMem *)mem)->unk11_4);
    prev = arg0->unk70_10;
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 1:
        arg0->unk58 = *(s16 *)(data + 0x24);
        *(f32 *)(mem + 0xC) = 0.0f;
        break;
    case 2:
        *(f32 *)(mem + 0xC) = 0.0f;
        ((FlyActor *)arg0)->unk24 = 0.0f;
        break;
    case 3:
        arg0->unk58 = *(s16 *)(data + 0x26);
        sp2C = func_80107C00();
        *(f32 *)(mem + 0xC) = rand_iBounded(_sucoasterflydata_entrypoint_3(((FlyMem *)mem)->unk11_4), _sucoasterflydata_entrypoint_4(((FlyMem *)mem)->unk11_4)) * sp2C;
        break;
    case 4:
        arg0->unk54 = func_8010CD28(arg0);
        sp2C = func_80107C00();
        *(f32 *)(mem + 0xC) = _sucoasterflydata_entrypoint_3(((FlyMem *)mem)->unk11_4) * sp2C;
        ((FlyActor *)arg0)->unk24 = 0.0f;
        break;
    case 5:
        ml_vec3f_to_vec3s((s16 *)(mem + 0x12), arg0->position);
        break;
    case 6:
        if (prev != 5) {
            ml_vec3f_to_vec3s((s16 *)(mem + 0x12), arg0->position);
        }
        func_80801A80_sucoasterfly(arg0);
        arg0->unk54 = func_80102D78(arg0, (f32 *)&arg0->actorData[0]);
        *(u8 *)(mem + 0x11) |= 8;
        sp28 = func_80107C00();
        ((FlyActor *)arg0)->unk24 = *(f32 *)(mem + 0xC) = _sucoasterflydata_entrypoint_5(((FlyMem *)mem)->unk11_4) * sp28;
        break;
    case 7:
        *(f32 *)(mem + 0xC) = 0.0f;
        break;
    case 8:
        ml_vec3s_to_vec3f(sp38, (s16 *)(mem + 0x12));
        arg0->unk54 = func_80102D78(arg0, sp38);
        *(u8 *)(mem + 0x11) &= ~8;
        sp2C = func_80107C00();
        *(f32 *)(mem + 0xC) = _sucoasterflydata_entrypoint_3(((FlyMem *)mem)->unk11_4) * sp2C;
        ((FlyActor *)arg0)->unk24 = 0.0f;
        break;
    case 9:
        sp2C = func_80107C00();
        *(f32 *)(mem + 0xC) = _sucoasterflydata_entrypoint_4(((FlyMem *)mem)->unk11_4) * (sp2C * 1.2f);
        break;
    case 10:
        break;
    case 11:
        *(f32 *)((u8 *)arg0 + 0x34) = 0.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk70_4 = 0;
        arg0->unk64_25 = 0;
        arg0->unk64_24 = 0;
        arg0->unk70_25 = arg0->unk70_4;
        arg0->unk64_30 = 0;
        arg0->unk64_31 = arg0->unk64_30;
        arg0->unk14 &= ~0x80000;
        arg0->unk74_0 = 2;
        actor_disableCollision(arg0);
        func_80801CD0_sucoasterfly(arg0, 2);
        break;
    case 12:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808022AC_sucoasterfly);
        break;
    }
}
#endif

void func_8080181C_sucoasterfly(Actor *arg0)
{
    FlyMem *mem;
    f32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = ((mem->unkC < ((FlyActor *)arg0)->unk24) ? ml_max_f(((FlyActor *)arg0)->unk24, 10.0f) : mem->unkC) * 0.1f;
    ((FlyActor *)arg0)->unk24 = func_800F15F8(((FlyActor *)arg0)->unk24, mem->unkC, func_80107C00() * temp);
}

f32 _subaddiejoy_entrypoint_9(Actor *, f32 *, s32);

void func_808018BC_sucoasterfly(Actor *arg0)
{
    FlyMem *mem;
    f32 sp28;
    f32 sp24;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        sp24 = _subaddiejoy_entrypoint_9(arg0, NULL, 0);
    } else {
        sp24 = 1.0f;
    }
    sp28 = (mem->unkC < ((FlyActor *)arg0)->unk24 ? ml_max_f(((FlyActor *)arg0)->unk24, 10.0f) : mem->unkC) * 0.1f;
    ((FlyActor *)arg0)->unk24 = func_800F15F8(((FlyActor *)arg0)->unk24, mem->unkC * sp24, func_80107C00() * sp28);
}

f32 func_80801E5C_sucoasterfly(Actor *);
void func_808018BC_sucoasterfly(Actor *);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
f32 ml_clamp_f(f32, f32, f32);
s32 func_8010B990(Actor *, s32);
void func_80102924(Actor *, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808019A0_sucoasterfly.s")
#else
// NONMATCHING: only the two constant loads' schedule differs (lui/ori pairs swapped around sll)
void func_808019A0_sucoasterfly(Actor *arg0)
{
    f32 sp24;
    s32 sp20;

    sp24 = func_80801E5C_sucoasterfly(arg0);
    if (arg0->unk64_29) {
        sp20 = 0x404027;
    } else {
        sp20 = 0x504327;
    }
    func_808018BC_sucoasterfly(arg0);
    ml_vec3f_getVecFromYaw((f32 *)((u8 *)arg0 + 0x28), *(f32 *)((u8 *)arg0 + 0x48), *(f32 *)((u8 *)arg0 + 0x24));
    *(f32 *)((u8 *)arg0 + 0x2C) = ml_clamp_f(sp24 - arg0->position[1], -300.0f, 300.0f);
    if ((func_8010B990(arg0, sp20) & 0x24) && !arg0->unk64_29) {
        func_80102924(arg0, arg0->rotation[1] + 180.0f);
        func_808014AC_sucoasterfly(arg0, 2);
    }
}
#endif

void func_80801A80_sucoasterfly(Actor *arg0)
{
    func_800F5BF0(character_getActiveIndex(), (f32 *)arg0->actorData);
}

s32 func_801072A8(Actor *);
s32 _subaddierouteDll_entrypoint_4(Actor *);
s32 func_8010C9B0(f32 *, u32);
s32 func_8010C500(Actor *);
s32 _suchase_entrypoint_1(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801AB0_sucoasterfly.s")
#else
// NONMATCHING: only branch-likely vs plain branch and delay-slot filling around the 0x78 test
typedef struct {
    u32 pad0 : 28;
    u32 unk3 : 1;
    u32 pad4 : 3;
} FlyByte78;

s32 func_80801AB0_sucoasterfly(Actor *arg0)
{
    if (!arg0->unk64_30) {
        return 0;
    }
    if (arg0->unk64_29) {
        return 1;
    }
    if (func_801072A8(arg0)) {
        return 0;
    }
    if (((FlyByte78 *)((u8 *)arg0 + 0x78))->unk3) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9B0(arg0->position, 0x578)) {
        return 0;
    }
    if (!func_8010C500(arg0)) {
        return 0;
    }
    if (!_suchase_entrypoint_1(arg0)) {
        return 0;
    }
    func_808014AC_sucoasterfly(arg0, 4);
    return 1;
}
#endif

s32 func_80801B90_sucoasterfly(Actor *arg0)
{
    s32 ret;

    ret = 0;
    if (arg0->unk64_29)
    {
        return 0;
    }
    if (!func_8010C500(arg0))
    {
        ret = 1;
    }
    if (!ret && !_suchase_entrypoint_1(arg0))
    {
        ret++;
    }
    if (ret)
    {
        func_808014AC_sucoasterfly(arg0, ((FlyMem2 *)actor_getAdditionalMem(arg0, 0))->unk10_19 ? 7 : 1);
    }
    return ret;
}

void func_80801C44_sucoasterfly(Actor *arg0, s32 arg1)
{
    FlyDataEntry *data;

    data = _sucoasterflydata_entrypoint_1(((FlyMem *)actor_getAdditionalMem(arg0, 0))->unk11_4);
    if (data[arg1].unk4 != 0)
    {
        if (func_80101E14(arg0, data[arg1 + 1].unk2 * 0.00390625f))
        {
            func_80801CD0_sucoasterfly(arg0, arg1);
        }
    }
}

extern u8 D_808022BC_sucoasterfly[];
extern void func_8010D640(f32 *);
extern f32 ml_vec3f_distance_sq(f32[3], f32[3]);
extern f32 rand_fBounded(f32, f32);
extern void func_800C4B64(f32);
extern void func_800C4B7C(s32);
extern void func_800C4B70(s32);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} FlyDataEntry2;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801CD0_sucoasterfly.s")
#else
// NONMATCHING: stack slot offsets (0x38/0x24/0x20 vs 0x3C/0x20/0x1C), register choice,
// .rodata vs R_8080227x labels and add.s operand order differ
void func_80801CD0_sucoasterfly(Actor *arg0, s32 arg1)
{
    FlyDataEntry *data;
    FlyDataEntry2 *d2;
    f32 sp28[3];

    data = _sucoasterflydata_entrypoint_1(((FlyMem *)actor_getAdditionalMem(arg0, 0))->unk11_4);
    if (data[arg1].unk4 == 0)
    {
        return;
    }
    func_8010D640(sp28);
    if (ml_vec3f_distance_sq(sp28, arg0->position) >= 9000000.0f)
    {
        return;
    }
    d2 = (FlyDataEntry2 *)data;
    func_800C4B64(rand_fBounded(-0.05f, 0.05f) + d2[arg1 + 1].unk0 * 0.00390625f);
    func_800C4B7C(data[arg1].unk4);
    func_800C4B70(data[arg1].unk6);
    _subaddieaudioquick_entrypoint_2(arg0, sp28, (s32 *)D_808022BC_sucoasterfly);
}
#endif

s32 func_80801DD0_sucoasterfly(Actor *arg0)
{
    if (func_800F20BC(arg0->rotation[1], func_8010CD28(arg0), 20.0f) && _subaddiejoy_entrypoint_6(arg0, 1) == 1)
    {
        if (func_801021BC(arg0, 5))
        {
            func_808014AC_sucoasterfly(arg0, 5);
        }
        else
        {
            func_808014AC_sucoasterfly(arg0, 6);
        }
        return 1;
    }
    return 0;
}

extern void func_8008FE94(s32, f32 *);
extern s32 func_80104544(Actor *);
extern f32 func_8010473C(Actor *, s32);
extern s32 func_800CC338(f32 *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801E5C_sucoasterfly.s")
#else
// NONMATCHING: frame size (72 vs 64), stack slots, register choice, add.s operand order
// and bne+b vs beql around the -1 test differ
f32 func_80801E5C_sucoasterfly(Actor *arg0)
{
    f32 sp30[3];
    f32 sp28;
    f32 temp;
    u8 *mem;
    s32 idx;

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29)
    {
        func_8008FE94(5, sp30);
        return sp30[1] + 100.0f;
    }
    if (func_80104544(arg0))
    {
        temp = func_8010473C(arg0, 0) + *(s16 *)(mem + 0x18);
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] = temp;
        idx = func_800CC338(sp30, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
        if (idx == -1)
        {
            return arg0->position[1];
        }
        return temp;
    }
    if (func_80801FE4_sucoasterfly(arg0, &sp28, 50.0f, -(*(s16 *)(mem + 0x18) + 400.0f)))
    {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] = *(s16 *)(mem + 0x18) + sp28;
        idx = func_800CC338(sp30, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
        if (idx == -1)
        {
            return arg0->position[1];
        }
        return *(s16 *)(mem + 0x18) + sp28;
    }
    return arg0->position[1];
}
#endif

s32 func_80801FE4_sucoasterfly(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_vec3f_copy(sp28, arg0->position);
    sp34[1] += arg2;
    sp28[1] += arg3;
    if (func_800BEF00(sp34, sp28, sp1C, arg0->unk14))
    {
        *arg1 = sp28[1];
        return 1;
    }
    return 0;
}

void func_80802080_sucoasterfly(Actor *arg0)
{
    s32 pad;
    FlyDataEntry *data;

    data = _sucoasterflydata_entrypoint_1(((FlyMem *)actor_getAdditionalMem(arg0, 0))->unk11_4);
    if (actor_getAdditionalMem(arg0, 1) == NULL && _suexpression_entrypoint_1(data->unk2))
    {
        _suexpression_entrypoint_7(arg0, 1, data->unk2);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 40.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 2000);
    }
}

void func_80802128_sucoasterfly(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_8080215C_sucoasterfly(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != NULL)
    {
        _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
    }
}

f32 *sucoasterfly_entrypoint_5(Actor *arg0)
{
    return (f32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x1C);
}

void sucoasterfly_entrypoint_6()
{
    func_80101870();
}

