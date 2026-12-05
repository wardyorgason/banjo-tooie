#include "nc/ba/1p.h"

s32 ncba1p_entrypoint_0() 
{
    return 0x54;
}

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
    f32 unk30[3];
    f32 unk3C[3];
    f32 unk48;
    s32 unk4C;
    u8 unk50;
    u8 unk51;
} Ncba1pData;

typedef struct {
    Ncba1pData *data;
} Ncba1p;

f32 ml_normalizeAngle_f(f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
s32 func_80110840(void);
s32 func_800F7B9C(s32, u32);
void ncba1p_entrypoint_3(Ncba1p *, f32[3], f32[3]);
void func_808000A0_ncba1p(Ncba1p *, f32[3], f32[3]);
void func_80800230_ncba1p(Ncba1p *, f32[3], f32[3]);
void func_801163A0(Ncba1p *, f32);
void func_80111410(Ncba1p *, f32[3], f32[3], f32);
void func_8011607C(Ncba1p *, s32);
s32 _plcamera_entrypoint_1(s32);
void ml_vec3f_clear(f32[3]);
void func_80111590(Ncba1p *, f32, f32, f32, f32);

s32 func_80800008_ncba1p(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    return ml_vec3f_distance(arg1, arg2) < 40.0f;
}

void func_8080004C_ncba1p(Ncba1p *arg0, s32 arg1)
{
    s32 temp = func_80110840();

    if (!arg0->data->unk51)
    {
        func_800F7B9C(temp, arg1);
        arg0->data->unk51 = 1;
    }
}

s32 timer_reachedZero(f32 *);
f32 func_800F130C(f32, f32, f32, f32, f32);
f32 func_800F1DCC(f32, f32);
void ncba1p_entrypoint_5(Ncba1p *, s32);
void func_80110728(Ncba1p *, s32);
void func_801107F0(Ncba1p *, f32 *);
void func_80110818(Ncba1p *, f32 *);

void func_808000A0_ncba1p(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    s32 i;
    f32 one = 1.0f;
    f32 phase;

    timer_reachedZero(&arg0->data->unk48);
    phase = arg0->data->unk48 * one;
    func_801163A0(arg0, phase);
    for (i = 0; i < 3; i++)
    {
        arg0->data->unk0[i] = func_800F130C(arg0->data->unk48, one, 0.0f, arg0->data->unk30[i], arg0->data->unk18[i]);
        arg0->data->unkC[i] = ml_normalizeAngle_f(arg0->data->unk3C[i] + func_800F130C(arg0->data->unk48, 0.5f, 0, 0, func_800F1DCC(arg0->data->unk24[i], arg0->data->unk3C[i])));
    }
    if (0.0f == arg0->data->unk48)
    {
        ncba1p_entrypoint_5(arg0, 2);
    }
    if (func_80800008_ncba1p(arg0, arg0->data->unk0, arg0->data->unk18))
    {
        func_8080004C_ncba1p(arg0, 0x62);
    }
    ml_vec3f_copy(arg1, arg0->data->unk0);
    ml_vec3f_copy(arg2, arg0->data->unkC);
}

void func_80800230_ncba1p(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    s32 i;
    f32 one = 1.0f;
    f32 phase;

    timer_reachedZero(&arg0->data->unk48);
    phase = one - arg0->data->unk48 * one;
    func_801163A0(arg0, phase);
    for (i = 0; i < 3; i++)
    {
        arg0->data->unk0[i] = func_800F130C(arg0->data->unk48, one, 0.0f, arg0->data->unk18[i], arg1[i]);
        arg0->data->unkC[i] = ml_normalizeAngle_f(arg0->data->unk24[i] + func_800F130C(arg0->data->unk48, one, 0.5f, 0.0f, func_800F1DCC(arg2[i], arg0->data->unk24[i])));
    }
    if (0.0f == arg0->data->unk48)
    {
        ncba1p_entrypoint_5(arg0, 4);
    }
    if (!func_80800008_ncba1p(arg0, arg0->data->unk18, arg0->data->unk0))
    {
        func_8080004C_ncba1p(arg0, 0x63);
    }
    ml_vec3f_copy(arg1, arg0->data->unk0);
    ml_vec3f_copy(arg2, arg0->data->unkC);
}

void func_808003DC_ncba1p(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    func_801163A0(arg0, 0.0f);
    ml_vec3f_copy(arg0->data->unk0, arg0->data->unk18);
    if (arg0->data->unk50)
    {
        func_80111410(arg0, arg0->data->unk24, arg0->data->unkC, 120.0f);
    }
    else
    {
        ml_vec3f_copy(arg0->data->unkC, arg0->data->unk24);
    }
    ml_vec3f_copy(arg1, arg0->data->unk0);
    ml_vec3f_copy(arg2, arg0->data->unkC);
}

void ncba1p_entrypoint_1(Ncba1p *arg0)
{
    if (!_plcamera_entrypoint_1(func_80110840()))
    {
        ml_vec3f_clear(arg0->data->unk0);
        ml_vec3f_clear(arg0->data->unkC);
        ml_vec3f_clear(arg0->data->unk18);
        ml_vec3f_clear(arg0->data->unk24);
        ml_vec3f_clear(arg0->data->unk30);
        ml_vec3f_clear(arg0->data->unk3C);
        arg0->data->unk4C = 0;
        arg0->data->unk50 = 1;
        arg0->data->unk51 = 0;
        func_80111590(arg0, 10.0f, 20.0f, 120.0f, 300.0f);
    }
}

void ncba1p_entrypoint_2(Ncba1p *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    arg0->data->unk4C = 2;
    arg0->data->unk50 = 0;
    ncba1p_entrypoint_3(arg0, sp24, sp18);
}

void ncba1p_entrypoint_3(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    if (arg0->data->unk4C != 4 && arg0->data->unk4C != 0)
    {
        func_8011607C(arg0, 0);
    }
    switch (arg0->data->unk4C)
    {
        case 1:
            func_808000A0_ncba1p(arg0, arg1, arg2);
            break;
        case 2:
            func_808003DC_ncba1p(arg0, arg1, arg2);
            break;
        case 3:
            func_80800230_ncba1p(arg0, arg1, arg2);
            break;
        case 4:
            break;
    }
}

void ncba1p_entrypoint_4(Ncba1p *arg0, s32 arg1)
{
    arg0->data->unk50 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/ncba1p_entrypoint_5.s")
#else
// NONMATCHING: switch constants held in a2/v1 in the original vs re-materialised in at here, some tests inverted (bne vs beq to the same block), beql vs beq for the case-2 test, and the tail `b` sits at the end of the previous case body; jal list identical
void ncba1p_entrypoint_5(Ncba1p *arg0, s32 arg1)
{
    switch (arg0->data->unk4C)
    {
        case 1:
            if (arg1 != 1)
            {
                func_8080004C_ncba1p(arg0, 0x62);
            }
            break;
        case 3:
            if (arg1 != 3)
            {
                func_8080004C_ncba1p(arg0, 0x63);
            }
            break;
    }
    switch (arg1)
    {
        case 1:
            func_80110728(arg0, 1);
            if (arg0->data->unk4C == 3)
            {
                ml_vec3f_copy(arg0->data->unk30, arg0->data->unk0);
                ml_vec3f_copy(arg0->data->unk3C, arg0->data->unkC);
            }
            else
            {
                func_801107F0(arg0, arg0->data->unk0);
                func_80110818(arg0, arg0->data->unkC);
                func_801107F0(arg0, arg0->data->unk30);
                func_80110818(arg0, arg0->data->unk3C);
            }
            arg0->data->unk48 = 1.0f;
            arg0->data->unk51 = 0;
            break;
        case 2:
            break;
        case 3:
            arg0->data->unk48 = 1.0f;
            arg0->data->unk51 = 0;
            break;
        case 4:
            func_801163A0(arg0, 1.0f);
            func_80110728(arg0, 0);
            break;
    }
    arg0->data->unk4C = arg1;
}
#endif

void ncba1p_entrypoint_6(Ncba1p *arg0, f32 arg1[3])
{
    ml_vec3f_copy(arg0->data->unk18, arg1);
}

void ncba1p_entrypoint_7(Ncba1p *arg0, f32 arg1[3])
{
    arg0->data->unk24[0] = ml_normalizeAngle_f(arg1[0]);
    arg0->data->unk24[1] = ml_normalizeAngle_f(arg1[1]);
    arg0->data->unk24[2] = ml_normalizeAngle_f(arg1[2]);
}

void ncba1p_entrypoint_8(Ncba1p *arg0, f32 arg1[3])
{
    ml_vec3f_copy(arg1, arg0->data->unk24);
}

f32 ncba1p_entrypoint_9(Ncba1p *arg0)
{
    return arg0->data->unkC[1];
}

s32 ncba1p_entrypoint_10(Ncba1p *arg0)
{
    return arg0->data->unk4C;
}

f32 ncba1p_entrypoint_11(Ncba1p *arg0)
{
    return arg0->data->unk48;
}

void ncba1p_entrypoint_12(Ncba1p *arg0, f32 arg1)
{
    arg0->data->unk48 = arg1;
}

void ncba1p_entrypoint_13(Ncba1p *arg0, f32 arg1[3], f32 arg2[3])
{
    ml_vec3f_copy(arg1, arg0->data->unk0);
    ml_vec3f_copy(arg2, arg0->data->unkC);
}
