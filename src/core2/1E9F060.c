#include "core2/1E9F060.h"

extern f32 D_801258AC;
extern f32 D_801258A0;
extern f32 D_801258A4;

/* prototypes and data for this unit */
extern u8 D_8012AA20[];
extern u8 D_8012AA23[];
extern s32 D_8011A890;
void func_800C57C0(void);
void func_800BF48C(s32, s32, s32);
void func_800C5968(s32, s32, s32, f32);
void func_800C5EB8(UNKfunc_800C68A0_ARG0*, f32, s32, s32, f32*, s32, void*);
void func_800AAD28(void*);
void func_800AAAE0(void*);
void func_800FB508(void*, void*);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
s32 func_800C69FC(void);
s32 func_800C5E14(UNKfunc_800C68A0_ARG0*);
void func_800C5F40(UNKfunc_800C68A0_ARG0*, void*, s32);
s32 func_8001210C(s32);
void func_800C6038(UNKfunc_800C68A0_ARG0*);
extern f32 D_801258A8;

void func_800C5770(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C5778.s")
#else
// NONMATCHING: only the base register ($v0 vs $v1) and the 0xFF register are swapped
extern u8 D_8012AA20[];
void func_800C5778(void)
{
	u8 v = 0xFF;
	u8* p = D_8012AA20;

	p[0x11] = 0;
	p[0x10] = v;
	*(f32*)&p[4] = 0.0f;
	*(f32*)&p[0] = *(f32*)&p[4];
	p[0xF] = v;
	p[0xE] = v;
	p[0xD] = v;
	p[0xC] = v;
	p[0xB] = v;
	p[0xA] = v;
	p[0x9] = v;
	p[0x8] = v;
}
#endif

void func_800C57C0(void)
{
	func_800BF48C(D_8012AA20[8], D_8012AA20[9], D_8012AA20[0xA]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C57F0.s")
#else
// NONMATCHING: only register choice ($f12/$f14, $s0 base) and two instruction orders differ
void func_800C57F0(void)
{
	f32 delta;
	u8* p;

	if (D_8012AA20[0x11] != 0) {
		delta = time_getDelta();
		*(f32*)&D_8012AA20[0] = ml_max_f(*(f32*)&D_8012AA20[0] - delta, 0.0f);
		p = D_8012AA20;
		do {
			p[8] = ml_map_f(*(f32*)&D_8012AA20[0], *(f32*)&D_8012AA20[4], 0.0f,
			                (f32)p[0xE], (f32)p[0xB]);
			p++;
		} while (p != D_8012AA23);
		func_800C57C0();
		if (*(f32*)&D_8012AA20[0] == 0.0f) {
			D_8012AA20[0x11] = 0;
		}
	}
}
#endif

typedef struct {
	f32 unk0;
	f32 unk4;
	u8 unk8;
	u8 unk9;
	u8 unkA;
	u8 unkB;
	u8 unkC;
	u8 unkD;
	u8 unkE;
	u8 unkF;
	u8 unk10;
	u8 unk11;
} Struct_8012AA20;
#define S_AA20 (*(Struct_8012AA20*)D_8012AA20)

void func_800C5968(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
	if (arg3 != 0.0f) {
		S_AA20.unk11 = 1;
		S_AA20.unk0 = arg3;
		S_AA20.unk4 = arg3;
		S_AA20.unkB = arg0;
		S_AA20.unkC = arg1;
		S_AA20.unkD = arg2;
		S_AA20.unkE = S_AA20.unk8;
		S_AA20.unkF = S_AA20.unk9;
		S_AA20.unk10 = S_AA20.unkA;
	} else {
		S_AA20.unk11 = 0;
		S_AA20.unk8 = arg0;
		S_AA20.unk9 = arg1;
		S_AA20.unkA = arg2;
		func_800C57C0();
	}
}

void func_800C59F0(s32 arg0, s32 arg1, s32 arg2)
{
	func_800C5968(arg0, arg1, arg2, 0.0f);
}

s32 func_800C5A10(UNKfunc_800C68A0_ARG0* arg0, s32 arg1)
{
	if (arg1 == 1)
	{
		arg0->unk93 = 5;
	}
	if (arg1 == 4)
	{
		arg0->unk92 = 1;
	}
	arg0->unk94 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C5A38.s")
#else
// NONMATCHING: only register allocation differs (all loads/stores/offsets/constants identical)
UNKfunc_800C68A0_ARG0* func_800C5A38(void)
{
	UNKfunc_800C68A0_ARG0* obj;
	s32 i;

	obj = heap_alloc(0xA0);
	ml_vec3f_clear(obj->unk4C);
	ml_vec3f_clear(obj->unk58);
	for (i = 0; i < 3; i++) {
		ml_vec3f_clear(obj->unk1C[i]);
	}
	for (i = 0; i < 3; i++) {
		obj->unk40[i][1] = 0xFF;
		obj->unk40[i][2] = 0xFF;
		obj->unk40[i][3] = 0xFF;
		obj->unk40[i][0] = 0xFF;
	}
	for (i = 0; i < 3; i++) {
		*(s16*)((u8*)obj + (i * 2) + 4) = 0;
		*(s16*)((u8*)obj + (i * 2) + 0x10) = 0;
	}
	*(s16*)((u8*)obj + 0x16) = 0;
	*(s16*)((u8*)obj + 0xA) = *(s16*)((u8*)obj + 0x16);
	obj->unk18 = 0;
	obj->unkC = 0;
	ml_vec3f_assign_value(obj->unk64, 0.0f, 1.0f, 0.0f);
	obj->unk70 = D_801258A0;
	obj->unk7C = 0;
	*(s16*)((u8*)obj + 0x8C) = 0;
	obj->unk74 = D_801258A4;
	obj->unk80 = 0;
	obj->unk8E = 0;
	obj->unk90 = 0;
	obj->unk8F = 0;
	obj->unk91 = 0;
	obj->unk84 = 0;
	obj->unk0 = 0;
	obj->unk88 = 0x1F00;
	obj->unk95 = 0;
	*(u8*)((u8*)obj + 0x9C) = 0;
	obj->unk94 = 0;
	obj->unk78 = 100.0f;
	func_800C5A10(obj, 1);
	return obj;
}
#endif

void func_800C5B84(UNKfunc_800C68A0_ARG0* arg0)
{
	func_800C5A10(arg0, 1);
}

void func_800C5BA4(UNKfunc_800C68A0_ARG0* arg0)
{
    heap_free(arg0);
}
void* func_800C5BC4(UNKfunc_800C68A0_ARG0* arg0)
{
    return defrag(arg0);
}
typedef struct {
	f32 unk0[3];
	f32 unkC;
	s32 unk10;
	u16 unk14;
	u8 pad16[2];
	s32 unk18;
} Struct_800C5BE4;

void* func_800C5BE4(f32* arg0, f32 arg1, f32 arg2, u32 arg3, void* arg4)
{
	f32 sp34[3];
	f32 sp28[3];
	void* ret;
	Struct_800C5BE4* s;

	s = arg4;
	ml_vec3f_copy(sp34, arg0);
	sp34[1] += arg1;
	ml_vec3f_copy(sp28, arg0);
	sp28[1] += arg2;
	if (arg3 == 0x1F00) {
		ret = (void*)func_800BEF00(sp34, sp28, arg4, arg3);
	} else {
		ret = (void*)func_800C6A7C(sp34, sp28, arg4, arg3);
	}
	if (ret != NULL) {
		s->unk10 = *(s32*)((u8*)ret + 8);
		s->unk14 = 0;
	} else {
		s->unk10 = 0;
		s->unk14 = 0;
	}
	s->unkC = sp28[1];
	s->unk18 = func_800C69FC();
	return ret;
}

void* func_800C5CC0(f32* this, f32 arg1, f32 arg2, u32 arg3, void* arg4) {
    void* phi_v1;

    if (mlAbsF(arg2 - arg1) > 500.0f) {
        if (arg1 < arg2) {
            phi_v1 = func_800C5BE4(this, arg1, arg1 + 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = func_800C5BE4(this, arg1 + 500.0f - 1.0f, arg2, arg3, arg4);
            }
        }
        else {
            phi_v1 = func_800C5BE4(this, arg1, arg1 - 500.0f, arg3, arg4);
            if (phi_v1 == NULL) {
                phi_v1 = func_800C5BE4(this, arg1 - 500.0f + 1.0f, arg2, arg3, arg4);
            }
        }
    }
    else {
        phi_v1 = func_800C5BE4(this, arg1, arg2, arg3, arg4);
    }
    return phi_v1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C5E14.s")
#else
// NONMATCHING: only the register holding unk8F differs ($v0 vs $v1)
s32 func_800C5E14(UNKfunc_800C68A0_ARG0* arg0)
{
	u8 v = arg0->unk8F;
	f32 diff;

	if (v == 0) {
		return 2;
	}
	if (v != 0 && arg0->unk8E == 0) {
		return 4;
	}
	if (arg0->unk74 < arg0->unk4C[1]) {
		return 2;
	}
	diff = arg0->unk74 - arg0->unk70;
	if (diff < -20.0f) {
		return 2;
	}
	if (diff > 100.0f) {
		return 4;
	}
	return 3;
}
#endif

void func_800FB508(void*, void*);
void func_800AAD28(void*);
void func_800AAAE0(void*);

void func_800C5EB8(UNKfunc_800C68A0_ARG0* arg0, f32 arg1, s32 arg2, s32 arg3, f32* arg4, s32 arg5, void* arg6)
{
	if (arg6 != NULL) {
		func_800AAD28(&arg0->unk1C);
		func_800AAAE0(&arg0->unk40);
		func_800FB508(&arg0->unk4, arg6);
	}
	arg0->unk8E = 1;
	arg0->unk7C = arg2;
	arg0->unk8C = arg3;
	arg0->unk70 = arg1;
	arg0->unk0 = arg5;
	ml_vec3f_copy(arg0->unk64, arg4);
}

void func_800C5F40(arg0, arg1, arg2)
UNKfunc_800C68A0_ARG0* arg0;
void* arg1;
s32 arg2;
{
	func_800C5EB8(arg0, *(f32*)((u8*)arg1 + 0xC), *(s32*)((u8*)arg1 + 0x10),
	              *(s16*)((u8*)arg1 + 0x14), (f32*)arg1, *(s32*)((u8*)arg1 + 0x18), (void*)arg2);
}

void func_800C5F8C(UNKfunc_800C68A0_ARG0* arg0)
{
	func_800C5EB8(arg0, -18000.0f, 0, 0, &D_8011A890, 0, 0);
}

void func_800C5FCC(UNKfunc_800C68A0_ARG0* arg0, f32 arg1, f32* arg2)
{
	if (arg0->unk9C != 0) {
		arg1 = arg0->unk98;
	}
	if (arg2 != NULL) {
		func_800FB508(&arg0->unk10, arg2);
	}
	if (arg2 != NULL) {
		arg0->unk80 = ((s32*)arg2)[2];
	}
	arg0->unk8F = 1;
	arg0->unk74 = arg1;
}

void func_800C6038(UNKfunc_800C68A0_ARG0* arg0)
{
	func_800C5FCC(arg0, -19000.0f, NULL);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C6060.s")
#else
// NONMATCHING: only stack layout/register allocation, block order and delay slots
void func_800C6060(UNKfunc_800C68A0_ARG0* arg0)
{
	s32 flag;
	f32 sp38[3];
	Struct_800C5BE4 sp48;
	f32 saved;
	void* ret;
	s32 bits;

	flag = 0;
	ml_vec3f_copy(sp38, arg0->unk4C);
	saved = arg0->unk78;
	if (flag_getValue(FLAG2_6B5_UNK)) {
		ret = func_800C5CC0(sp38, ml_max_f(arg0->unk58[1] - arg0->unk4C[1], 150.0f) + 10.0f,
		                    -5.0f, arg0->unk88, &sp48);
		if (ret != NULL || arg0->unk9C != 0) {
			func_800C5FCC(arg0, sp48.unkC, ret);
			flag = 1;
		}
	}
	ret = func_800C5CC0(sp38, saved, -1300.0f, arg0->unk84, &sp48);
	if (ret == NULL) {
		func_800C5F8C(arg0);
		if (flag) {
			if (arg0->unk4C[1] < arg0->unk74) {
				func_800C5A10(arg0, 3);
			}
		} else {
			func_800C6038(arg0);
		}
		return;
	}
	bits = *(s32*)((u8*)ret + 8);
	if (bits & 0x20020) {
		func_800C5FCC(arg0, sp48.unkC, ret);
		if (arg0->unk70 < arg0->unk74) {
			if (arg0->unk4C[1] < arg0->unk74) {
				func_800C5A10(arg0, 3);
			}
		}
		ret = func_800C5CC0(sp38, saved, -450.0f, arg0->unk84 | 0x20020, &sp48);
		if (ret == NULL) {
			func_800C5F8C(arg0);
			return;
		}
		if (sp48.unk0[1] >= 0.0f) {
			func_800C5F40(arg0, &sp48, (s32)ret);
		}
		return;
	}
	if (sp48.unk0[1] < 0.0f && (bits & 0x10000)) {
		ret = func_800C5CC0(sp38, sp48.unkC - sp38[1] - 1.0f,
		                    sp48.unkC - sp38[1] - D_801258A8, arg0->unk84 | 0x20020, &sp48);
		if (ret != NULL) {
			func_800C5F40(arg0, &sp48, (s32)ret);
			return;
		}
		func_800C5F8C(arg0);
		return;
	}
	func_800C5F40(arg0, &sp48, (s32)ret);
	if (flag) {
		func_800C5A10(arg0, 3);
		return;
	}
	func_800C6038(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C6320.s")
#else
// NONMATCHING: only stack layout (frame 96 vs 80) and one reordered arg setup
void func_800C6320(UNKfunc_800C68A0_ARG0* arg0)
{
	f32 sp30[3];
	Struct_800C5BE4 sp44;
	void* ret;
	s32 state;

	ml_vec3f_copy(sp30, arg0->unk4C);
	ret = func_800C5CC0(sp30, arg0->unk78, -1300.0f, arg0->unk84 | 0x20020, &sp44);
	if (ret != NULL) {
		if (0.0f <= sp44.unk0[1]) {
			func_800C5F40(arg0, &sp44, (s32)ret);
		}
	}
	ret = func_800C5CC0(sp30, arg0->unk74 - sp30[1] + 50.0f, arg0->unk74 - sp30[1] - 50.0f,
	                    arg0->unk88, &sp44);
	if (ret != NULL || arg0->unk9C != 0) {
		func_800C5FCC(arg0, sp44.unkC, ret);
	}
	state = func_800C5E14(arg0);
	if (state != 3) {
		func_800C5A10(arg0, state);
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E9F060/func_800C6420.s")
#else
// NONMATCHING: only stack slots/register allocation and one delay-slot branch
void func_800C6420(UNKfunc_800C68A0_ARG0* arg0)
{
	f32 sp30[3];
	Struct_800C5BE4 sp44;
	s32 flag;
	s32 res;
	void* ret;
	f32 dy;
	s32 state;

	ml_vec3f_copy(sp30, arg0->unk4C);
	flag = 0;
	if (120.0f < (arg0->unk4C[1] - arg0->unk70)) {
		flag = 1;
	}
	res = func_8001210C(1);
	if (!flag || res) {
		if (flag) {
			arg0->unk8F = arg0->unk91;
		}
		ret = func_800C5CC0(sp30, arg0->unk78, -390.0f, arg0->unk84 | 0x20020, &sp44);
		if (ret != NULL) {
			if (sp44.unk0[1] >= 0.0f) {
				func_800C5F40(arg0, &sp44, (s32)ret);
			}
		} else {
			func_800C5F8C(arg0);
		}
	}
	if (!flag || !res) {
		if (flag) {
			arg0->unk8E = arg0->unk90;
		}
		dy = arg0->unk74 - sp30[1];
		ret = func_800C5CC0(sp30, dy + 140.0f, dy - 140.0f, arg0->unk88, &sp44);
		if (ret != NULL || arg0->unk9C != 0) {
			func_800C5FCC(arg0, sp44.unkC, ret);
			arg0->unk92 = 1;
		} else if (arg0->unk92 != 0) {
			arg0->unk92 = 0;
			arg0->unk8F = 1;
		}
	}
	state = func_800C5E14(arg0);
	if (state != 4) {
		func_800C5A10(arg0, state);
	}
}
#endif

void func_800C65E0(UNKfunc_800C68A0_ARG0* arg0) {
    s32 pad[3];
    f32 sp48;
    s32 sp3C[3];
    f32* temp_v0;

    arg0->unk90 = arg0->unk8E;
    arg0->unk91 = arg0->unk8F;
    arg0->unk8F = 0U;
    arg0->unk8E = 0U;

    if (((arg0->unk94 & 0xFF) == 1) || (arg0->unk93))
    {
        arg0->unk93--;
        temp_v0 = func_800C5BE4(arg0->unk4C, -100.0f, 7000.0f, arg0->unk88, &sp3C);
        if (temp_v0 != NULL)
        {
            func_800C5FCC(arg0, sp48, temp_v0);
        }
        if (temp_v0 != NULL)
        {
            temp_v0 = func_800C5A10(arg0, 3);
        }
        else
        {
            temp_v0 = func_800C5A10(arg0, 2);
        }
    }
    switch (arg0->unk94)
    {
    case 2:
        func_800C6060(arg0);
        break;
    case 3:
        func_800C6320(arg0);
        break;
    case 4:
        func_800C6420(arg0);
        break;
    }
    ml_vec3f_copy(arg0->unk58, arg0->unk4C);
}

s32 func_800C6704(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8E;
}

s32 func_800C670C(UNKfunc_800C68A0_ARG0* arg0)
{
    if (D_801258AC == arg0->unk74)
    {
        return 0;
    }
    return arg0->unk8F;
}


f32 func_800C673C(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk78;
}

s32 func_800C6744(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk7C;
}

s32 func_800C674C(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk8C;
}

s32 func_800C6754(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk95;
}

void func_800C675C(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk64);
}

f32 func_800C6784(UNKfunc_800C68A0_ARG0* arg0)
{
    f32 temp_f2;

    if (arg0->unk95 != 0)
    {
        temp_f2 = arg0->unk74 - 15.0f;
        if (arg0->unk70 < temp_f2)
        {
            return temp_f2;
        }
    }
    return arg0->unk70;
}

s32 func_800C67C8(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk0;
}

s32 func_800C67D0(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk9C;
}

f32 func_800C67D8(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk74;
}

s32 func_800C67E0(UNKfunc_800C68A0_ARG0* arg0) {
    return arg0->unk80;
}

void* func_800C67E8(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk10;
}

s32 func_800C67F0(UNKfunc_800C68A0_ARG0* arg0) {
    return &arg0->unk4;
}

void func_800C67F8(UNKfunc_800C68A0_ARG0* arg0, u8 arg1[2][4])
{
    s32 var_v0;
    for (var_v0 = 0; var_v0 < 3; var_v0++)
    {
        arg1[var_v0][0] = arg0->unk40[var_v0][0];
        arg1[var_v0][1] = arg0->unk40[var_v0][1];
        arg1[var_v0][2] = arg0->unk40[var_v0][2];
        arg1[var_v0][3] = arg0->unk40[var_v0][3];
    }
}

void func_800C6840(UNKfunc_800C68A0_ARG0* arg0, f32 arg1[3][3])
{
    s32 index;
    for (index = 0; index < 3; index++)
    {
        ml_vec3f_copy(arg1[index], arg0->unk1C[index]);
    }
}

void func_800C68A0(UNKfunc_800C68A0_ARG0* arg0, f32 arg1) {
    arg0->unk78 = arg1;
}

void func_800C68AC(UNKfunc_800C68A0_ARG0* arg0, f32* arg1) {
    ml_vec3f_copy(arg0->unk4C, arg1);
}

void func_800C68CC(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk84 = arg1;
}
void func_800C68D4(UNKfunc_800C68A0_ARG0* arg0, s32 arg1) {
    arg0->unk95 = arg1;
}

void func_800C68DC(UNKfunc_800C68A0_ARG0* arg0) {
    arg0->unk93 = 1;
}

void func_800C68E8(UNKfunc_800C68A0_ARG0* arg0, s32 arg1, f32 arg2)
{
    if ((arg0->unk9C != 0) && (arg1 == 0))
    {
        arg0->unk93 = 1;
    }
    if (arg1 != 0)
    {
        arg0->unk98 = arg2;
    }
    arg0->unk9C = arg1;
}
