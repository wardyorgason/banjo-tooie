#include "common.h"

extern s32 D_80128770;
extern s32 D_80128774[];
extern s32 D_80128778[];

typedef struct {
    s32 unk0[12];
    s32 unk30[65];
    f32 unk134;
} Unk80128770;

#define D_80128770_S ((Unk80128770 *)&D_80128770)

s32 func_800EE5D8(s32);
s32 func_800DC060(s32);
void func_800DBEFC(s32, s32, f32 *);
void func_800DF744(s32, s32);
f32 time_getDelta(void);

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
        if (D_80128770_S->unk0[i + 2])
        {
            D_80128770_S->unk0[i + 2] = func_800EE5D8(D_80128770_S->unk0[i + 2]);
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
