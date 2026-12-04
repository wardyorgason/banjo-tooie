#include "su/coasterfly.h"

extern u8 D_80802280_sucoasterfly[];
void *actor_getAdditionalMem(Actor *, u32);
u32 character_getActiveIndex(void);
f32 func_800F5BF0(s32, f32 *);
void _suexpression_entrypoint_18(s32, s32);
Actor *func_80106790(Unk80132ED0 *);
s32 func_801021BC(Actor *, s32);
void func_808014AC_sucoasterfly(Actor *, s32);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/sucoasterfly_entrypoint_4.s")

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


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801108_sucoasterfly.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_808014AC_sucoasterfly.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801CD0_sucoasterfly.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/fly/func_80801E5C_sucoasterfly.s")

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

