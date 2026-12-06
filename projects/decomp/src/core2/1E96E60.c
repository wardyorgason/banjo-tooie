#include "core2/1E96E60.h"

extern s32 D_80128410[];
extern s32 D_80128434;
extern s16 D_8012844C;
extern s32 D_80128444[];
extern s32 D_80128414[];
extern s32 D_80128420[];
extern s32 D_8012842C[];
extern s32 D_80128438[];
extern s16 D_8012844E;
extern f32 D_80128450;
extern s32 D_80128454;
extern s32 D_801284C8[];

void _gccubeDll_entrypoint_3(s32*, s32);
void _gccubeDll_entrypoint_4(s32*, s32);
void func_8010A874(s32);
void func_800D3104(s32, s32*);
void func_800E9DF8(void);
void func_800D2EE4(void);
s32 func_800BE09C(s32*, s32*);
void func_800BDBC4(s32*);
void func_800E9CF4(s16*);

void func_800BD570()
{
    _gccubeDll_entrypoint_1(&D_80128410);
}

void func_800BD594(s32 arg0)
{
    if (func_800EA068(0x200))
    {
        func_8010A874(arg0);
    }
    else
    {
        func_800D3104(arg0, &D_80128410);
    }
}

void func_800BD5DC()
{
    _gccubeDll_entrypoint_2(&D_80128410);
}

void func_800BD600(void)
{
    D_80128410[0] = (s32)defrag((void*)D_80128410[0]);
    D_80128454 = (s32)defrag((void*)D_80128410[17]);
    func_800E9DF8();
    func_800D2EE4();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BD64C.s")
#else
// NONMATCHING: mul.s operand order swapped; loop end address reloc is D_80128410+12 instead of D_8012841C
void func_800BD64C(s32* arg0, f32* arg1)
{
    s32 i;
    s32 v;
    s32 lo;
    f32 val;

    for (i = 0; i < 3; i++)
    {
        val = arg1[i];
        if (val >= 0.0f)
        {
            arg0[i] = (s32)(val * ((f32*)D_80128410)[16]);
        }
        else
        {
            arg0[i] = (s32)((val * ((f32*)D_80128410)[16]) + -1.0f);
        }
        v = arg0[i];
        lo = D_80128410[i + 1];
        if (v < lo)
        {
            arg0[i] = lo;
            v = lo;
        }
        if (D_80128410[i + 4] < v)
        {
            arg0[i] = D_80128410[i + 4];
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BD708.s")
#else
// NONMATCHING: mul.s operand order swapped; loop end address reloc is D_80128410+12 instead of D_8012841C
void func_800BD708(s32* arg0, s32* arg1, f32* arg2, f32* arg3, f32 arg4)
{
    s32 i;
    f32 m;
    f32 v;
    s32 lo;

    for (i = 0; i < 3; i++)
    {
        m = (arg2[i] <= arg3[i]) ? arg2[i] : arg3[i];
        v = m - arg4;
        if (v >= 0.0f)
        {
            arg0[i] = (s32)(v * ((f32*)D_80128410)[16]);
        }
        else
        {
            arg0[i] = (s32)((v * ((f32*)D_80128410)[16]) + -1.0f);
        }
        lo = D_80128410[i + 1];
        if (arg0[i] < lo)
        {
            arg0[i] = lo;
        }
        m = (arg3[i] <= arg2[i]) ? arg2[i] : arg3[i];
        v = m + arg4;
        if (v >= 0.0f)
        {
            arg1[i] = (s32)(v * ((f32*)D_80128410)[16]);
        }
        else
        {
            arg1[i] = (s32)((v * ((f32*)D_80128410)[16]) + -1.0f);
        }
        if (D_80128410[i + 4] < arg1[i])
        {
            arg1[i] = D_80128410[i + 4];
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BD860.s")
#else
// NONMATCHING: register allocation and load order in loop differ (same ops)
void func_800BD860(s32 arg0, s32* arg1)
{
    s32 x;
    s32 q;
    s32 r;
    s32 i;

    x = (arg0 - D_80128410[0]) >> 3;
    q = x / D_80128410[8];
    arg1[2] = q;
    r = x - q * D_80128410[8];
    q = r / D_80128410[7];
    arg1[1] = q;
    arg1[0] = r - q * D_80128410[7];
    for (i = 0; i < 3; i++)
    {
        arg1[i] = arg1[i] + D_80128410[i + 1];
    }
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
} Cube_1E96E60;

s32 func_800BD948(Cube_1E96E60* arg0)
{
    s32 ret;

    if (arg0 == (Cube_1E96E60*)(D_80128410 + 0xD))
    {
        ret = -1;
    }
    else
    {
        ret = arg0 - (Cube_1E96E60*)D_80128410[0];
    }
    return ret;
}

s32 func_800BD97C(s32* arg0)
{
	s32 sp3C[3];
	s32 sp30[3];
	s32 i;
	for (i = 0; i < 3; i++) 
	{
		if (arg0[i] >= 0)
		{
			sp3C[i] = (s32)(arg0[i] * D_80128450);
		}
		else
		{
			sp3C[i] = (s32)((arg0[i] * D_80128450) + -1.0f);
		}
	}
	if ((sp3C[0] < D_80128410[1]) || (sp3C[1] < D_80128410[2]) || (sp3C[2] < D_80128410[3]) || (D_80128410[4] < sp3C[0]) || (D_80128410[5] < sp3C[1]) || (D_80128410[6] < sp3C[2]))
	{
		return -1;
	}
	ml_getdiff_vec3i(sp30, sp3C, &D_80128410[1]);
	return sp30[0] + (sp30[1] * D_80128410[7]) + (sp30[2] * D_80128410[8]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BDAD4.s")
#else
// NONMATCHING: instruction order of the two multiplies and the final adds
s32* func_800BDAD4(s32* arg0)
{
    s32* p;

    if ((arg0[0] < D_80128410[1]) || (arg0[1] < D_80128410[2]) || (arg0[2] < D_80128410[3]) || (D_80128410[4] < arg0[0]) || (D_80128410[5] < arg0[1]) || (D_80128410[6] < arg0[2]))
    {
        return D_80128444;
    }
    p = (s32*)(D_80128410[0] + (arg0[2] - D_80128410[3]) * D_80128410[8] * 8);
    p = (s32*)((s32)p + (arg0[0] - D_80128410[1]) * 8);
    p = (s32*)((s32)p + (arg0[1] - D_80128410[2]) * D_80128410[7] * 8);
    return p;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BDB9C.s")
#else
// NONMATCHING: t6/t7 swapped between the base pointer load and the index shift
s32 func_800BDB9C(s32 arg0)
{
    Cube_1E96E60* ret;

    if (arg0 < 0)
    {
        ret = (Cube_1E96E60*)D_80128444;
    }
    else
    {
        ret = &((Cube_1E96E60*)D_80128410[0])[arg0];
    }
    return (s32)ret;
}
#endif

void func_800BDBC4(s32* arg0)
{
    func_800BDB9C(func_800BD97C(arg0));
}

void func_800BDBEC(f32* arg0)
{
    s32 sp1C[3];

    sp1C[0] = (s32)arg0[0];
    sp1C[1] = (s32)arg0[1];
    sp1C[2] = (s32)arg0[2];
    func_800BDBC4(sp1C);
}

s32* func_800BDC44(void)
{
    return D_80128444;
}

s32 func_800BDC50()
{
    return D_80128434;
}

s32 func_800BDC5C(void)
{
    return D_8012844C;
}

void func_800BDC68(s32 arg0)
{
    _gccubeDll_entrypoint_3(&D_80128410, arg0);
}

void func_800BDC90(s32 arg0)
{
    _gccubeDll_entrypoint_4(&D_80128410, arg0);
}

void func_800BDCB8()
{
    _gccubeDll_entrypoint_0(&D_80128410);
}

void func_800BDCDC()
{
    _gccubeDll_entrypoint_5(&D_80128410);
}

void func_800BDD00()
{
    _gccubeDll_entrypoint_6(&D_80128410);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BDD24.s")
#else
// NONMATCHING: frame size (120 vs 112), register choice, scheduling, first loop end test (bne vs sltu)
extern s16* D_80128458[];
s32 func_800E9DC4(s16*);

s16** func_800BDD24(s32* arg0)
{
    s32 sp58[3];
    s32 c[3];
    s32 i;
    s32 idx;
    s32 base;
    s32 count;
    f32 f;
    s32 off;

    for (i = 0; i < 3; i++)
    {
        if (arg0[i] >= 0)
        {
            f = arg0[i] * D_80128450;
        }
        else
        {
            f = (f32)arg0[i] * D_80128450;
        }
        sp58[i] = (s32)(f - (f32)D_80128410[i + 1]);
    }
    count = 0;
    if ((sp58[0] > 0) && (sp58[0] < D_80128410[10] - 1) && (sp58[1] > 0) && (sp58[1] < D_80128410[11] - 1) && (sp58[2] > 0) && (sp58[2] < D_80128410[12] - 1))
    {
        base = D_80128410[8] * (sp58[2] - 1) + sp58[0];
        base += (sp58[1] - 1) * D_80128410[7];
        base -= 1;
        for (c[0] = 0; c[0] < 3; c[0]++)
        {
            idx = base;
            for (c[1] = 0; c[1] < 3; c[1]++)
            {
                for (c[2] = 0; c[2] < 3; c[2]++)
                {
                    off = idx * 8;
                    if (func_800E9DC4((s16*)(off + D_80128410[0])) != 0)
                    {
                        D_80128458[count] = (s16*)(off + D_80128410[0]);
                        count++;
                    }
                    idx++;
                }
                idx += D_80128410[7] - 3;
            }
            base += D_80128410[8];
            idx = base;
        }
    }
    else
    {
        for (c[0] = sp58[0] - 1; c[0] < sp58[0] + 2; c[0]++)
        {
            if ((c[0] >= 0) && (c[0] < D_80128410[10]))
            {
                for (c[1] = sp58[1] - 1; c[1] < sp58[1] + 2; c[1]++)
                {
                    if ((c[1] >= 0) && (c[1] < D_80128410[11]))
                    {
                        for (c[2] = sp58[2] - 1; c[2] < sp58[2] + 2; c[2]++)
                        {
                            if ((c[2] >= 0) && (c[2] < D_80128410[12]))
                            {
                                idx = D_80128410[8] * c[2] + c[0] + c[1] * D_80128410[7];
                                off = idx * 8;
                                if (func_800E9DC4((s16*)(off + D_80128410[0])) != 0)
                                {
                                    D_80128458[count] = (s16*)(off + D_80128410[0]);
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    D_80128458[count] = 0;
    return D_80128458;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BE09C.s")
#else
// NONMATCHING: frame size (120 vs 112), register choice, scheduling, first loop end test (bne vs sltu)
s32 func_800E9DCC(s16*);

s32 func_800BE09C(s32* arg0, s32* arg1)
{
    s32 sp58[3];
    s32 c[3];
    s32 i;
    s32 idx;
    s32 base;
    s32 count;
    f32 f;
    s32 off;

    for (i = 0; i < 3; i++)
    {
        if (arg1[i] >= 0)
        {
            f = arg1[i] * D_80128450;
        }
        else
        {
            f = (f32)arg1[i] * D_80128450;
        }
        sp58[i] = (s32)(f - (f32)D_80128410[i + 1]);
    }
    count = 0;
    if ((sp58[0] > 0) && (sp58[0] < D_80128410[10] - 1) && (sp58[1] > 0) && (sp58[1] < D_80128410[11] - 1) && (sp58[2] > 0) && (sp58[2] < D_80128410[12] - 1))
    {
        base = D_80128410[8] * (sp58[2] - 1) + sp58[0];
        base += (sp58[1] - 1) * D_80128410[7];
        base -= 1;
        for (c[0] = 0; c[0] < 3; c[0]++)
        {
            idx = base;
            for (c[1] = 0; c[1] < 3; c[1]++)
            {
                for (c[2] = 0; c[2] < 3; c[2]++)
                {
                    off = idx * 8;
                    if (func_800E9DCC((s16*)(off + D_80128410[0])) != 0)
                    {
                        arg0[count] = off + D_80128410[0];
                        count++;
                    }
                    idx++;
                }
                idx += D_80128410[7] - 3;
            }
            base += D_80128410[8];
            idx = base;
        }
    }
    else
    {
        for (c[0] = sp58[0] - 1; c[0] < sp58[0] + 2; c[0]++)
        {
            if ((c[0] >= 0) && (c[0] < D_80128410[10]))
            {
                for (c[1] = sp58[1] - 1; c[1] < sp58[1] + 2; c[1]++)
                {
                    if ((c[1] >= 0) && (c[1] < D_80128410[11]))
                    {
                        for (c[2] = sp58[2] - 1; c[2] < sp58[2] + 2; c[2]++)
                        {
                            if ((c[2] >= 0) && (c[2] < D_80128410[12]))
                            {
                                idx = D_80128410[8] * c[2] + c[0] + c[1] * D_80128410[7];
                                off = idx * 8;
                                if (func_800E9DCC((s16*)(off + D_80128410[0])) != 0)
                                {
                                    arg0[count] = off + D_80128410[0];
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}

#endif

s32* func_800BE3F8(f32* arg0)
{
    s32 sp1C[3];
    s32 idx;

    ml_vec3f_to_vec3i(sp1C, arg0);
    idx = func_800BE09C(D_801284C8, sp1C);
    D_801284C8[idx] = 0;
    return D_801284C8;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E96E60/func_800BE444.s")
#else
// NONMATCHING: original forms the D_80128538 base in a0 (lui/addiu) before indexing; ours folds it into lui at/addu at
extern s32 D_80128538[];

s32* func_800BE444(f32* arg0)
{
    s32 sp1C[3];
    s32 n;

    ml_vec3f_to_vec3i(sp1C, arg0);
    n = func_800BE09C(D_80128538, sp1C);
    if (func_800E9DCC((s16*)D_80128444))
    {
        D_80128538[n] = (s32)D_80128444;
        n++;
    }
    D_80128538[n] = 0;
    return D_80128538;
}
#endif

void func_800BE4C4(void)
{
    s16* p;
    s16* end;

    p = (s16*)D_80128410[0];
    end = (s16*)(D_80128410[0] + D_80128410[9] * 8);
    for (; p < end; p += 4)
    {
        func_800E9CF4(p);
    }
    func_800E9CF4((s16*)D_80128444);
}

void func_800BE52C(s32* arg0, s32* arg1)
{
    *arg0 = D_80128410[0];
    *arg1 = D_80128410[0] + D_80128410[9] * 8;
}

void func_800BE554(s32* arg0, s32* arg1)
{
    ml_vec3i_copy(arg0, D_80128414);
    ml_vec3i_copy(arg1, D_80128420);
}

void func_800BE58C(s32* arg0, s32* arg1)
{
    ml_vec3i_copy(arg0, D_80128438);
    ml_vec3i_copy(arg1, D_8012842C);
}

void* func_800BE5C4(Cube_1E96E60* arg0)
{
    if (arg0 == (Cube_1E96E60*)(D_80128410 + 0xD))
    {
        return &D_8012844E;
    }
    return &((u8*)D_80128410[17])[arg0 - (Cube_1E96E60*)D_80128410[0]];
}
