#include "core2/1E6B900.h"

extern u8* D_80117E30[];

extern u8 D_80117E3C[][2];

extern f32 D_80124D40;

void func_8009359C(PlayerState*, s32);
void* func_80093738(PlayerState*);
void func_800941C8(PlayerState*, s32);
s32 func_800A5090(PlayerState*);
void func_800ADFE0(s16);
void func_800A70B0();
void func_800AE598(s32, void*);
void func_8008C200(s16, s32, void*);
s32 func_800D27C8(s32);
void func_800FAA34(s32);
void func_800E44FC(GraphicsBuffers*);
void func_80094574(PlayerState*, s32);
void func_80094430(PlayerState*, f32);
void func_8009375C(PlayerState*, void*, s32);
void func_80093864(PlayerState*, void*, s32);
void _bsfirstp_entrypoint_0(PlayerState*, void*, void*);
void _bsfirstp_entrypoint_1(PlayerState*, s32);
s32 func_800A88C4(s32, s32);

s32 func_80092010(void)
{
	return 0x118;
}

void func_80092018(PlayerState* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 var_f0;

    if (arg0->unk50->unkC4 != 0)
    {
        var_f0 = arg0->unk50->unkC8;
    }
    else
    {
        var_f0 = arg0->unk50->unk28;
    }
    ml_vec3f_assign_value(sp34, arg0->unk50->unk20, var_f0, arg0->unk50->unk24);
    ml_vec3f_sum(sp28, arg0->unk50->unk2C, arg0->unk50->unk44);
    func_80019CD4();
    func_80019750(arg0->unk50->unk44, &sp34, arg0->unk50->unk1C, sp28);
    if (arg0->unk50->unkC4 != 0)
    {
        mlMtxRotPitch(arg0->unk50->unk28);
    }
    mlMtxGet(&arg0->unk50->unkCC);
}

void func_800920C8(PlayerState* arg0)
{
    func_80093504(arg0, arg0->unk50->unk64, arg0->unk50->unk50);
}

void func_800920F0(PlayerState* arg0)
{
    switch (arg0->unk50->unk15)
    {
    case 2:
        arg0->unk50->unk28 = ml_normalizeAngle_f(yaw_get(arg0) + 180.0f);
        return;
    default:
        arg0->unk50->unk28 = yaw_get(arg0);
    case 3:
        return;
    }
}

void func_8009216C(PlayerState* arg0, f32* arg1, f32* arg2)
{
    BaUnknown50* temp_v0;
    func_800920F0(arg0);
    arg0->unk50->unk24 = baroll_get(arg0);
    arg0->unk50->unk20 = func_8009BFCC(arg0);
    temp_v0 = arg0->unk50;
    ml_vec3f_assign_value(arg2, temp_v0->unk20, temp_v0->unk28, temp_v0->unk24);
    player_getCoords(arg0, arg1);
}

void func_800921E0(PlayerState* arg0, s32 arg1, f32* arg2)
{
    func_8009C2A0(arg0->unk50->unk4, arg1,arg2);
    if (ml_vec3f_is_zero(arg2) != 0)
    {
        player_getCoords(arg0, arg2);
    }
}

void func_80092224(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
}

void func_80092234(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
    arg0->unk50->unk16 = 1;
}

u8 func_8009224C(PlayerState* arg0)
{
    return arg0->unk50->unk1A;
}

s32 func_80092258(PlayerState* arg0)
{
    s32 sp34;
    u8 sp33;
    s32 sp2C;
    f32 var_f20;
    BaUnknown50* temp_v0;

    temp_v0 = arg0->unk50;
    var_f20 = temp_v0->unk88 != 0 ? temp_v0->unk8C : temp_v0->unk14;
    if (func_8009AD78(arg0, 0xC) != 0)
    {
        sp33 = 0;
        if (func_80093DF4(arg0, 2) != 0)
        {
            sp2C = func_800A89F8();
            if (func_800A4C68(arg0) == sp2C)
            {
                sp33 = 1;
            }
        }
        var_f20 *= _bainvisible_entrypoint_2(arg0, sp33);
    }
    return (u32)var_f20 & 0xFF;
}

u8 func_8009239C(PlayerState* arg0)
{
    return arg0->unk50->unk19;
}

void func_800923A8(PlayerState* arg0, s32 arg1)
{
    u8 sp1F;
    BaUnknown50* temp_v0_2;
    s32 temp_v0;

    temp_v0 = func_80092258(arg0);
    sp1F = temp_v0;
    func_800A2540(arg0, temp_v0);
    func_800DF464(2.0f);
    if (arg1 != 0)
    {
        temp_v0_2 = arg0->unk50;
        if (temp_v0_2->unk16 == 0)
        {
            func_800DF738(temp_v0_2->unk4);
        }
    }
    func_800DF830(1);
    temp_v0_2 = arg0->unk50;
    if (temp_v0_2->unk88 != 0)
    {
        func_800DF5D8(temp_v0_2->unk89, temp_v0_2->unk8A, temp_v0_2->unk8B, sp1F);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_80092444.s")
#else
// NONMATCHING: stack frame size / local slot offsets, and func_800A7108 second arg loaded with lw instead of lwc1+mfc1
typedef struct {
    f32 unk0;
    u8 unk4;
    u8 pad5[3];
    u8 unk8;
    u8 unk9;
    u8 padA[2];
    s32 unkC;
} Ds2_92444_Sub;

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
    u8 padE[2];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 pad14[3];
    u8 unk17;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C;
    u8 pad20[0xC];
    f32 unk2C[3];
    u8 pad38[0xC];
    f32 unk44[3];
    u8 pad50[0x24];
    f32 unk74;
    u8 pad78[0xC];
    s32 unk84;
    u8 pad88[0x1A];
    u8 unkA2;
    u8 padA3[0x21];
    u8 unkC4;
    u8 padC5[3];
    f32 unkC8;
} Ds2_92444_50;

void func_80093AB8();
void func_800A06E8(PlayerState*);
s32 func_80100AC4(s16);
void func_800DF720(s32);
void func_800DF818(s32);
void func_800DF4CC(f32*);
void func_80094070(PlayerState*, f32*);
void func_800A7130(s32, s32);

void func_80092444(PlayerState* arg0, s32 arg1)
{
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp50;
    f32 sp44[3];
    s32 sp3C;
    s32 sp38;
    s32 sp30;
    Ds2_92444_Sub* sub;

    if (((Ds2_92444_50*)arg0->unk50)->unkA2 != 0)
    {
        func_80093AB8();
        return;
    }
    sp38 = func_800A89F8();
    if (func_800A4C68(arg0) == sp38)
    {
        if (((Ds2_92444_50*)arg0->unk50)->unk18 == 0)
        {
            return;
        }
    }
    if (((Ds2_92444_50*)arg0->unk50)->unk17 == 0)
    {
        return;
    }
    sub = (Ds2_92444_Sub*)((u8*)arg0->unk50 + 0x78);
    if (((Ds2_92444_50*)arg0->unk50)->unk84 != 0)
    {
        if (sub->unk4 != 0)
        {
            sub->unk4 = 0;
            func_800A7108(sub->unkC, sub->unk0);
        }
        else if (sub->unk9 != 0)
        {
            sub->unk9 = 0;
            func_800A7130(sub->unkC, sub->unk8);
        }
    }
    sp50 = ((Ds2_92444_50*)arg0->unk50)->unk1C;
    func_8009216C(arg0, sp60, sp6C);
    func_80094070(arg0, sp60);
    ml_vec3f_copy(sp54, ((Ds2_92444_50*)arg0->unk50)->unk2C);
    ml_vec3f_add(sp60, ((Ds2_92444_50*)arg0->unk50)->unk44);
    ml_vec3f_add(sp54, ((Ds2_92444_50*)arg0->unk50)->unk44);
    if (func_800E3E8C((s32)sp60, ((Ds2_92444_50*)arg0->unk50)->unk74 * ((Ds2_92444_50*)arg0->unk50)->unk1C) == 0)
    {
        return;
    }
    if (((Ds2_92444_50*)arg0->unk50)->unkC == 0)
    {
        return;
    }
    sp3C = (s32)func_80092B04(arg0, 1);
    if (((Ds2_92444_50*)arg0->unk50)->unk10 == 0)
    {
        func_8008CA98(arg0);
        sp30 = (s32)func_800B27E0((void*)sp3C);
        func_8008C200(((Ds2_92444_50*)arg0->unk50)->unk0, sp30, (void*)func_8008AEDC(baanim_getAnimCtrlPtr(arg0)));
        ((Ds2_92444_50*)arg0->unk50)->unk13 ^= 1;
    }
    ((Ds2_92444_50*)arg0->unk50)->unk10 = 1;
    func_800A06E8(arg0);
    if (((Ds2_92444_50*)arg0->unk50)->unkC4 != 0)
    {
        ml_vec3f_assign_value(sp44, 0.0f, sp6C[1], 0.0f);
        sp6C[1] = ((Ds2_92444_50*)arg0->unk50)->unkC8;
        func_800DF4CC(sp44);
    }
    if (((Ds2_92444_50*)arg0->unk50)->unk12 != 0)
    {
        func_800DF818(func_80100A74((s16)((Ds2_92444_50*)arg0->unk50)->unk12, 0));
    }
    func_800DF72C(func_800AE080(((Ds2_92444_50*)arg0->unk50)->unk0));
    func_800DF47C((s32 (*)(Actor*))func_80092234, (Actor*)arg0);
    func_800923A8(arg0, 1);
    func_800DF720(func_80100AC4(((Ds2_92444_50*)arg0->unk50)->unk12));
    func_800DF440(0);
    func_800DE448(sp60, sp6C, sp50, sp54, sp3C);
    if (((Ds2_92444_50*)arg0->unk50)->unk11 != 0)
    {
        func_800923A8(arg0, 0);
        _babackpack_entrypoint_3(arg0, sp60, sp6C, *(s32*)&sp50, sp54);
    }
}
#endif

void func_8009272C(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk11 = arg1;
}

s32 func_80092738(PlayerState* arg0)
{
    return arg0->unk50->unk11;
}

void func_80092744(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk88 = arg1;
}

void func_80092750(PlayerState* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    arg0->unk50->unk89 = arg1;
    arg0->unk50->unk8A = arg2;
    arg0->unk50->unk8B = arg3;
    arg0->unk50->unk8C = arg4;
}

void func_80092778(PlayerState* arg0)
{
    s16 sp1E;
    s16 sp1C;

    _bapreload_entrypoint_0(arg0, player_getTransformation(arg0), &sp1E, &sp1C);
    func_80092EC8(arg0, sp1E);
    func_8009312C(arg0, sp1C);
}

void func_800927C4(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    PlayerState* temp_s0;
    f32 sp28[3];
    f32 temp;

    if (character_existsAtIndex(arg4) != 0)
    {
        temp_s0 = character_getPlayerState(arg4);
        ml_vec3f_assign_value(sp28, arg1, arg2, arg3);
        temp_s0->unk50->unk84 = func_80108474(arg0, sp28, 0)->unk0;
        func_800A70D0(temp_s0->unk50->unk84, temp_s0->unk184);
        func_800A7108(temp_s0->unk50->unk84, temp_s0->unk50->unk78);
    }
}

void func_80092864(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk78 = arg1;
    arg0->unk50->unk7C = 1;
}

void func_80092880(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk80 = arg1;
    arg0->unk50->unk81 = 1;
}

void func_80092898(PlayerState* arg0)
{
    _babackpack_entrypoint_9(arg0);
    arg0->unk50->unk11 = 0;
    arg0->unk50->unk14 = 0xFF;
    arg0->unk50->unk10 = 0;
    arg0->unk50->unk16 = 0;
    arg0->unk50->unk12 = 0;
    arg0->unk50->unk13 = 0;
    arg0->unk50->unkC = 0;
    arg0->unk50->unkA2 = 0;
    arg0->unk50->unk9C = 0;
    func_800936E8(arg0, 0);
    func_80093700(arg0, 1);
    arg0->unk50->unk0 = func_800AE020();
    func_800AE6FC(func_800AE080(arg0->unk50->unk0), func_800E09B8(0xA));
    arg0->unk50->unk88 = 0;
    arg0->unk50->unk4 = func_800DBFF8();
    arg0->unk50->unk84 = 0;
    arg0->unk50->unk7C = 0;
    arg0->unk50->unk81 = 0;
    ml_vec3f_clear(arg0->unk50->unk2C);
    ml_vec3f_clear(&arg0->unk50->unk38);
    ml_vec3f_clear(arg0->unk50->unk44);
    arg0->unk50->unk28 = arg0->unk50->unk24 = arg0->unk50->unk20 = 0.0f;
    func_80093370(arg0, 1);
    func_8009337C(arg0, 1);
    func_80093230(arg0, 1.0f);
    arg0->unk50->unk15 = 0;
    func_800931AC(arg0, 1);
    func_80092778(arg0);
    func_80092864(arg0, 1.0f);
}

void func_80092A1C(PlayerState* arg0)
{
    func_80092EC8(arg0, 0);
    func_8009359C(arg0, 0);
    func_800ADFE0(arg0->unk50->unk0);
    arg0->unk50->unk0 = 0;
    func_800DBFD8(arg0->unk50->unk4);
    arg0->unk50->unk4 = 0;
    if (arg0->unk50->unk84 != 0)
    {
        func_800A70B0(arg0->unk50->unk84);
    }
    arg0->unk50->unk84 = 0;
    _babackpack_entrypoint_8(arg0);
}

void func_80092AA4(PlayerState* arg0)
{
    arg0->unk50->unk84 = 0;
}

void func_80092AB0(PlayerState* arg0)
{
    func_800E0ACC(func_80092AD8(arg0));
}

Unkfunc_800E0960_1 *func_80092AD8(PlayerState* arg0)
{
    return (Unkfunc_800E0960_1 *)func_800AE6BC(func_800AE080(arg0->unk50->unk0));
}

void* func_80092B04(PlayerState* arg0, s32 arg1)
{
    void* temp_v0;

    if (arg0->unk50->unkC == 0x607)
    {
        return func_80093F7C(arg0);
    }
    temp_v0 = asset_load(arg0->unk50->unkC);
    if (arg1 == 0)
    {
        func_800D62E4(arg0->unk50->unkC, arg1, arg0);
    }
    return temp_v0;
}

s32 func_80092B80(PlayerState* arg0)
{
    return arg0->unk50->unkC;
}

f32 func_80092B8C(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk64);
    return arg0->unk50->unk70;
}

s32 func_80092BC4(PlayerState* arg0)
{
    return arg0->unk50->unkC4;
}

f32 func_80092BD0(PlayerState* arg0)
{
    return arg0->unk50->unkC8;
}

f32 func_80092BDC(PlayerState* arg0)
{
    return arg0->unk50->unk1C;
}

f32 func_80092BE8(PlayerState* arg0)
{
    return arg0->unk50->unk28;
}

f32 func_80092BF4(PlayerState* arg0)
{
    return arg0->unk50->unk2C[1];
}

void func_80092C00(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0, 0x1, arg1);
}

void func_80092C24(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x2,arg1);
}

void func_80092C48(PlayerState* arg0,f32* arg1)
{
    func_800921E0(arg0,0x7,arg1);
}

void func_80092C6C(s32 arg0,s32 arg1)
{
    func_800921E0(arg0,0x6,arg1);
}

void func_80092C90(PlayerState* arg0, f32* arg1, s32 arg2)
{
    func_800DBEFC(arg0->unk50->unk4, arg2, arg1);
    if (ml_vec3f_is_zero(arg1) != 0)
    {
        player_getCoords(arg0, arg1);
    }
}

s32 func_80092CDC(PlayerState* arg0, f32* arg1, s32 arg2)
{
    func_800DBEFC(arg0->unk50->unk4, arg2, arg1);
    return ml_vec3f_is_not_zero(arg1);
}

void func_80092D18(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk44);
}

void func_80092D44(PlayerState* arg0, f32* arg1)
{
    f32 sp24[3];
    f32 sp18[3];

    func_800921E0(arg0, 4, &sp18);
    func_800921E0(arg0, 3, &sp24);
    ml_vec3f_sum(arg1, sp18, sp24);
    ml_vec3f_apply_scale(arg1, 0.5f);
}

void func_80092D9C(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x3,arg1);
}

void func_80092DC0(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x4,arg1);
}

void func_80092DE4(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x8,arg1);
}

void func_80092E08(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0x9,arg1);
}

void func_80092E2C(PlayerState* arg0,s32 arg1)
{
    func_800921E0(arg0,0xA,arg1);
}

s32 func_80092E50(PlayerState* arg0)
{
    return arg0->unk50->unk15;
}

void func_80092E5C(PlayerState* arg0, f32* arg1)
{
    func_800921E0(arg0,0x5,arg1);
}

void func_80092E80(PlayerState* arg0)
{
    func_800AE080(arg0->unk50->unk0);
}

s32 func_80092EA4(PlayerState* arg0)
{
    return arg0->unk50->unk17;
}

s32 func_80092EB0(PlayerState* arg0)
{
    return arg0->unk50->unk18;
}

void func_80092EBC(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk14 = arg1;
}

void func_80093FD4(PlayerState*, s32);
void func_800ADD80(s16, void*);
f32 func_800B2354(s32);
void func_800B237C(s32, s32*, f32*);
s32 func_800B26F0(s32);

void func_80092EC8(PlayerState* arg0, s32 arg1)
{
    void* sp2C;
    s32 sp28;
    BaUnknown50* var_v1;
    s32 temp_v0_2;
    f32 temp_f0;
    s32 temp_a2;

    var_v1 = arg0->unk50;
    temp_a2 = var_v1->unkC;
    if (arg1 != temp_a2)
    {
        if (temp_a2 != 0)
        {
            func_800D70F8(temp_a2, 0);
            func_800D6CEC(arg0->unk50->unkC);
            arg0->unk50->unkE = 0;
            var_v1 = arg0->unk50;
        }
        if (var_v1->unk12 != 0)
        {
            func_80100E18((s16)var_v1->unk12);
            arg0->unk50->unk12 = 0;
            var_v1 = arg0->unk50;
        }
        var_v1->unkC = arg1;
        func_80093FD4(arg0, arg1);
        if (arg1 != 0)
        {
            sp2C = func_80092B04(arg0, 0);
            func_800D70F8(arg0->unk50->unkC, 1);
            func_800ADD80((s16)arg0->unk50->unk0, func_800B27E0(sp2C));
            if (arg0->unk50->unk12 == 0)
            {
                if (func_800B26F0((s32)sp2C) != 0)
                {
                    sp28 = 1;
                }
                else
                {
                    sp28 = 0;
                }
                arg0->unk50->unk12 = func_80100D24(sp2C, (s32)arg0->unk50->unkC, sp28, func_800A25D0(arg0), 0, 0);
            }
            temp_v0_2 = func_800B2840(sp2C);
            func_800B237C(temp_v0_2, arg0->unk50->unk50, &arg0->unk50->unk5C);
            *(f32*)&arg0->unk50->unk50[2] = 0.0f;
            *(f32*)&arg0->unk50->unk50[0] = *(f32*)&arg0->unk50->unk50[2];
            ml_vec3f_copy((f32*)arg0->unk50->unk64, (f32*)arg0->unk50->unk50);
            arg0->unk50->unk70 = arg0->unk50->unk5C;
            temp_f0 = func_800B2354(func_800B2840(sp2C));
            arg0->unk50->unk74 = temp_f0;
            arg0->unk50->unk60 = temp_f0;
        }
    }
}

void func_80093070(PlayerState* arg0, s32 arg1, s32 arg2, u8* arg3)
{
    ImageStruct* sp34;
    ImageStruct* sp30;
    s32 sp2C;
    s32 sp20;
    u8 temp_v1;
    s32 temp_v0;

    sp34 = asset_load(arg2);
    sp30 = asset_load(arg1);
    temp_v0 = func_800A25D0(arg0);
    temp_v1 = *arg3;
    if (temp_v1 != 0)
    {
        func_80100E18(temp_v1);
    }
    *arg3 = func_80100D24(sp34, arg2, 1, temp_v0, 0, 0);
    sp2C = func_800B2840(sp34);
    func_800B25D8(func_80100A74(*arg3, 0), sp2C, sp30);
}

void func_8009312C(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unkE)
        {
            arg0->unk50->unkE = arg1;
            func_80093070(arg0, (s32)arg1, arg0->unk50->unkC, &arg0->unk50->unk12);
        }
    }
}

void func_8009316C(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unk9E)
        {
            arg0->unk50->unk9E = arg1;
            func_80093070(arg0, (s32)arg1, (s32)arg0->unk50->unk9C, &arg0->unk50->unkA0);
        }
    }
}

void func_800931AC(PlayerState* arg0, s32 arg1)
{
    if ((arg1 != arg0->unk50->unk15) && ((arg1 == 2) || (arg0->unk50->unk15 == 2)))
    {
        yaw_setIdeal(arg0, ml_normalizeAngle_f(yaw_get(arg0) + 180.0f));
        yaw_applyIdeal(arg0);
    }
    arg0->unk50->unk15 = (u8)arg1;
}

void func_80093230(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk1C = arg1;
    arg0->unk50->unk70 = arg0->unk50->unk5C * arg0->unk50->unk1C;
    arg0->unk50->unk74 = (arg0->unk50->unk60 * arg0->unk50->unk1C);
    ml_vec3f_apply_scale((f32*)arg0->unk50->unk64, arg0->unk50->unk1C);
}

void func_8009328C(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk28 = ml_normalizeAngle_f(arg1);
}

void func_800932BC(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unkC8 = arg1;
}

void func_800932CC(PlayerState* arg0, s32 arg1)
{
    if (arg1 != arg0->unk50->unkC4)
    {
        if (arg1 != 0)
        {
            arg0->unk50->unkC8 = 0.0f;
        }
        arg0->unk50->unkC4 = arg1;
    }
}

void func_80093300(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk2C[1] = arg1;
    func_8009332C(arg0, arg1);
}

void func_8009332C(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk3C = arg1;
}

void func_8009333C(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg0->unk50->unk44, arg1);
}

void func_80093360(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk44[1] = arg1;
}

void func_80093370(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk17 = arg1;
}

void func_8009337C(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk18 = arg1;
}

void func_80093388(PlayerState* arg0)
{
    f32 temp_f12;
    f32 temp_f0;

    temp_f12 = arg0->unk50->unk3C - arg0->unk50->unk2C[1];
    temp_f0 = mlAbsF(temp_f12);
    if (temp_f0 < D_80124D40)
    {
        arg0->unk50->unk2C[1] = arg0->unk50->unk3C;
        return;
    }
    else if (temp_f0 > 5.0f)
    {
        temp_f0 = 1.0f;
    }
    if (temp_f12 > 0.0f)
    {
        arg0->unk50->unk2C[1] += temp_f0;
    }
    else
    {
        arg0->unk50->unk2C[1] -= temp_f0;
    }
}

void func_80093448(PlayerState* arg0)
{
    s32 sp2C[3];

    if (arg0->unk50->unk84 == 0)
    {
        player_getCoords(arg0, &sp2C);
        _chbaddiesetup_entrypoint_5((s32)func_800927C4, 0x215, sp2C[0], sp2C[1], sp2C[2], arg0->unk184);
    }
    func_80093388(arg0);
    func_80092018(arg0);
    func_800920C8(arg0);
}

void func_800934C4(PlayerState* arg0)
{
    if (arg0->unk50->unk4 != 0)
    {
        arg0->unk50->unk4 = func_800DC060(arg0->unk50->unk4);
    }
}

void func_80093504(PlayerState* arg0, s32 arg1, s32 arg2)
{
    func_800F23D0(&arg0->unk50->unkCC, arg1, arg2);
}

void func_80093528(PlayerState* arg0)
{
    u8 temp_v1;

    arg0->unk50->unk1A = 0;
    func_800DBEB0(arg0->unk50->unk4);
    arg0->unk50->unk16 = 0;
    arg0->unk50->unkA5 = 0U;
    temp_v1 = arg0->unk50->unkA5;
    arg0->unk50->unkA1 = temp_v1;
    arg0->unk50->unk10 = temp_v1;
}

void func_80093584(PlayerState* arg0)
{
    arg0->unk50->unk94 = 0;
    arg0->unk50->unk8 = arg0->unk50->unk94;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_8009359C.s")
#else
// NONMATCHING: stack slots, scheduling and branch-likely vs plain branch only
typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
    s16 unkE;
    u8 unk10;
    u8 pad11;
    u8 unk12;
} Ds2_9359C_Sub;

void func_8009359C(PlayerState* arg0, s32 arg1)
{
    Ds2_9359C_Sub* p;
    void* sp34;
    s32 sp2C;

    p = (Ds2_9359C_Sub*)((u8*)arg0->unk50 + 0x90);
    if (arg1 != p->unkC)
    {
        if (p->unkC != 0)
        {
            if (p->unk10 != 0)
            {
                func_80100E18((s16)p->unk10);
                p->unk10 = 0;
            }
            func_800ADFE0(p->unk0);
            p->unk0 = 0;
            func_800D70F8(p->unkC, 0);
            func_800D6CEC(p->unkC);
            p->unkC = 0;
            p->unkE = 0;
        }
        p->unkC = arg1;
        if (arg1 == 0)
        {
            p->unk12 = 0;
        }
        else
        {
            sp34 = func_80093738(arg0);
            func_800D70F8(p->unkC, 1);
            if (func_800B26F0((s32)sp34) != 0)
            {
                sp2C = 1;
            }
            else
            {
                sp2C = 0;
            }
            p->unk10 = func_80100D24(sp34, p->unkC, sp2C, func_800A25D0(arg0), 0, 0);
            p->unk0 = func_800AE020();
            func_800AE6FC(func_800AE080(p->unk0), func_800E09B8(0xC));
        }
    }
}
#endif

void func_800936CC(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unkA2 = arg1;
}

void func_800936D8(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk98 = arg1;
}

void func_800936E8(PlayerState* arg0, s32 arg1) 
{
    arg0->unk50->unkA3 = arg1;
}

s32 func_800936F4(PlayerState* arg0)
{
    return arg0->unk50->unkA3;
}

void func_80093700(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk19 = arg1;
}

Unkfunc_800E0960_1 *func_8009370C(PlayerState* arg0)
{
    return (Unkfunc_800E0960_1 *)func_800AE6BC(func_800AE080(arg0->unk50->unk90));
}

void* func_80093738(PlayerState* arg0)
{
    return asset_load(arg0->unk50->unk9C);
}

void func_8009375C(PlayerState* arg0, void* arg1, s32 arg2)
{
    AnimCtrl* sp2C;
    s16 sp2A;
    void* sp24;
    s32 sp20;

    sp20 = *(s32*)((u8*)arg1 + 4) + 0x40;
    switch (arg2) {
    case 0:
        sp24 = func_80092B04(arg0, 0);
        sp2A = *(s16*)arg0->unk50;
        sp2C = baanim_getAnimCtrlPtr(arg0);
        arg0->unk50->unk10 = 1;
        arg0->unk50->unk8 = sp20;
        break;
    case 1:
        sp24 = func_80093738(arg0);
        sp2A = *(s16*)&arg0->unk50->unk90;
        sp2C = func_8008D04C(arg0);
        arg0->unk50->unkA1 = 1;
        arg0->unk50->unk94 = sp20;
        break;
    }
    func_8008C200(sp2A, (s32)func_800B27E0(sp24), (void*)func_8008AEDC(sp2C));
    func_800AE598(func_800AE080(sp2A), (u8*)arg1 + 4);
}

typedef struct {
    s16 unk0;
    u8 pad2[6];
    s32 unk8;
    u8 pad_c[6];
    u8 unk12;
    u8 pad13[9];
    f32 unk1C;
    u8 pad20[0xC];
    f32 unk2C[3];
    u8 pad38[0xC];
    f32 unk44[3];
    u8 pad50[0x40];
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    f32 unk98;
    s16 unk9C;
    u8 pad9E[2];
    u8 unkA0;
    u8 padA1[0xB];
    f32 unkAC[3];
    f32 unkB8[3];
} Ds2_93864_50;

void func_800A06E8(PlayerState*);
s32 func_80100AC4(s16);
void func_800DF714(s32);
void func_800DF720(s32);
void func_800DF818(s32);
void func_800DF574(s32);

void func_80093864(PlayerState* arg0, void* arg1, s32 arg2)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp40;
    s32 sp3C;
    s32 sp38;
    Ds2_93864_50* P;

    switch (arg2)
    {
    case 0:
        func_8009216C(arg0, sp50, sp5C);
        sp40 = ((Ds2_93864_50*)arg0->unk50)->unk1C;
        sp3C = (s32)func_80092B04(arg0, 1);
        sp38 = func_800AE080(((Ds2_93864_50*)arg0->unk50)->unk0);
        if (sp3C != 0)
        {
            P = (Ds2_93864_50*)arg0->unk50;
            if (P->unk12 != 0)
            {
                func_800DF720(func_80100AC4((s16)P->unk12));
                func_800DF818(func_80100A74(((Ds2_93864_50*)arg0->unk50)->unk12, 0));
                P = (Ds2_93864_50*)arg0->unk50;
            }
            func_800DF714(P->unk8);
            func_800DF72C(sp38);
            func_800A06E8(arg0);
            func_800DF47C((s32 (*)(Actor*))func_80092234, (Actor*)arg0);
            func_800DF440(0);
            if (func_800A946C() == 1)
            {
                func_800DF574(1);
            }
        }
        break;
    case 1:
        sp40 = ((Ds2_93864_50*)arg0->unk50)->unk98;
        sp3C = (s32)func_80093738(arg0);
        sp38 = func_800AE080(((Ds2_93864_50*)arg0->unk50)->unk90);
        ml_vec3f_copy(sp50, ((Ds2_93864_50*)arg0->unk50)->unkAC);
        ml_vec3f_copy(sp5C, ((Ds2_93864_50*)arg0->unk50)->unkB8);
        if (sp3C != 0)
        {
            P = (Ds2_93864_50*)arg0->unk50;
            if (P->unkA0 != 0)
            {
                func_800DF720(func_80100AC4((s16)P->unkA0));
                func_800DF818(func_80100A74(((Ds2_93864_50*)arg0->unk50)->unkA0, 0));
                P = (Ds2_93864_50*)arg0->unk50;
            }
            func_800DF714(P->unk94);
            func_800DF72C(sp38);
            func_800DF3E0();
            func_800DF47C((s32 (*)(Actor*))func_80092224, (Actor*)arg0);
            func_800A0714(arg0, ((Ds2_93864_50*)arg0->unk50)->unk9C);
        }
        break;
    }
    ml_vec3f_copy(sp44, ((Ds2_93864_50*)arg0->unk50)->unk2C);
    ml_vec3f_add(sp50, ((Ds2_93864_50*)arg0->unk50)->unk44);
    ml_vec3f_add(sp44, ((Ds2_93864_50*)arg0->unk50)->unk44);
    if (sp3C != 0)
    {
        func_800923A8(arg0, arg2 == 0);
        func_800DE448(sp50, sp5C, sp40, sp44, sp3C);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_80093AB8.s")
#else
// NONMATCHING: register allocation (a3 vs v1/a0 base), stack slot offsets and compare scheduling
typedef struct {
    u8 unk0;
    u8 pad1[0xF];
    u8 unk10;
    u8 pad11[6];
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
    f32 unk1C;
    u8 pad20[0x44];
    f32 unk64[3];
    u8 pad70[4];
    f32 unk74;
    u8 pad78[0x29];
    u8 unkA1;
    u8 unkA2;
    u8 unkA3;
    u8 unkA4;
    u8 unkA5;
    u8 unkA6[6];
    f32 unkAC[3];
    f32 unkB8[3];
} Ds2_93AB8_50;

#define DS2_Q ((Ds2_93AB8_50*)arg0->unk50)

s32 _dbzone_entrypoint_4(s32, f32*, void*);
s32 _glzone_entrypoint_6(s32, void*, s32);

void func_80093AB8(PlayerState* arg0, void* arg1)
{
    f32 sp34[3];
    s32 sp2C;
    s32 sp40;
    s32 sp44;

    if (DS2_Q->unk17 == 0)
    {
        return;
    }
    sp44 = func_800A89F8();
    switch (DS2_Q->unkA2)
    {
    case 1:
        sp40 = 3;
        break;
    case 2:
    case 3:
        switch (DS2_Q->unk19)
        {
        case 0:
            sp40 = 3;
            break;
        case 1:
            sp40 = 3;
            if (func_800A4C68(arg0) == sp44)
            {
                if (DS2_Q->unkA3 != 0)
                {
                    sp40 = 1;
                }
                else if (DS2_Q->unk18 == 0)
                {
                    sp40 = 0;
                }
            }
            break;
        }
        break;
    }
    if (sp40 == 0)
    {
        return;
    }
    if (sp40 != 1 && sp40 == 3)
    {
        player_getCoords(arg0, sp34);
        if (func_800E3E8C((s32)sp34, DS2_Q->unk74 * DS2_Q->unk1C) == 0)
        {
            return;
        }
        sp2C = func_800BEC1C();
        if (sp2C != 0)
        {
            if (DS2_Q->unkA5 == 0)
            {
                DS2_Q->unkA5 = 1;
                ml_vec3f_add(sp34, DS2_Q->unk64);
                DS2_Q->unkA4 = _dbzone_entrypoint_4(func_800BEC28(0), sp34, DS2_Q->unkA6);
            }
            if (DS2_Q->unkA4 != 0)
            {
                if (_glzone_entrypoint_6(sp2C, DS2_Q->unkA6, DS2_Q->unkA4) == 0)
                {
                    return;
                }
            }
        }
    }
    switch (DS2_Q->unkA2)
    {
    case 1:
        if (DS2_Q->unk18 == 0)
        {
            if (func_800A4C68(arg0) == sp44)
            {
                return;
            }
        }
        if (DS2_Q->unk10 == 0)
        {
            func_8008CA98(arg0);
            func_8009375C(arg0, arg1, 0);
        }
        func_80093864(arg0, arg1, 0);
        if (DS2_Q->unkA3 != 0)
        {
            func_8009216C(arg0, DS2_Q->unkAC, DS2_Q->unkB8);
            if (DS2_Q->unkA1 == 0)
            {
                func_8008D058(arg0);
                func_8009375C(arg0, arg1, 1);
            }
            func_80093864(arg0, arg1, 1);
        }
        break;
    case 2:
        if (sp40 == 3)
        {
            if (DS2_Q->unk10 == 0)
            {
                _bsfirstp_entrypoint_1(arg0, 0);
                func_8009375C(arg0, arg1, 0);
            }
            func_80093864(arg0, arg1, 0);
        }
        break;
    case 3:
        if (sp40 == 3)
        {
            if (DS2_Q->unk10 == 0)
            {
                _bsfirstp_entrypoint_1(arg0, 0);
                func_8009375C(arg0, arg1, 0);
            }
            func_80093864(arg0, arg1, 0);
        }
        break;
    }
}

#undef DS2_Q
#endif

s32 func_80093DF4(PlayerState* arg0, s32 arg1)
{
    return arg1 == arg0->unk50->unkA2 ? 1 : 0;
}

typedef struct {
    u8 pad[0xAC];
    u8 unkAC[0xC];
    u8 unkB8[0xC];
} Ds7_93E18_50;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_80093E18.s")
#else
// NONMATCHING: frame 8 bytes smaller (0x28 vs 0x30), so the spilled arg1 and
// the two saved results sit at 0x2C/0x24/0x20 instead of 0x34/0x24/0x28.
void func_80093E18(PlayerState* arg0, GraphicsBuffers* arg1)
{
    s32 sp24;
    s32 sp28;

    sp24 = func_800A89F8();
    sp28 = func_800A88C4(sp24, func_800A5090(arg0));
    func_800E44FC(arg1);
    if (arg0->unk50->unkA1 == 0)
    {
        _bsfirstp_entrypoint_1(arg0, 1);
        _bsfirstp_entrypoint_0(arg0, ((Ds7_93E18_50*)arg0->unk50)->unkAC,
                               ((Ds7_93E18_50*)arg0->unk50)->unkB8);
        func_8009375C(arg0, arg1, 1);
    }
    func_80093864(arg0, arg1, 1);
    func_800A88C4(sp24, sp28);
    func_800E44FC(arg1);
}
#endif

f32 func_80093ECC(PlayerState* arg0, f32* arg1, f32* arg2, f32* arg3)
{
    func_8009216C(arg0, arg1, arg2);
    ml_vec3f_copy(arg3, arg0->unk50->unk2C);
    ml_vec3f_add(arg1, arg0->unk50->unk44);
    ml_vec3f_add(arg3, arg0->unk50->unk44);
    return arg0->unk50->unk1C;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Ds7Unk4x4;

extern Ds7Unk4x4 D_80117DDC[];
extern Ds7Unk4x4 D_80117DD8[];

s32 func_80093F30(PlayerState* arg0)
{
    if (bs_getDragonKazooieState() != 0)
    {
        return D_80117DDC[(s32)arg0].unk0;
    }
    return D_80117DD8[(s32)arg0].unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_80093F7C.s")
#else
// NONMATCHING: only register allocation / stack slots differ ($a0 kept live across the
// call vs copied to $a2 and spilled). The .s takes two args ($a0, $a1); the header
// declares it with an empty parameter list so the one-arg caller at line 303 still builds.
typedef struct {
    u8 pad[0x10C];
    s32 unk10C;
} Ds7Ba50;

PlayerState* func_80093F7C(PlayerState* arg0, s32 arg1)
{
    PlayerState* temp_v0;

    temp_v0 = asset_load(((Ds7Ba50*)arg0->unk50)->unk10C);
    if (arg1 == 0)
    {
        func_800D62E4(((Ds7Ba50*)arg0->unk50)->unk10C, arg1, arg0);
    }
    return temp_v0;
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
} Ds7_80117DF0_ent;

extern Ds7_80117DF0_ent D_80117DF0[];

void func_80093FD4(PlayerState* arg0, s32 arg1)
{
    s32 i;
    s32 id;

    if (arg1 == 0x607)
    {
        id = map_getCurrent();
        for (i = 0; D_80117DF0[i].unk0 != -1; i++)
        {
            if (D_80117DF0[i].unk0 == id)
            {
                break;
            }
        }
        func_800941C8(arg0, func_80093F30(D_80117DF0[i].unk2));
    }
    else
    {
        func_800941C8(arg0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_80094070.s")
#else
// NONMATCHING: loop exit is bne vs slti, frame 0x48 vs 0x40 (slot offsets), registers
typedef struct {
    u8 pad0[0x10C];
    s32 unk10C;
    s32 unk110;
    f32 unk114;
} Ds2_94070_50;

extern f32 D_80117DD0[][4];
void func_800E4BB8(s32);
s32 func_800E488C(s32);
s32 func_800942D0(PlayerState*, s32);

void func_80094070(PlayerState* arg0, f32* arg1)
{
    f32 sp30[3];
    s32 sp2C;
    s32 sp28;
    s32 i;
    f32 dist;
    f32* q;
    Ds2_94070_50* p;

    p = (Ds2_94070_50*)arg0->unk50;
    if (p->unk10C != 0) {
        if (timer_reachedZero_dupe(&p->unk114) != 0) {
            func_800E3980(sp30);
            dist = ml_vec3f_distance(arg1, sp30);
            q = D_80117DD0[0];
            i = 0;
            do {
                if (dist < *q) {
                    break;
                }
                i++;
                q += 4;
            } while (i < 2);
            sp2C = i - 1;
            sp28 = func_80093F30((PlayerState*)sp2C);
            p = (Ds2_94070_50*)arg0->unk50;
            if (sp28 != p->unk10C) {
                if (func_800942D0(arg0, sp2C) != 0) {
                    p = (Ds2_94070_50*)arg0->unk50;
                    if (p->unk110 != 0 && sp28 != p->unk110) {
                        func_800E4BB8(p->unk110);
                        p = (Ds2_94070_50*)arg0->unk50;
                    }
                    p->unk110 = sp28;
                    if (func_800E488C(((Ds2_94070_50*)arg0->unk50)->unk110) != 0) {
                        func_800941C8(arg0, ((Ds2_94070_50*)arg0->unk50)->unk110);
                    }
                } else {
                    p = (Ds2_94070_50*)arg0->unk50;
                    if (p->unk110 != 0) {
                        func_800E4BB8(p->unk110);
                        ((Ds2_94070_50*)arg0->unk50)->unk110 = 0;
                    }
                }
            } else {
                if (p->unk110 != 0) {
                    func_800E4BB8(p->unk110);
                    ((Ds2_94070_50*)arg0->unk50)->unk110 = 0;
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E6B900/func_800941C8.s")
#else
// NONMATCHING: stack frame size / spill slots only
typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 pad13[0xF9];
    s32 unk10C;
    s32 unk110;
    f32 unk114;
} Ds2_941C8_50;

void func_800941C8(PlayerState* arg0, s32 arg1)
{
    void* sp2C;
    s32 sp28;
    Ds2_941C8_50* p;

    p = (Ds2_941C8_50*)arg0->unk50;
    if (p->unk10C != 0)
    {
        func_800D70F8(p->unk10C, 0);
        func_800D6CEC(((Ds2_941C8_50*)arg0->unk50)->unk10C);
        p = (Ds2_941C8_50*)arg0->unk50;
    }
    if (p->unk12 != 0)
    {
        func_80100E18((s16)p->unk12);
        ((Ds2_941C8_50*)arg0->unk50)->unk12 = 0;
        p = (Ds2_941C8_50*)arg0->unk50;
    }
    p->unk10C = arg1;
    ((Ds2_941C8_50*)arg0->unk50)->unk110 = 0;
    if (arg1 != 0)
    {
        ((Ds2_941C8_50*)arg0->unk50)->unk114 = 0.0f;
        sp2C = func_80093F7C(arg0, 0);
        func_800D70F8(((Ds2_941C8_50*)arg0->unk50)->unk10C, 1);
        if (func_800B26F0((s32)sp2C) != 0)
        {
            sp28 = 1;
        }
        else
        {
            sp28 = 0;
        }
        ((Ds2_941C8_50*)arg0->unk50)->unk12 = func_80100D24(sp2C, ((Ds2_941C8_50*)arg0->unk50)->unk10C, sp28, func_800A25D0(arg0), 0, 0);
    }
}
#endif

typedef struct {
    u8 pad[0x110];
    s32 unk110;
} Ds7Ba50b;

extern Ds7Unk4x4 D_80117DD4[];

s32 func_800942D0(PlayerState* arg0, s32 arg1)
{
    s32 sp1C;

    func_8001BDAC(&sp1C, 1);
    if (((Ds7Ba50b*)arg0->unk50)->unk110 != 0)
    {
        sp1C += D_80117DD4[arg1].unk0;
    }
    return sp1C >= 0x32001;
}

s32 func_80094340(void)
{
	return 0x4;
}

s32 func_80094348(PlayerState* arg0, s32 arg1)
{
    return arg0->unk64[2] & arg1 ? 1 : 0;
}
void func_80094370(PlayerState* arg0)
{
    func_800946C4(arg0,0);
}

void func_80094390(PlayerState* arg0)
{
    if (func_800C954C() == 0)
    {
        if (func_800F6774(arg0->unk184) != 0)
        {
            if (_batimer_decrement(arg0, 0xD) != 0)
            {
                func_8009E9F0(0.0f);
                func_80094430(arg0, 0.0f);
                event_sendToActorsOfType(0x1CD, 0x76, 0);
            }
        }
    }
    if (func_800C0638() == 0)
    {
        func_800D2498(0x105, (s32)_batimer_get(arg0, 0xD), 0);
    }
}

void func_80094430(PlayerState* arg0, f32 arg1)
{
    if (arg1 != 0.0f)
    {
        func_800946C4(arg0, 2);
    }
    else
    {
        func_80094370(arg0);
    }
    if (arg1 > 0.0f)
    {
        func_800947EC(arg0, 0x10, 1);
        _batimer_set(arg0, 0xD, arg1);
    }
    else
    {
        func_800947EC(arg0, 0x10, 0);
        _batimer_set(arg0, 0xD, 0.0f);
    }
}

s32 func_800944E0(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][0];
}

s32 func_800944F8(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][1];
}

//Return current egg type
s32 func_80094510(PlayerState* arg0)
{
    //arg0->unk64[0] is the index of the egg cycle pointer to reference. arg0->unk64[1] is the current egg cycle index
    return *(arg0->unk64[1] + D_80117E30[arg0->unk64[0]]);
}

void func_80094538(PlayerState* arg0)
{
    func_8009E9E4(func_80094510(arg0));
    func_8009E9F0(_batimer_get(arg0, 0xD));
}

void func_80094574(PlayerState* arg0, s32 arg1)
{
    s32 egg;

    arg0->unk64[1] = 0;
    egg = func_80094510(arg0);
    while (egg != 0)
    {
        if (_gcegg_entrypoint_6(egg) != 0)
        {
            if (egg == arg1)
            {
                return;
            }
        }
        arg0->unk64[1]++;
        egg = func_80094510(arg0);
    }
    arg0->unk64[1] = 0;
    egg = func_80094510(arg0);
    while (egg != 0)
    {
        if (_gcegg_entrypoint_6(egg) != 0)
        {
            return;
        }
        arg0->unk64[1]++;
        egg = func_80094510(arg0);
    }
    arg0->unk64[1] = 0;
}

void func_80094644(PlayerState* arg0)
{
    s32 v;

    arg0->unk64[2] = 0;
    func_80094370(arg0);
    func_80094574(arg0, func_8009E964());
    v = func_8009E970();
    if (v != 0)
    {
        func_80094430(arg0, (f32)v);
    }
    arg0->unk64[3] = 0;
}

void func_800946C4(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        func_800947EC(arg0, 1, 0);
        func_800947EC(arg0, 2, 0);
        func_800947EC(arg0, 4, 0);
        func_800947EC(arg0, 8, 0);
        break;
    case 1:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    case 2:
        func_800947EC(arg0, 1, 1);
        func_800947EC(arg0, 2, 1);
        func_800947EC(arg0, 4, 1);
        func_800947EC(arg0, 8, 0);
        break;
    }
    arg0->unk64[0] = (u8)arg1;
    arg0->unk64[1] = 0;
}

void func_800947EC(PlayerState* arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        arg0->unk64[2] |= arg1;
    }
    else
    {
        arg0->unk64[2] &= ~arg1;
    }
}

void func_80094D04(PlayerState*);

void func_80094824(PlayerState* arg0)
{
    if (bainput_func_80097C7C(arg0) != 0)
    {
        func_80094A10(arg0);
        func_80094C88(arg0);
    }
    func_80094D04(arg0);
}

void func_80094864(PlayerState* arg0)
{
	s32 sp24;

	if (func_800F6774(arg0->unk184) != 0)
	{
		if (func_80094348(arg0, 0x10) != 0)
		{
			func_80094390(arg0);
		}
		if (func_80094348(arg0, 8) != 0)
		{
			sp24 = _gcegg_entrypoint_5(func_80094510(arg0));
			if (func_80094348(arg0, 4) == 0)
			{
				inventory_showValue(sp24);
			}
		}
		if (func_80094348(arg0, 1) == 0)
		{
			switch (arg0->unk64[3])
			{
			case 0:
				if (bainput_func_80097C7C(arg0) != 0)
				{
					arg0->unk64[3] = 1U;
					func_80094E40(func_80094510(arg0));
					func_80094C88(arg0);
					return;
				}
				break;
			case 1:
				func_80094824(arg0);
				if (func_80094DA8(arg0) != 0)
				{
					arg0->unk64[3] = 2U;
					func_80094C88(arg0);
					return;
				}
				break;
			case 2:
				func_80094824(arg0);
				if (func_80094DA8(arg0) == 0)
				{
					arg0->unk64[3] = 0U;
				}
				break;
			}
		}
	}
}

int func_800949BC(PlayerState* arg0)
{
	return func_8009E674(arg0, 0x80000) || (_bafpctrl_entrypoint_5(arg0) && _baeggfire_entrypoint_8(arg0));
}

s32 func_80094A10(PlayerState* arg0)
{
	s32 nextEggType;
	s32 startEggType;

	startEggType = func_80094510(arg0);
	if (func_800949BC(arg0) != 0)
	{
		return startEggType;
	}
	do
	{
		//arg0->unk64[1] points to the index in the egg cycle
		arg0->unk64[1]++;
		nextEggType = func_80094510(arg0);
		if (nextEggType == 0)
		{
			arg0->unk64[1] = 0U;
			nextEggType = func_80094510(arg0);
		}
	} //Returns true if we have the ability for the associated egg type
	while (_gcegg_entrypoint_6(nextEggType) == 0);

	if (nextEggType != startEggType)
	{
		func_80094E40(nextEggType);
	}
	return nextEggType;
}

void func_80094AB4(PlayerState* arg0)
{
	s32 eggType;
	if (func_80094348(arg0, 2) == 0)
	{
		eggType = func_80094C64(arg0, (s32)arg0->unk64[1]);
		if (eggType != 0)
		{
			//If egg type is unlocked
			if (_gcegg_entrypoint_6(eggType) != 0)
			{
				//Show amount of eggs we have of the given type
				inventory_showValue(_gcegg_entrypoint_5(eggType));
			}
		}
	}
}

s32 func_80094B14(PlayerState* arg0)
{
    s32 item;

    item = _gcegg_entrypoint_5(func_80094510(arg0));
    if (baflag_isTrue(arg0, 0x34) != 0
        || (func_80094348(arg0, 4) == 0 && inventory_hasZeroItems(item) != 0))
    {
        inventory_showValue(item);
        func_800FC660(0xF);
        return 0;
    }
    if (func_80094510(arg0) == 5) {
        if (_character_findCharOfTransform(0x11) != -1) {
            return 0;
        }
    }
    return 1;
}

s32 func_80094BC0(PlayerState* arg0)
{
    if (func_80094348(arg0, 4) != 0)
    {
        return 1;
    }
    return inventory_getValue(_gcegg_entrypoint_5(func_80094510(arg0)));
}

void func_80094C0C(PlayerState* arg0, s32 arg1)
{
    if (func_80094348(arg0, 4) == 0)
    {
        if (arg1 != 2 || bs_getDragonKazooieState() == 0)
        {
            inventory_decrementValue(_gcegg_entrypoint_5(arg1));
        }
    }
}

//Get the egg type at the given index
s32 func_80094C64(PlayerState* arg0, s32 eggCycleIndex)
{
    return D_80117E30[arg0->unk64[0]][eggCycleIndex];
}

void func_80094C88(PlayerState* arg0)
{
    s32 var_s0;
    s32 i;

    i = 0;
    var_s0 = func_80094C64(arg0, 0);
    while (var_s0 != 0)
    {
        if (_gcegg_entrypoint_6(var_s0) != 0)
        {
            inventory_showValue(_gcegg_entrypoint_5(var_s0));
        }
        i++;
        var_s0 = func_80094C64(arg0, i);
    }
}

void func_80094D04(PlayerState* arg0)
{
    s32 i;
    s32 egg;
    s32 v;

    for (i = 0; (egg = func_80094C64(arg0, i)) != 0; i++)
    {
        if (i == arg0->unk64[1])
        {
            continue;
        }
        if (_gcegg_entrypoint_6(egg) == 0)
        {
            continue;
        }
        v = _gcegg_entrypoint_5(egg);
        v = func_800D1C5C(v);
        v = func_800D27C8(v);
        if (v >= 0)
        {
            func_800FAA34(v);
        }
    }
}

s32 func_80094DA8(PlayerState* arg0)
{
	s32 eggType;
	s32 eggCycleIndex;

	eggCycleIndex = 0;
	eggType = func_80094C64(arg0, 0);
	while (eggType != 0)
	{
		//If we have the egg type unlocked and the ui is being shown
		if ((_gcegg_entrypoint_6(eggType) != 0) && (func_800D27F4(func_800D1C5C(_gcegg_entrypoint_5(eggType))) == 0))
		{
			return 0;
		}
		eggCycleIndex += 1;
		eggType = func_80094C64(arg0, eggCycleIndex);
	}
	return 1;
}

void func_80094E40(s32 arg0)
{
    func_800FC660(_gcegg_entrypoint_2(arg0));
}
