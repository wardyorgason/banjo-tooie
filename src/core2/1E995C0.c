#include "common.h"

extern s32 D_80128770;
extern s32 D_80128774[];
extern s32 D_80128778[];

typedef struct {
    s32 unk0[2];
    s32 unk8[2];
    s32 unk10[2];
    s32 unk18[2];
    s32 unk20[2][2];
    s32 unk30[60];
    f32 unk120[2];
    f32 unk128[2];
    f32 unk130;
    f32 unk134;
    s32 unk138[2];
} Unk80128770;

#define D_80128770_S ((Unk80128770 *)&D_80128770)

s32 func_800EE5D8(s32);
s32 func_800DC060(s32);
void func_800DBEFC(s32, s32, f32 *);
void func_800DF744(s32, s32);
f32 time_getDelta(void);
void func_800E3CB8(f32 *, f32 *);
void func_800E3C8C(f32, f32);
void func_800E3980(f32 *);
void func_800E44FC(s32);
void func_800DF738(void *);
void func_800DF7DC(s32);
void func_800DF818(s32);
void func_800DF4B0(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
s32 func_800EA340(void);
void _glid_entrypoint_5(s32, s32);
void _glid_entrypoint_6(s32, s32);

void func_800BFCD0(s32 arg0, s32 arg1)
{
    D_80128770_S->unk30[arg0] = arg1;
    if (D_80128770_S->unk30[0] < arg0)
    {
        D_80128770_S->unk30[0] = arg0;
    }
}

void func_800BFD00(void)
{
    s32 i;
    for (i = 1; i <= D_80128770_S->unk30[0]; i++)
    {
        func_800DF744(i, D_80128770_S->unk30[i]);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E995C0/func_800BFD6C.s")

void func_800BFF28()
{
    _gcskyDll_entrypoint_0(&D_80128770);
}

void func_800BFF4C()
{
    _gcskyDll_entrypoint_1(&D_80128770);
}

void func_800BFF70(void)
{
    D_80128770_S->unk134 += time_getDelta();
}

s32 func_800BFFA0(s32 arg0)
{
    return D_80128778[arg0];
}

s32 func_800BFFB4(s32 arg0, s32 arg1, f32 *arg2)
{
    s32 temp = (&D_80128770)[arg0];
    if (temp)
    {
        func_800DBEFC(temp, arg1, arg2);
        return 1;
    }
    return 0;
}

void func_800BFFF4(void)
{
    s32 i;
    for (i = 0; i < 2; i++)
    {
        if (D_80128770_S->unk8[i])
        {
            D_80128770_S->unk8[i] = func_800EE5D8(D_80128770_S->unk8[i]);
        }
        if (D_80128770_S->unk0[i])
        {
            D_80128770_S->unk0[i] = func_800DC060(D_80128770_S->unk0[i]);
        }
    }
}

void func_800C0064(s32 arg0)
{
    _gcskyDll_entrypoint_2(&D_80128770, arg0);
}
