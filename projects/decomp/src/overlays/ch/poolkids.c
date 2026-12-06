#include "ch/poolkids.h"

extern ActorData D_808013F0_chpoolkids;
extern ActorData D_80801438_chpoolkids;
extern ActorData D_80801480_chpoolkids;

extern s32 D_808012B0_chpoolkids;
extern s32 D_808012D8_chpoolkids;
extern s32 D_808012F8_chpoolkids;
extern s32 D_80801318_chpoolkids;
extern s32 D_80801340_chpoolkids;
extern s32 D_80801360_chpoolkids;
extern s32 D_808014C8_chpoolkids;
extern s32 D_808014D8_chpoolkids;
extern f32 D_80801508_chpoolkids;
extern f32 D_80801514_chpoolkids;
extern s32 D_80801520_chpoolkids;
extern u32 D_8080152C_chpoolkids;
extern u32 D_8080153C_chpoolkids;
extern u32 D_8080154C_chpoolkids;
extern u32 D_8080155C_chpoolkids;
extern u32 D_8080156C_chpoolkids;
extern u32 D_8080157C_chpoolkids;

extern s32 D_808015A0_chpoolkids[3];
extern f32 D_808015EC_chpoolkids[3];

extern s32 D_808014E8_chpoolkids;
extern s32 D_808014F8_chpoolkids;
extern s32 D_80801594_chpoolkids;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14[3];
    /* 0x1A */ s16 unk1A[3];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28[3];
    /* 0x2E */ s16 unk2E[3];
} ChPoolKidsData;

s32 _gcmapsects_entrypoint_5(s32);
s32 func_800E3DC0(s16*, s16*);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _chpoolkids_entrypoint_3(void);
void _glidmake_entrypoint_2(s32, s32, s16*, s16*);

void* func_800B2768(s32);
void _dbmorph_entrypoint_3(void*, unkStruct80103CB8*, s32, s32, f32*);

void func_808006F8_chpoolkids(Actor*);
void func_808007F0_chpoolkids(Actor*, s32, s32);
void func_808011A8_chpoolkids(Actor*);
void func_80800884_chpoolkids(Actor*);
void func_808008DC_chpoolkids(Actor*);
void func_80800944_chpoolkids(Actor*, f32);
void func_80800AA0_chpoolkids(Actor*);
void func_80800B38_chpoolkids(Actor*);
void func_80800D74_chpoolkids(Actor*);

ActorData* chpoolkids_entrypoint_0()
{
    return &D_808013F0_chpoolkids;
}
ActorData* chpoolkids_entrypoint_1()
{
    return &D_80801438_chpoolkids;
}
ActorData* chpoolkids_entrypoint_2()
{
    return &D_80801480_chpoolkids;
}

void func_80800024_chpoolkids(Actor* arg0)
{
    u32 temp_v0;

    temp_v0 = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[6] = temp_v0;
    _subaddiesect_entrypoint_2(arg0, temp_v0, 1);
}

void func_80800058_chpoolkids(Actor* arg0)
{
    s32 pad;
    f32 temp_f0;

    if (func_80104248(arg0) != NULL)
    {
        if (func_801022E4(arg0) == 0x2B9)
        {
            temp_f0 = func_80101F24(arg0);
            (f32)arg0->actorData[5] = func_80013970(ml_map_f(temp_f0, 0.75f, 0.99f, 0.0f, 180.0f));
            if ((temp_f0 > 0.33f) && (temp_f0 < 0.52f))
            {
                arg0->unk74_0 = 2;
            }
            else
            {
                arg0->unk74_0 = 1;
            }
        }
        else
        {
            arg0->unk74_0 = 1;
            (f32)arg0->actorData[5] = 0;
        }
    }
    func_8008FB58(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012B0_chpoolkids, 5);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 2:
        func_80800AA0_chpoolkids(arg0);
        return;
    case 3:
        func_80800AA0_chpoolkids(arg0);
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            _glcutDll_entrypoint_17();
            return;
        }
    default:
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012D8_chpoolkids, 4);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808014C8_chpoolkids, (s32)&D_808012F8_chpoolkids, 4);
        func_80800AA0_chpoolkids(arg0);
        return;
    case 6:
        func_808008DC_chpoolkids(arg0);
        func_80800944_chpoolkids(arg0, 0.55f);
        break;
    }
}

void func_80800290_chpoolkids(Actor* arg0)
{
    func_8008FB58(arg0->position, 60.0f, 60.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801318_chpoolkids, 5);
        func_80800B38_chpoolkids(arg0);
        return;
    case 2:
        func_80800B38_chpoolkids(arg0);
        return;
    case 4:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801340_chpoolkids, 4);
        func_80800B38_chpoolkids(arg0);
        return;
    case 5:
        arg0->actorData[4] = arg0->unk70_10;
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808014D8_chpoolkids, &D_80801360_chpoolkids, 4);
        func_80800B38_chpoolkids(arg0);
        return;
    case 6:
        func_80800884_chpoolkids(arg0);
        func_808008DC_chpoolkids(arg0);
        func_80800944_chpoolkids(arg0, 0.9f);
    default:
        return;
    }
}

void _gcdialogcamera_entrypoint_3(f32*, f32);

typedef struct {
    s16 a;
    s16 b;
} PoolKidsArg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/poolkids/func_808003DC_chpoolkids.s")
#else
// NONMATCHING: stack slot offsets only (sp40/sp2C/sp30 locals sit 4-8 bytes higher than the original)

s32 func_808003DC_chpoolkids(Actor* arg0, s32 arg1, PoolKidsArg arg2)
{
    s32 sp4C;
    f32 sp40[2];
    f32 f;
    s32 sp3C;
    unkStruct80103CB8* sp30;
    void* sp2C;
    s32 temp_v0;

    switch (arg1)
    {
    case 0x2E:
        func_808007F0_chpoolkids(arg0, arg2.a, arg2.b);
        break;
    case 0xC:
        sp4C = flag_getValue(FLAG_166_UNK);
        temp_v0 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
        if ((sp4C != 0) && (temp_v0 != 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1022U, 6U, arg0->position, 0xA0U);
            return 3;
        }
        if (sp4C != 0)
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1021U, 6U, arg0->position, 0xA0U);
            return 3;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1020U, 6U, arg0->position, 0xA0U);
        return 3;
    case 0x1F:
        f = ((f32*)arg0->actorData)[5];
        sp3C = *(s32*)&arg2;
        sp40[1] = f;
        sp40[0] = f;
        sp2C = func_800B2768(*(s32*)&arg2);
        sp30 = func_80103CB8(arg0, sp3C);
        _dbmorph_entrypoint_3(sp2C, sp30, func_800B2840(sp3C), 1, sp40);
        func_801015D0(arg0);
        break;
    case 0x49:
        if (arg0->unk6C_9 != 0x3A3)
        {
            return 0;
        }
        if (_glcutDll_entrypoint_19(0x2AU) != 0)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1FU, 0x2830U);
            break;
        }
        if (_glcutDll_entrypoint_19(0x29U) != 0)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x2AU, 0x2830U);
            break;
        }
        return 0;
    case 0x95:
        func_808006F8_chpoolkids(arg0);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3((arg0->unk6C_9 == 0x3A3) ? (f32*)&D_808014E8_chpoolkids : (f32*)&D_808014F8_chpoolkids, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800618_chpoolkids(Actor* arg0)
{
    func_80102424(arg0, 6);
    switch (arg0->unk6C_9)
    {
    case 0x3A3:
        ml_vec3f_copy(arg0->position, &D_80801508_chpoolkids);
        break;
    case 0x3A4:
        ml_vec3f_copy(arg0->position, &D_80801514_chpoolkids);
        func_801020DC(arg0, 0);
        func_80101DAC(arg0, 0);
        break;
    }
    if (_glcutDll_entrypoint_20() == 0)
    {
        ml_translateAngleDist(arg0->position, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 200.0f));
    }
    func_80103014(arg0);
}

void func_808006F8_chpoolkids(Actor* arg0)
{
    s32 sp24;
    s32 sp20;
    s32 sp1C;

    sp1C = 0;
    sp24 = flag_getValue(FLAG_166_UNK);
    sp20 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    if (_glcutDll_entrypoint_20() != 0) {
        func_80800618_chpoolkids(arg0);
    }
    else if ((_glcutDll_entrypoint_19(0x2AU) != 0) || (_glcutDll_entrypoint_19(0x29U) != 0))
    {
        sp1C = 1;
    }
    else if ((sp24 != 0) && (sp20 == 0))
    {
        func_80102424(arg0, 4);
    }
    else if ((sp24 == 0) && (sp20 != 0))
    {
        func_80102424(arg0, 5);
    }
    else if ((sp24 != 0) && (sp20 != 0))
    {
        func_80800618_chpoolkids(arg0);
    }
    if (sp1C != 0)
    {
        flag_setValueFalse(FLAG_168_UNK);
        flag_setValueFalse(FLAG_1CE_UNK);
    }
}

void func_808007F0_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x1020:
    case 0x1021:
        _capod_entrypoint_14();
        _glcutDll_entrypoint_17();
        return;
    case 0x1022:
        func_800D0C78(0x22U, 1U, 0U);
        arg0->unk58 = 4.5f;
        func_80102424(arg0, 3);
        return;
    default:
        func_80102424(arg0, arg0->actorData[4]);
        return;
    }
}

void func_80800884_chpoolkids(Actor* arg0)
{
    f32 sp1C[3];

    if (_glcutDll_entrypoint_20() == 0)
    {
        func_8010D600(sp1C);
        arg0->unk54 = func_80102D78(arg0, sp1C);
        func_80102BF8(arg0, 0.15f, 4.0f, 120.0f);
    }
}

void func_808008DC_chpoolkids(Actor* arg0)
{
    timer_reachedZero(&arg0->unk58);
    if (arg0->unk58 <= 0.0f)
    {
        _fxripple_entrypoint_0(3, arg0->position);
        arg0->unk58 = rand_fBounded(0.6f, 1.2f);
    }
}

void func_80800944_chpoolkids(Actor* arg0, f32 arg1)
{
    f32 sp34[3];
    s32 temp_v0;

    if (func_80101E14(arg0, arg1) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        _subaddieaudioquick_entrypoint_2(arg0, sp34, &D_80801520_chpoolkids);
        _fxripple_entrypoint_0(3, sp34);
        _fxsplash25d_entrypoint_0(sp34);
        temp_v0 = _fxsplash_entrypoint_2(sp34, 35.0f);
        func_800BA930(temp_v0, -0x15E, 0x12C, -0x15E, 0x15E, 0x1F4, 0x15E);
        func_800BA22C(temp_v0, 6);
        func_800BA930(temp_v0, -0x96, 0x1F4, -0x96, 0x96, 0x320, 0x96);
        func_800BA22C(temp_v0, 6);
        sp34[1] -= 30.0f;
        temp_v0 = _fxairbub_entrypoint_1(sp34, 20.0f, arg0->position[1], 1.0f);
        func_800BA930(temp_v0, -0x3C, -0xFA, -0x3C, 0x3C, -0x96, 0x3C);
        func_800BA22C(temp_v0, 4);
    }
}

void func_80800AA0_chpoolkids(Actor* arg0)
{
    f32* temp_s1;

    temp_s1 = arg0->position;
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080152C_chpoolkids, 0.4f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080153C_chpoolkids, 0.18f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080154C_chpoolkids, 0.73f);
    _subaddieaudioquick_entrypoint_3(arg0, temp_s1, &D_8080155C_chpoolkids, 0.77f);
}

void func_80800B38_chpoolkids(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_8080156C_chpoolkids, &D_8080157C_chpoolkids);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/poolkids/func_80800B68_chpoolkids.s")
#else
// NONMATCHING: instruction order / delay-slot filling around the first _subaddieaudioloop_entrypoint_5 call, plus one redundant bnez the original emits twice
void func_80800B68_chpoolkids(Actor* arg0)
{
    ChPoolKidsData* sp;
    s32 var;
    s32 sp34;
    s32 sp30;
    s32 sp2C;

    sp = actor_getAdditionalMem(arg0, 0);
    if (_gcmapsects_entrypoint_5(sp->unk0) == 0)
    {
        return;
    }
    var = sp->unk10 == 0;
    if (var || (arg0->unk5F != 0))
    {
        _subaddieaudioloop_entrypoint_5(arg0, (s32)(arg0->position), var, -1, &D_80801594_chpoolkids);
    }
    switch (sp->unk2)
    {
    case 1:
        sp34 = timer_reachedZero(&sp->unk4);
        sp->unkC = func_800F12D4(sp->unk4, 0.0f, 4.0f, 1.0f, 0.0f);
        if (sp34 != 0)
        {
            sp->unk10 = 1;
            sp->unk2 = 0;
        }
        break;
    case 2:
        sp30 = timer_reachedZero(&sp->unk4);
        func_808011A8_chpoolkids(arg0);
        func_800BF744(3, 1);
        sp->unk20 = func_800F12D4(sp->unk4, 0.0f, 2.1f, 1.0f, 0.0f);
        if (sp30 != 0)
        {
            sp->unk24 = 1;
            sp->unk2 = 0;
        }
        break;
    }
    if ((sp->unk10 != 0) && (sp->unk24 != 0))
    {
        return;
    }
    sp2C = func_800BEA88(1);
    if (sp2C == 0)
    {
        return;
    }
    if ((sp->unk24 == 0) && (func_800E3DC0(sp->unk28, sp->unk2E) != 0))
    {
        _glid_entrypoint_0(sp2C, 1, _chpoolkids_entrypoint_3, arg0->unk0);
    }
    if ((sp->unk10 == 0) && (func_800E3DC0(sp->unk14, sp->unk1A) != 0))
    {
        _glid_entrypoint_0(sp2C, 2, _chpoolkids_entrypoint_3, arg0->unk0);
    }
}
#endif

s32 func_80800D3C_chpoolkids(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95)
    {
        func_80800D74_chpoolkids(arg0);
        return 1;
    }
    return 0;
}

void func_80800D74_chpoolkids(Actor* arg0)
{
    ChPoolKidsData* sp;
    s32 sp28;
    s32 sp24;
    s32 sp20;

    sp = actor_getAdditionalMem(arg0, 0);
    sp28 = flag_getValue(FLAG_166_UNK);
    sp24 = flag_getValue(FLAG_167_PHYSICAL_HFP_DrainedHotPool);
    sp->unk0 = _gcmapsects_entrypoint_4(arg0->position);
    sp->unk2 = 0;
    sp->unk4 = 0.0f;
    sp->unk8 = 0.0f;
    sp->unk20 = 0.0f;
    sp->unkC = 0.0f;
    if (_glcutDll_entrypoint_20() != 0)
    {
        sp28 = 1;
        sp24 = 1;
    }
    if (sp28 != 0)
    {
        sp->unkC = 1.0f;
    }
    if (sp24 != 0)
    {
        sp->unk20 = 1.0f;
    }
    if (_glcutDll_entrypoint_19(0x2AU) != 0)
    {
        sp->unk2 = 1;
        sp->unkC = 0.0f;
        sp->unk4 = 4.0f;
        sp->unk8 = 4.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    else if (_glcutDll_entrypoint_19(0x29U) != 0)
    {
        sp->unk2 = 2;
        sp->unk20 = 0.0f;
        sp->unk4 = 6.0f;
        sp->unk8 = 6.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    sp->unk10 = (sp->unkC == 1.0f) ? 1 : 0;
    sp->unk24 = (sp->unk20 == 1.0f) ? 1 : 0;
    func_800BF744(3, 0);
    func_800BF744(2, (sp->unk10 != 0) ? 0 : 1);
    sp20 = func_800BEA88(1);
    _glidmake_entrypoint_2(sp20, 1, sp->unk28, sp->unk2E);
    _glidmake_entrypoint_2(sp20, 2, sp->unk14, sp->unk1A);
    _idworldmake_entrypoint_1(sp20, 0x8D, 1, 1);
    _idworldmake_entrypoint_1(sp20, 0x8D, 2, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/poolkids/chpoolkids_entrypoint_3.s")
#else
// NONMATCHING: instruction scheduling only (lui/addiu and sltu/ctc1/sb/bnez order)
void chpoolkids_entrypoint_3(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    ChPoolKidsData* sp;
    u8* end;
    f32 f;

    sp = actor_getAdditionalMem(func_80106790(arg4), 0);
    switch (arg0)
    {
    case 1:
        end = arg1 + (arg3 << 4);
        f = 1.0f - sp->unk20;
        while (arg1 < end)
        {
            arg2[0xF] = (u8)(arg1[0xF] * f);
            arg1 += 0x10;
            arg2 += 0x10;
        }
        break;
    case 2:
        end = arg1 + (arg3 << 4);
        f = 1.0f - sp->unkC;
        while (arg1 < end)
        {
            arg2[0xF] = (u8)(arg1[0xF] * f);
            arg1 += 0x10;
            arg2 += 0x10;
        }
        break;
    }
}
#endif

void func_808011A8_chpoolkids(Actor* arg0)
{
    s32 sp;
    s32 i;
    s32 n;

    sp = func_800B5BE4(0x23);
    n = 1;
    for (i = 0; i < n; i++)
    {
        func_800BABB8(sp, &D_808015EC_chpoolkids[0], &D_808015EC_chpoolkids[0], arg0->scale * 1.15f, &D_808015A0_chpoolkids[0]);
    }
}
