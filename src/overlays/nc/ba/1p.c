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
    u8 pad30[0x18];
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/func_808000A0_ncba1p.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/func_80800230_ncba1p.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/func_808003DC_ncba1p.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/ncba1p_entrypoint_1.s")

void ncba1p_entrypoint_2(Ncba1p *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    arg0->data->unk4C = 2;
    arg0->data->unk50 = 0;
    ncba1p_entrypoint_3(arg0, sp24, sp18);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/ncba1p_entrypoint_3.s")

void ncba1p_entrypoint_4(Ncba1p *arg0, s32 arg1)
{
    arg0->data->unk50 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/1p/ncba1p_entrypoint_5.s")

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
