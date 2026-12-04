#include "core2/1E82660.h"



typedef struct {
	s16 unk0;
	s16 unk2;
	u8 unk4[4];
	s16 unk8[8];
	s32 unk18[8];
	f32* unk38[8];
	s32 unk58[8];
}UNKD_801276D0;
extern s16 D_80127750;
extern s16 D_80127752;
extern s32 D_80127754;
extern UNKD_801276D0 D_801276D0;

void func_800A8D70(s32 arg0, s32 arg1)
{
	s32 i;

	_gcstatusDll_entrypoint_1();
	if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(arg0), 0x20))
	{
		D_801276D0.unk2 = _gcstatusDll_entrypoint_11();
	}
	else
	{
		D_801276D0.unk2 = 1;
	}
	for (i = 0; i < D_801276D0.unk2; i++)
	{
		func_800A877C(i);
	}
	for (i = 0; i < 8; i++)
	{
		D_801276D0.unk8[i] = -1;
	}
	for (i = 0; i < 4; i++)
	{
		D_801276D0.unk4[i] = 0;
	}
	for (i = 0; i < 8; i++)
	{
		D_801276D0.unk38[i] = NULL;
	}
	for (i = 0; i < 8; i++)
	{
		D_801276D0.unk18[i] = 0;
	}
	D_801276D0.unk0 = 0;
}


void func_800A8E9C(void)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++) {
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0) {
			func_8010FC38(temp_a0);
		}
	}
}
void func_800A8EF0(s32 arg0, s32 arg1)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if ((D_801276D0.unk58[var_s0] != 0) && (arg1 == D_801276D0.unk18[var_s0]))
		{
			func_8010FAEC(arg0, D_801276D0.unk58[var_s0]);
		}
	}
}

void func_800A8F68(void)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		func_800A91F4(var_s0);
	}
	while (D_801276D0.unk2 != 0)
	{
		func_800A87FC(D_801276D0.unk2 - 1);
		D_801276D0.unk2 -= 1;
	}
}

s32 func_800A8FDC(void)
{
	func_800A877C(D_801276D0.unk2);
	return D_801276D0.unk2++;
}

s32 func_800A9010(void)
{
	s32 index;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			return index;
		}
	}
	return -1;
}

extern void* func_8010FB34(f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E82660/func_800A907C.s")
#else
// NONMATCHING: register allocation, frame size and a spill of $a2 differ
s32 func_800A907C(s32 arg0, s32 arg1, s32 arg2)
{
	s32 var_s0;
	s32 var_a3;

	var_s0 = arg2;
	var_a3 = arg1;
	if (var_a3 == -1)
	{
		var_a3 = func_800A9010();
	}
	if (var_a3 == -1)
	{
		return -1;
	}
	if (D_801276D0.unk38[arg0] != NULL)
	{
		return D_801276D0.unk8[arg0];
	}
	if (var_s0 == -1)
	{
		var_s0 = var_a3;
	}
	if (var_s0 >= D_801276D0.unk2)
	{
		var_s0 = D_801276D0.unk2 - 1;
	}
	D_801276D0.unk0 += 1;
	D_801276D0.unk8[arg0] = var_a3;
	D_801276D0.unk4[var_a3] += 1;
	D_801276D0.unk38[arg0] = (f32*)func_800CA334(&D_801276D0);
	D_801276D0.unk58[arg0] = (s32)func_8010FB34(D_801276D0.unk38[arg0], arg0);
	D_801276D0.unk18[arg0] = var_s0;
	if (D_801276D0.unk4[var_a3] == 1)
	{
		func_800A88C4(var_s0, D_801276D0.unk38[arg0], (s32)&D_801276D0 + var_a3);
	}
	return var_a3;
}
#endif


void func_800A91A8(s32 charIndex)
{
	s16 temp_a0;

	if (charIndex >= 0) {
		temp_a0 = D_801276D0.unk8[charIndex];
		if (temp_a0 != -1) {
			func_800A88C4(temp_a0, D_801276D0.unk38[charIndex], charIndex);
		}
	}
}

void func_800A91F4(s32 charIndex)
{
	if (charIndex >= 0)
	{
		if (D_801276D0.unk8[charIndex] != -1)
		{
			func_8010FBD4(D_801276D0.unk58[charIndex]);
			D_801276D0.unk58[charIndex] = 0;

			if (func_800A8984(D_801276D0.unk8[charIndex]) == D_801276D0.unk38[charIndex])
			{
				func_800A8948(D_801276D0.unk8[charIndex]);
			}
			func_800CA364(D_801276D0.unk38[charIndex]);
			D_801276D0.unk38[charIndex] = NULL;
			D_801276D0.unk4[D_801276D0.unk8[charIndex]]--;
			D_801276D0.unk8[charIndex] = -1;
			D_801276D0.unk0--;
		}
	}
}


void func_800A92A8(s32 arg0, s32 arg1)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0)
		{
			func_8010FE00(temp_a0, arg0, arg1);
		}
	}
}

void func_800A9318(s32 arg0)
{
	s32 i;
	s32 temp_a0;

	for (i = 0; i < 8; i++)
	{
		temp_a0 = D_801276D0.unk58[i];
		if (temp_a0 != 0)
		{
			func_8010FE34(temp_a0, arg0);
		}
	}
}

void func_800A9378(void)
{
	s32 i;

	for (i = 0; i < 8; i++)
	{
		if (D_801276D0.unk58[i] != 0 && func_800A9420(i) != 0)
		{
			func_80110164(D_801276D0.unk58[i]);
		}
	}
}
s32 func_800A93E4(s32 arg0)
{
    return D_801276D0.unk58[arg0];
}

f32* func_800A93F8(s32 arg0)
{
	return D_801276D0.unk38[arg0];
}

s32 func_800A940C(s32 arg0)
{
	return D_801276D0.unk18[arg0];
}

s32 func_800A9420(s32 arg0)
{
	return D_801276D0.unk38[arg0] == func_800A8984(D_801276D0.unk18[arg0]);
}

s32 func_800A9460(void) {
	return D_801276D0.unk0;
}

s32 func_800A946C(void) {
	return D_801276D0.unk2;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E82660/func_800A9478.s")
#else
// NONMATCHING: register allocation, frame size and delay-slot filling differ
s32 func_800A9478(s32 arg0)
{
	s32 ret = -1;
	s32 i;

	for (i = 0; i < 8; i++)
	{
		if (func_800F6438(i))
		{
			if (arg0 == D_801276D0.unk18[i])
			{
				// asm sets ret (s1) in the delay slot after the call, whatever it returns
				ret = i;
				if (func_800A9420(i))
				{
					break;
				}
			}
		}
	}
	return ret;
}
#endif

extern f32 D_80125600;
extern UNKD_801276D0 D_801276F0;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E82660/func_800A9514.s")
#else
// NONMATCHING: register allocation, one stack slot and delay-slot filling differ
void func_800A9514(s32 arg0, f32* arg1)
{
	u8* p;
	f32 dist;
	f32 d;
	f32 pos[3];

	dist = D_80125600;
	p = (u8*)&D_801276D0;
	do
	{
		if (((UNKD_801276D0*)p)->unk38[0] != NULL)
		{
			func_800CA7E4((s32)((UNKD_801276D0*)p)->unk38[0], pos);
			d = ml_vec3f_distance_sq(pos, arg1);
			if (d < dist)
			{
				dist = d;
				ml_vec3f_copy(arg0, pos);
			}
		}
		p += 4;
	} while (p != (u8*)&D_801276F0);
}
#endif

extern void* func_80110068(void*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E82660/func_800A95C4.s")
#else
// NONMATCHING: register allocation and delay-slot filling differ (pointer walk from &D_801276D0 to &D_801276F0)
void func_800A95C4(void)
{
	u8* p;
	f32* cur;
	f32* prev;
	s32 temp;

	p = (u8*)&D_801276D0;
	do
	{
		cur = ((UNKD_801276D0*)p)->unk38[0];
		if (cur != NULL)
		{
			prev = cur;
			cur = func_800CA384(cur);
			((UNKD_801276D0*)p)->unk38[0] = cur;
			if (cur != prev && func_800A8984(((UNKD_801276D0*)p)->unk18[0]) == prev)
			{
				func_800A88C4(((UNKD_801276D0*)p)->unk18[0], ((UNKD_801276D0*)p)->unk38[0], 0);
			}
		}
		temp = ((UNKD_801276D0*)p)->unk58[0];
		if (temp != 0)
		{
			((UNKD_801276D0*)p)->unk58[0] = (s32)func_80110068(temp, ((UNKD_801276D0*)p)->unk38[0]);
		}
		p += 4;
	} while (p != (u8*)&D_801276F0);
}
#endif

s32 func_800A965C(void) {
	return 4 - D_801276D0.unk2;
}

s32 func_800A9670(s32* arg0) {
	s32 index;
	s32 count = 0;
	for (index = 0; index < 4; index++)
	{
		if (D_801276D0.unk4[index] == 0)
		{
			arg0[count] = index;
			count++;
		}
	}
	return count;
}

s32 func_800A96F0(s32 arg0)
{
	s32 var_s0;
	for (var_s0 = 0; var_s0 < 8; var_s0++)
	{
		if (arg0 == D_801276D0.unk8[var_s0])
		{
			return var_s0;
		}
	}
	return -1;
}

s32 func_800A9768(s32 arg0)
{
	s32 index;
	for (index = 0; index < 8; index++)
	{
		if (arg0 == D_801276D0.unk8[index])
		{
			return D_801276D0.unk18[index];
		}
	}
	return -1;
}

void func_800A9800(void)
{
	func_800A9828(0, 0, 0);
}

void func_800A9828(s32 arg0, s32 arg1, s32 arg2) 
{
    D_80127754 = arg0;
    if (arg1 != 0) 
    {
        D_80127750 = (s16) arg1;
    } 
    else 
    {
        D_80127750 = 0x130;
    }
    if (arg2 != 0) 
    {
        D_80127752 = (s16) arg2;
    } 
    else 
    {
        D_80127752 = 0xE4;
    }
    func_800E7F60();
    func_800A8D00(D_80127750, D_80127752);
}

s32 func_800A989C(void)
{
	s32 var_v0;


	if (D_80127754 != 0)
	{
		var_v0 = D_80127754;
	}
	else
	{
		var_v0 = func_80014F00();

	}
	return var_v0;
}