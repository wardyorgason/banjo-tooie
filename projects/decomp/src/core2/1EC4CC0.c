#ifndef __CORE2_1EC4CC0_H__
#define __CORE2_1EC4CC0_H__

#define func_800D62E4 func_800D62E4_hdr
#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1E8BFE0.h"
#include "core2/1E96E60.h"
#include "core2/1EA78C0.h"
#include "core2/1EAF950.h"
#include "core2/1EB5980.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE4020.h"
#include "memory.h"
#include "vector.h"
#undef func_800D62E4

s32 func_800EB854();
void func_800EBB5C();
void func_800EBD2C(Unk80132ED0*, s32*, s32);
void func_800EBE24(Unk80132ED0*);
/* local copy of core2/1EC4CC0.h: func_800EBED4 takes its third argument as a full s32 here */
Unk80132ED0* func_800EBED4(s32*, s32, s32, s32);
void func_800EBF8C(s32, s32, s32, s32);
void func_800EBFF4(Unk80132ED0*);
void func_800EC030(Unk80132ED0*, s32*);
void func_800EC058(s32[3], Unk80132ED0*);
void func_800EC0EC(f32[3], Unk80132ED0*);
void func_800EC340(Unk80132ED0*, s32);
void func_800EC360(Unk80132ED0*, s32);
void func_800EC368(Unk80132ED0*, s32);
void func_800EC370(Unk80132ED0*, s16[3]);
CallbackTable* func_800EC3C4(Unk80132ED0*);
f32 func_800EC75C(Unk80132ED0*, f32*);
void func_800EC7D4(Unk80132ED0*, GraphicsBuffers*);
int func_800EC800(Unk80132ED0*);
void func_800EC828();
#endif

extern s32 D_80123540;
extern Vector* D_80132E80[];
extern s16 D_80132E9C;
extern s32 D_80132ED0[];

typedef struct {
	u32 unk0;
	u32 unk4;
	u32 unk8;
	s32 unkC;
	s32 unk10;
	s32 unk14;
	s32 unk18;
	s32 unk1C;
	s32 unk20;
	s32 unk24;
} UNKD_80132EA0;
extern UNKD_80132EA0 D_80132EA0;

extern s32 D_8013546C;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB3D0.s")
#else
// NONMATCHING: arg2 is homed once instead of spilled around each call; search loop laid out with an extra test copy
typedef struct {
	s32 unk0;
	s16 unk4;
	s16 unk6;
	s16 unk8;
} UnkEB3D0;

typedef struct {
	UnkEB3D0* unk0;
	s32 unk4;
} UnkEB3D0_Entry;

void func_800EB3D0(UnkEB3D0* arg0, s32 arg1, s16* arg2)
{
	s32 dist;
	UnkEB3D0_Entry* last;
	UnkEB3D0_Entry* end;
	UnkEB3D0_Entry* p;
	UnkEB3D0_Entry* begin;
	Vector** slot;
	Vector* v;

	slot = &D_80132E80[arg1];
	if (*slot == NULL) {
		*slot = vector_new(8, 5);
	}
	vector_push_back(slot);
	v = *slot;
	dist = (arg0->unk6 - arg2[1]) * (arg0->unk6 - arg2[1])
		+ (arg0->unk8 - arg2[2]) * (arg0->unk8 - arg2[2])
		+ (arg0->unk4 - arg2[0]) * (arg0->unk4 - arg2[0]);
	begin = vector_begin(v);
	end = vector_end(v);
	last = end - 1;
	for (p = end - 2; p >= begin && p->unk4 <= dist; p--) {
	}
	p++;
	if (p < last) {
		aligned4_memmove(p + 1, p, (last - p) * sizeof(UnkEB3D0_Entry));
	}
	p->unk4 = dist;
	p->unk0 = arg0;
}
#endif

typedef struct {
	Unk80132ED0* unk0;
	s32 unk4;
	s32 unk8;
} UnkEB51C_Item;

typedef struct {
	UnkEB51C_Item* unk0;
	s32 unk4;
} UnkEB51C;

void func_800EC7D4(Unk80132ED0*, GraphicsBuffers*);
void _gspropprop_entrypoint_3(UnkEB51C_Item*, GraphicsBuffers*);

void func_800EB51C(s32 arg0, GraphicsBuffers* arg1)
{
	UnkEB51C* p;
	UnkEB51C* end;
	UnkEB51C* begin;
	s32 pad;

	p = (UnkEB51C*)D_80132E80[arg0];
	if (p == NULL) {
		return;
	}
	begin = vector_begin((Vector*)p);
	end = vector_end((Vector*)p);
	if (end == begin) {
		return;
	}
	D_80132E9C = arg0;
	for (p = begin; p < end; p++) {
		if (p->unk0->unk8 & 1) {
			func_800EC7D4(p->unk0->unk0, arg1);
		} else {
			_gspropprop_entrypoint_3(p->unk0, arg1);
		}
	}
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB5E0.s")
#else
// NONMATCHING: frame 0x58 instead of 0x50 (array at sp+0x48, not sp+0x40); code otherwise identical
typedef struct {
	u8 pad0[0x28];
	u32 pad28_9 : 23;
	u32 unk28_1 : 8;
	u32 unk28_0 : 1;
} UnkEB5E0_Obj;

typedef struct {
	UnkEB5E0_Obj* unk0;
	s32 unk4;
	u32 pad8_5 : 27;
	u32 unk8_4 : 1;
	u32 unk8_3 : 1;
	u32 unk8_2 : 1;
	u32 unk8_1 : 1;
	u32 unk8_0 : 1;
} UnkEB5E0_Item;

void func_800E3A30(void*);
UnkEB5E0_Item* func_800E9E88(s16*);
UnkEB5E0_Item* func_800E9EB4(s16*);
void _gspropprop_entrypoint_2(UnkEB5E0_Item*);
void func_800EB3D0();

void func_800EB5E0(s16* arg0, s32 arg1)
{
	s32 sp40[4];
	UnkEB5E0_Item* p;
	UnkEB5E0_Item* end;
	UnkEB5E0_Obj* obj;
	s32 i;

	func_800E3A30(sp40);
	p = func_800E9E88(arg0);
	end = func_800E9EB4(arg0);
	for (; p < end; p++) {
		if (p->unk8_4) {
			if (!p->unk8_1) {
				_gspropprop_entrypoint_2(p);
			}
			if (p->unk8_0) {
				obj = p->unk0;
				if (func_800EC800((Unk80132ED0*)obj)) {
					for (i = 0; i < 7; i++) {
						if (obj->unk28_1 & (1 << i)) {
							func_800EB3D0(p, i, sp40);
						}
					}
				}
			} else {
				func_800EB3D0(p, p->unk8_3 ? 1 : 0, sp40);
			}
		}
	}
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB70C.s")
#else
// NONMATCHING: original shares one lui for the stores to +0 and +4 (relocs D_80132E84); IDO emits a second lui
void func_800EB70C(void) {
    s32 i;

    *(s16 *)&D_80132E80[7] = -1;
    for (i = 0; i < 7; i++) {
        D_80132E80[i] = NULL;
    }
}
#endif

void func_800EB750(void)
{
    int i;
    for (i = 0; i < 0x7; i++)
    {
        if (D_80132E80[i]) {
            vector_free(D_80132E80[i]);
            D_80132E80[i] = 0;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB7A8.s")
#else
// NONMATCHING: the two addiu (D_80132E80 / D_80132E9C lo16) come out swapped
void func_800EB7A8(void)
{
    Vector** p;
    Vector** end;

    p = D_80132E80;
    end = (Vector**)&D_80132E9C;
    do {
        if (*p != NULL) {
            *p = vector_defrag(*p);
        }
        p++;
    } while (p != end);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB800.s")
#else
// NONMATCHING: the two addiu (D_80132E80 / D_80132E9C lo16) come out swapped
void func_800EB800(void)
{
    Vector** p;
    Vector** end;

    p = D_80132E80;
    end = (Vector**)&D_80132E9C;
    do {
        if (*p != NULL) {
            vector_clear(*p);
        }
        p++;
    } while (p != end);
}
#endif

s32 func_800EB854(void) {
	return D_80132E9C;
}

void func_800EB860(s32 arg0, s32 arg1) {
	D_80132EA0.unk20 = arg0;
	D_80132EA0.unk24 = arg1;
}

void func_800EB874(void) {
	D_80132EA0.unk20 = 0;
}

void func_800EB880(s32* arg0, s32 arg1, u32 arg2) {
	s32* p;

	p = (s32*)&D_80132EA0;
	p[0] = arg0[0];
	p[1] = arg0[1];
	p[2] = arg0[2];
	p[3] = arg2 * arg2;
	p[4] = arg1;
	p[5] = 0;
	p[6] = 0;
	p[7] = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EB8C0.s")
#else
// NONMATCHING: a1/a2 register swap; second loop distance terms loaded in a different order (instruction order only)
typedef struct {
	s32 pad0;
	s16 unk4;
	s16 unk6;
	union {
		s16 unk8;
		struct {
			u32 pad8_2 : 30;
			u32 unk8_1 : 1;
			u32 unk8_0 : 1;
		};
	};
} UnkEB8C0Item;

s32 func_800E9DCC(s16*);

void func_800EB8C0(s16* arg0)
{
	UnkEB8C0Item* p;
	UnkEB8C0Item* end;
	Prop* q;
	Prop* qend;
	s32 dist;
	s32 mode;

	if (func_800E9DCC(arg0)) {
		if (D_80132EA0.unk10 == 1 || D_80132EA0.unk10 == 2) {
			p = (UnkEB8C0Item*)func_800E9E88(arg0);
			end = (UnkEB8C0Item*)func_800E9EB4(arg0);
			for (; p < end; p++) {
				if (p->unk8_0) {
					continue;
				}
				dist = (p->unk8 - D_80132EA0.unk8) * (p->unk8 - D_80132EA0.unk8)
					+ (p->unk4 - D_80132EA0.unk0) * (p->unk4 - D_80132EA0.unk0)
					+ (p->unk6 - D_80132EA0.unk4) * (p->unk6 - D_80132EA0.unk4);
				if (dist < D_80132EA0.unkC) {
					mode = p->unk8_1 ? 2 : 1;
					if (mode == D_80132EA0.unk10) {
						D_80132EA0.unkC = dist;
						D_80132EA0.unk14 = (s32)arg0;
						D_80132EA0.unk18 = (s32)p;
						D_80132EA0.unk1C = D_80132EA0.unk10;
					}
				}
			}
		}
	}
	if (func_800E9DC4(arg0)) {
		if (D_80132EA0.unk10 == 3) {
			q = func_800E9D68(arg0);
			qend = (Prop*)func_800E9D90(arg0);
			for (; q < qend; q++) {
				dist = (q->position[2] - D_80132EA0.unk8) * (q->position[2] - D_80132EA0.unk8)
					+ (q->position[0] - D_80132EA0.unk0) * (q->position[0] - D_80132EA0.unk0)
					+ (q->position[1] - D_80132EA0.unk4) * (q->position[1] - D_80132EA0.unk4);
				if (dist < D_80132EA0.unkC) {
					if (D_80132EA0.unk20) {
						if (!((s32 (*)(Prop*, s32))D_80132EA0.unk20)(q, D_80132EA0.unk24)) {
							continue;
						}
						dist = (q->position[2] - D_80132EA0.unk8) * (q->position[2] - D_80132EA0.unk8)
							+ (q->position[0] - D_80132EA0.unk0) * (q->position[0] - D_80132EA0.unk0)
							+ (q->position[1] - D_80132EA0.unk4) * (q->position[1] - D_80132EA0.unk4);
					}
					D_80132EA0.unkC = dist;
					D_80132EA0.unk14 = (s32)arg0;
					D_80132EA0.unk18 = (s32)q;
					D_80132EA0.unk1C = D_80132EA0.unk10;
				}
			}
		}
	}
}
#endif

s32 func_800EBB30(s32* arg0, s32* arg1) {
	*arg0 = D_80132EA0.unk14;
	*arg1 = D_80132EA0.unk18;
	return D_80132EA0.unk1C;
}

s32* func_800EBB50(void) {
	return &D_80123540;
}
void func_800EBB5C(void) {
	D_8013546C = 0x6B7;
}
void func_800EBB6C(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EBB74.s")
#else
// NONMATCHING: return value register ($v0) instead of the original's $v1 then move
s32 func_800EBB74(void) {
	s32 ret = 0;

	if (&D_80132ED0) {
		return 1;
	}
	return ret;
}
#endif

typedef struct {
	Unk80132ED0 e[200];
	u8 bits[0x19];
} UnkED0Pool;

void func_800EBB94(void)
{
	s32 i;

	for (i = 0; i < 0x19; i++) {
		((UnkED0Pool*)D_80132ED0)->bits[i] = 0;
	}
	for (i = 0; i < 200; i++) {
		((UnkED0Pool*)D_80132ED0)->e[i].unk12_1 = 0;
	}
}

void func_800EBC04(void) {
}

typedef struct {
	Unk80132ED0* unk0;
	s16 unk4;
	s16 unk6;
	s16 unk8;
	u16 unkA_11 : 5;
	u16 unkA_6 : 5;
	u16 unkA_5 : 1;
	u16 unkA_2 : 3;
	u16 unkA_1 : 1;
	u16 unkA_0 : 1;
} UnkEBC0C;

UnkEBC0C* func_800E99E0();
s16 func_800BD948();

void func_800EBC0C(s32 arg0, s32* arg1, Unk80132ED0* arg2, s32 arg3)
{
	UnkEBC0C* r;

	r = func_800E99E0(arg0);
	r->unk4 = arg1[0];
	r->unk6 = arg1[1];
	r->unk8 = arg1[2];
	r->unk0 = arg2;
	r->unkA_1 = arg3;
	r->unkA_11 = 0;
	r->unkA_5 = 0;
	r->unkA_6 = rand2_iBounded(0, 0x20);
	arg2->unk0 = (Unk80132ED0_2*)r;
	arg2->unk1C = func_800BD948(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EBCD0.s")
#else
// NONMATCHING: frame 0x20 instead of 0x28; every stack slot 8 lower
void func_800EBC0C();
s32 func_800E9AC0();

typedef struct {
	u8 pad0[0xA];
	u16 unkA;
} UnkEBCD0_0;

typedef struct {
	UnkEBCD0_0* unk0;
	s32 unk4;
} UnkEBCD0;

void func_800EBCD0(UnkEBCD0* arg0, s32 arg1, s32 arg2, s32 arg3) {
	u16 tmp;
	s32 v;

	tmp = arg0->unk0->unkA;
	v = func_800E9AC0(arg2, arg0->unk0);
	func_800EBC0C(arg3, arg1, arg0, v);
	arg0->unk0->unkA = tmp;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EBD2C.s")
#else
// NONMATCHING: first temp spills to sp+0x18 instead of the original's sp+0x1C
void func_800EBD2C(Unk80132ED0* arg0, s32* arg1, s32 arg2) {
	s32 a;
	s32 b;

	a = func_800BDB9C(arg0->unk1C);
	b = func_800BDB9C(arg2);
	func_800EBCD0(arg0, arg1, a, b);
}
#endif

typedef struct {
	Unk80132ED0 e[25][8];
	u8 bits[0x19];
} UnkED0Pool2;

Unk80132ED0* func_800EBD78(void)
{
	s32 i;
	s32 j;
	s32 mask;
	s32 b;

	for (i = 0; i < 0x19 && ((UnkED0Pool2*)D_80132ED0)->bits[i] == 0xFF; i++) {
	}
	if (i == 0x19) {
		return NULL;
	}
	b = ((UnkED0Pool2*)D_80132ED0)->bits[i];
	mask = 0x80;
	j = 0;
	while (b & mask) {
		mask >>= 1;
		j++;
	}
	((UnkED0Pool2*)D_80132ED0)->bits[i] = b | mask;
	return &((UnkED0Pool2*)D_80132ED0)->e[i][j];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EBE24.s")
#else
// NONMATCHING: base register $a2 vs $a1 and sra/sll order swapped
extern s32 D_80123554[];

void func_800EBE24(Unk80132ED0* arg0) {
	s32 idx;
	s32 off;
	s32 val;
	u8* p;

	idx = (s32)((u8*)arg0 - (u8*)D_80132ED0) / 0x30;
	*(u16*)((u8*)arg0 + 0x12) &= 1;
	off = idx & 7;
	p = (u8*)D_80132ED0 + (idx >> 3);
	val = *(p + 0x2580);
	*(p + 0x2580) = val & D_80123554[off];
}
#endif

typedef struct {
	u8 pad0[0x10];
	s32 unk10;
} UnkEBE74;

s32 func_800BDC44();
s32 func_800BDBC4();

void func_800EBE74(s32 arg0, UnkEBE74* arg1, s32 arg2) {
	s32 m;

	if (arg1->unk10 & 1) {
		m = func_800BDC44();
	} else {
		m = func_800BDBC4(arg0);
	}
	func_800EBC0C(m, arg0, arg1, arg2);
}

s32 func_800EC854(void);

Unk80132ED0* func_800EBED4(s32* arg0, s32 arg1, s32 arg2, s32 arg3)
{
	Unk80132ED0* p;

	p = func_800EBD78();
	bzero(p, 0x30);
	p->unk12_1 = func_800EC854();
	p->unk24_22 = arg2;
	p->unk12_0 = arg3;
	p->unk8 = (CallbackTable* (*)(void))func_800EBB50;
	p->unk28_9 = 1;
	func_800EBE74((s32)arg0, (UnkEBE74*)p, arg1);
	return p;
}

void func_800EBF8C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
	s32 sp1C[3];

	ml_vec3f_to_vec3i(sp1C, (f32*)arg0);
	func_800EBED4(sp1C, arg1, arg2, arg3);
}

void func_800EBFD4(s32 a0, s32 a1, s32 a2)
{
	func_800EBF8C(a0, a1, a2, 0);
}

void func_800EBFF4(Unk80132ED0* arg0)
{
	func_800E9AC0(func_800BDB9C(arg0->unk1C), arg0->unk0);
	func_800EBE24(arg0);
}

void func_800EC030(Unk80132ED0* arg0, s32* arg1)
{
	arg0->unk0->unk4 = arg1[0];
	arg0->unk0->unk6 = arg1[1];
	arg0->unk0->unk8 = arg1[2];
}

void func_800EC058(s32* arg0, Unk80132ED0* arg1)
{
	s32 var_a2;

	if (arg1->unk12_0)
	{
		var_a2 = -1;
	}
	else
	{
		var_a2 = func_800BD97C(arg0);
	}
	if (var_a2 == arg1->unk1C)
	{
		func_800EC030(arg1, arg0);
	}
	else
	{
		func_800EBD2C(arg1, arg0, var_a2);
	}
	if (arg1->unk28_10)
	{
		func_800CDFD0(arg1);
	}
}

void func_800EC0EC(f32* arg0, Unk80132ED0* arg1)
{
	s32 sp1C[3];

	ml_vec3f_to_vec3i(sp1C, arg0);
	func_800EC058(sp1C, arg1);
}

void func_800EC124(f32* arg0, Unk80132ED0* arg1, f32* arg2)
{
	arg1->unk24_7 = (u32)ml_normalizeAngle_f(arg2[0]);
	arg1->unk28_23 = (u32)ml_normalizeAngle_f(arg2[1]);
	arg1->unk28_14 = (u32)ml_normalizeAngle_f(arg2[2]);
	func_800EC0EC(arg0, arg1);
}

void func_800EC340(Unk80132ED0* arg0, s32 arg1)
{
	arg0->unk18_5 = arg1;
}

void func_800EC358(Unk80132ED0* arg0, s32 arg1) {
	arg0->unkC = arg1;
}

void func_800EC360(Unk80132ED0* arg0, s32 arg1) {
	arg0->unk14 = arg1;
}

void func_800EC368(Unk80132ED0* arg0, s32 arg1) {
	arg0->unk16 = arg1;
}

void func_800EC370(Unk80132ED0* arg0, s16* arg1)
{
	arg1[0] = (arg0->unk0->unk4);
	arg1[1] = (arg0->unk0->unk6);
	arg1[2] = (arg0->unk0->unk8);
}

void func_800EC398(Unk80132ED0* arg0, f32* arg1) {
	ml_vec3s_to_vec3f(arg1, &arg0->unk0->unk4);
}

CallbackTable* func_800EC3C4(Unk80132ED0* arg0)
{
	return arg0->unk8();
}

ImageStruct* func_800EC3E8(Unk80132ED0* arg0)
{
	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return NULL;
	}
	return asset_load((s32)arg0->unk14);
}

void* func_800EC428(Unk80132ED0* arg0)
{
	if (arg0->unk18_16) {
		return (void*)func_801039E4(arg0);
	}
	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return NULL;
	}
	return asset_load(arg0->unk14);
}

s32 func_800B0CFC(ImageStruct*);

f32 func_800EC48C(Unk80132ED0* arg0)
{
	f32 r;

	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return 0.0f;
	}
	r = func_800B0CFC(func_800EC3E8(arg0)) * 0.5f;
	*(s16*)((u8*)arg0 + 0x20) = r;
	return r;
}

s32 func_800D73CC(s32);
void func_800D62E4(s32, void*);
void func_800B237C(s32, f32*, f32*);

f32 func_800EC504(Unk80132ED0* arg0)
{
	f32 sp3C;
	f32 sp30[3];
	void* asset;
	s32 sp28;

	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return 1.0f;
	}
	sp28 = func_800D73CC(arg0->unk14);
	asset = asset_load(arg0->unk14);
	if (asset == NULL) {
		return 1.0f;
	}
	func_800D62E4(arg0->unk14, asset);
	func_800B237C(func_800B2840(asset), sp30, &sp3C);
	ml_vec3f_to_vec3s(&arg0->unk1E, sp30);
	if (sp28 == 0) {
		func_800D6CEC(arg0->unk14);
	}
	return sp3C;
}

typedef struct {
	u8 pad0[0x18];
	u32 unk18_21 : 11;
	u32 unk18_17 : 4;
	u32 unk18_16 : 1;
	u32 unk18_0 : 16;
} UnkEC5C0_Obj;

typedef struct {
	UnkEC5C0_Obj* unk0;
} UnkEC5C0;

f32 func_800EC5C0(UnkEC5C0* arg0, f32 (*arg1)(UnkEC5C0_Obj*))
{
	UnkEC5C0_Obj* o;
	f32 f;

	o = arg0->unk0;
	f = o->unk18_21;
	if (f == 0.0f) {
		f = o->unk18_21 = arg1(o);
	}
	if (o->unk18_16) {
		f *= func_80106790((Unk80132ED0*)o)->scale;
	}
	return f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC4CC0/func_800EC708.s")
#else
// NONMATCHING: the shift result uses $t7 where the original uses $t8
typedef struct {
	u8 pad0[8];
	s32 unk8;
} UnkEC708;

f32 func_800EC5C0();
f32 func_800EC504();

f32 func_800EC708(Unk80132ED0* arg0) {
	UnkEC708* p;

	p = (UnkEC708*)arg0->unk0;
	if ((p->unk8 << 30) < 0) {
		return func_800EC5C0(p, func_800EC504);
	} else {
		return func_800EC5C0(p, func_800EC48C);
	}
}
#endif

f32 func_800EC708(Unk80132ED0*);

f32 func_800EC75C(Unk80132ED0* arg0, f32* arg1)
{
	f32 r;
	f32 sp28[3];

	r = func_800EC708(arg0);
	ml_vec3s_to_vec3f(arg1, &arg0->unk1E);
	if (arg0->unk18_16) {
		ml_vec3f_apply_scale(arg1, func_80106790(arg0)->scale);
	}
	func_800EC398(arg0, sp28);
	ml_vec3f_add(arg1, sp28);
	return r;
}

void func_800EC7D4(Unk80132ED0* arg0, GraphicsBuffers* arg1)
{
	func_8010A79C(func_80106790(arg0), arg1);
}

int func_800EC800(Unk80132ED0* arg0)
{
	return (arg0->unk18_16) && arg0->unk14;
}

void func_800EC828(void) {
	D_80132ED0[0x967]--;
	if (D_80132ED0[0x967] < 0x6B7)
	{
		D_80132ED0[0x967] = 0x7FFF;
	}
}

s32 func_800EC854(void) {
	s32 ret;

	ret = D_80132ED0[0x967]++;
	if (D_80132ED0[0x967] >= 0x8000)
	{
		D_80132ED0[0x967] = 0x6B7;
	}
	return ret;
}
