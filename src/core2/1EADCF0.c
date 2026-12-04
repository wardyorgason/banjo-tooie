#include "core2/1EADCF0.h"

void func_800D4400(ba_unknown_94_s* arg0, f32* arg1, f32* arg2)
{
	f32 sp2C[3];
	f32 sp28;
	f32 temp_f0;
	u8 temp_v0;

	func_800D4D5C(arg1, arg0);
	sp28 = func_800C6784(arg0->unk0);
	func_800C675C(arg0->unk0, sp2C);
	temp_v0 = arg0->unk56;
	arg0->unk56 = 0;
	if (!(sp2C[1] < 0.432f))
	{
		temp_f0 = arg1[1];
		if (temp_f0 <= sp28)
		{
			arg1[1] = sp28;
			arg0->unk56 = 1;
			return;
		}
		if ((temp_v0 != 0) && (arg2[1] < 0.0f))
		{
			if (sp2C[1] < 0.9f)
			{
				if (temp_f0 < (sp28 + 30.0f))
				{
					arg1[1] = sp28;
					arg0->unk56 = 1;
				}
			}
			else if (temp_f0 < (sp28 + 5.0f))
			{
				arg1[1] = sp28;
				arg0->unk56 = 1;
			}
		}
	}
}

s32 func_800D4534(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        return 0;
    }
    func_800AAD28(arg0);
    return 1;
}

void func_800D4564()
{
    func_800AAD28();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EADCF0/func_800D4584.s")
#else
// NONMATCHING: frame 0x3F0 vs 0x400 (local vec spacing), register picks/scheduling, x*2.0f emitted as x+x, float consts from .rodata not D_80125B28..34
typedef struct {
    u8 pad0[8];
    s32 unk8;
} Local800D4584Ground;

typedef struct {
    f32 pos[3];
    f32 pos2[3];
    Local800D4584Ground *unk18;
    f32 vec1C[3];
    f32 unk28[3];
    f32 unk34[3];
    s32 unk40;
    f32 unk44[3];
    u8 pad50[0x18];
    u8 unk68[0x24];
    s32 unk8C;
} Local800D4584Elem;

void func_800FAE44(f32 *, f32 *, f32, f32, s32, s32);
s32 func_800FABF4(f32 *, f32 *, f32 *, s32, f32, f32);
f32 func_800C673C(void *);
Local800D4584Ground *func_800C6B78(f32 *, f32 *, f32, f32 *, s32, s32);
Local800D4584Ground *func_800FB434(f32 *, f32 *, f32, f32, f32 *, s32, s32);
void func_800F0524(f32 *, void *, void *);
s32 func_800F0CB4(f32 *, f32 *, void *, f32 *);
void func_800FAF78(f32 *, f32 *, f32 *, f32 *, f32 *);
void func_800F0410(f32 *, f32 *, f32 *);

void func_800D4584(ba_unknown_94_s *arg0, f32 *arg1, f32 *arg2, f32 *arg3)
{
    f32 v3F4[3];
    f32 v3E4[3];
    f32 v3D4[3];
    f32 v3C8[3];
    f32 v3B8[3];
    Local800D4584Elem els[5];
    Local800D4584Elem *cur;
    Local800D4584Elem *prev;
    f32 limit;
    f32 vC8[3];
    f32 vBC[3];
    f32 vA4[3];
    f32 v98[3];
    f32 v8C[3];
    s32 flags;
    f32 f20;
    f32 f0;
    s32 i;
    s32 ok;

    if (flag_getValue(0x664) != 0) {
        return;
    }
    flags = arg0->unk14 | 0x20020;
    func_800FAE44(arg1, v3E4, arg0->unk8, arg0->unk4, 1, flags);
    for (i = 0; i < 5; i++) {
        cur = &els[i];
        prev = (i != 0) ? &els[i - 1] : 0;
        if (i != 0) {
            ml_vec3f_copy(cur->pos, prev->pos);
            ml_vec3f_copy(cur->pos2, prev->pos2);
        } else {
            ml_vec3f_copy(cur->pos, arg2);
            ml_vec3f_copy(cur->pos2, arg1);
        }
        ml_vec3f_copy(v3B8, cur->pos);
        ml_getdiff_vec3f(v3D4, cur->pos, cur->pos2);
        if (100.0f < v3D4[2] * v3D4[2] + (v3D4[0] * v3D4[0] + v3D4[1] * v3D4[1])) {
            f20 = cur->pos[1];
            cur->unk40 = func_800FABF4(cur->pos2, cur->pos, cur->unk44, flags, arg0->unk8 - 1.0f, arg0->unk4);
            if (cur->unk40 != 0) {
                ml_vec3f_normalizeMagnitude(v3D4);
                f0 = cur->unk44[2] * v3D4[2] + (v3D4[0] * cur->unk44[0] + v3D4[1] * cur->unk44[1]);
                if (0.0f < f0) {
                    cur->unk40 = 0;
                    ml_vec3f_copy(cur->pos, v3B8);
                }
            }
            if (cur->unk40 != 0) {
                f0 = cur->unk44[1];
                if (0.0f <= f0 && f0 < 0.02f) {
                    if (arg0->unk0 != 0) {
                        limit = func_800C673C(arg0->unk0) - 1.0f;
                        if (limit <= mlAbsF(f20 - cur->pos[1])) {
                            cur->unk40 = func_800FABF4(cur->pos2, cur->pos, cur->unk44, flags, arg0->unk8 - 1.0f, arg0->unk4);
                            f20 = cur->pos[1];
                        }
                    }
                    cur->pos[1] = f20;
                }
            }
        } else {
            cur->unk40 = 0;
        }
        if (arg0->unk0 != 0) {
            func_800D4400(arg0, cur->pos, arg3);
        }
        cur->unk8C = arg0->unk56;
        cur->unk34[0] = cur->pos2[0];
        cur->unk34[1] = cur->pos2[1] + arg0->unk4;
        cur->unk34[2] = cur->pos2[2];
        cur->unk28[0] = cur->pos[0];
        cur->unk28[1] = cur->pos[1] + arg0->unk4;
        cur->unk28[2] = cur->pos[2];
        cur->unk18 = func_800C6B78(cur->unk34, cur->unk28, arg0->unk8, cur->vec1C, 3, flags);
        if (cur->unk18 == 0) {
            break;
        }
        func_800D4564(arg0->unk20);
        arg0->unk55++;
        arg0->unk1C = (s32)cur->unk18;
        ml_vec3f_copy(arg0->unk44, cur->vec1C);
        if (i == 2 && cur->unk18 == els[0].unk18 && prev->unk18 != cur->unk18) {
            ml_vec3f_sum(v3D4, cur->vec1C, prev->vec1C);
            ml_vec3f_normalizeMagnitude(v3D4);
            ml_vec3f_copy(cur->vec1C, v3D4);
        }
        if (i == 2 && cur->unk18 == els[0].unk18 && prev->unk18 == cur->unk18) {
            if (func_800D4534((s32)cur->unk68, (s32)cur->unk18) != 0) {
                func_800F0524(v3D4, cur->unk68, cur);
                ml_getdiff_vec3f(v3F4, cur->pos, v3D4);
                ml_vec3f_set_length(v3F4, arg0->unk8 + 1.0f);
                v3D4[0] = v3D4[0] + v3F4[0];
                v3D4[1] = v3D4[1] + v3F4[1];
                v3D4[2] = v3D4[2] + v3F4[2];
                if ((cur->unk18->unk8 << 15) >= 0) {
                    cur->unk18 = func_800FB434(v3D4, cur->pos, arg0->unk4, arg0->unk8, cur->vec1C, 3, flags);
                } else {
                    ml_vec3f_copy(cur->pos, v3D4);
                }
            }
        }
        if (cur->unk8C == 0 && cur->unk18 != 0 && arg3[1] < 0.0f && mlAbsF(cur->vec1C[1]) < 0.01f &&
            func_800D4534((s32)cur->unk68, (s32)cur->unk18) != 0) {
            func_800F0524(v3D4, cur->unk68, cur);
            ml_getScaledVec3f(v3F4, cur->vec1C, arg0->unk8 + 1.0f);
            ml_vec3f_sum(v3C8, v3D4, v3F4);
            cur->unk18 = func_800FB434(v3C8, v3D4, arg0->unk4, arg0->unk8, cur->vec1C, 3, flags);
            cur->pos[0] = v3D4[0];
            cur->pos[2] = v3D4[2];
        }
        if (0.6f < cur->vec1C[1] && arg0->unk4 != arg0->unk8 && func_800D4534((s32)cur->unk68, (s32)cur->unk18) != 0) {
            ok = 1;
            ml_vec3f_copy(vC8, cur->pos);
            ml_vec3f_assign_value(vBC, 0.0f, 1.0f, 0.0f);
            if (func_800F0CB4(vC8, vBC, cur->unk68, cur->vec1C) != 0) {
                if (mlAbsF(cur->pos[1] - vC8[1]) < 0.01f) {
                    ok = 0;
                }
            }
            if (ok != 0) {
                ml_vec3f_copy(vA4, cur->pos2);
                func_800F0410(v98, (f32 *)cur->unk68, cur->unk28);
                ml_getdiff_vec3f(v8C, vA4, v98);
                v8C[1] = 0.0f;
                ml_vec3f_normalizeMagnitude(v8C);
                if (ml_vec3f_is_not_zero(v8C) != 0) {
                    ml_vec3f_copy(cur->vec1C, v8C);
                    ml_vec3f_copy(cur->pos2, arg1);
                    f0 = (f32)(i + 1);
                    ml_vec3f_set_length(v8C, f0 * f0 * 2.0f);
                    ml_vec3f_add(cur->pos, v8C);
                    ml_vec3f_add(cur->unk28, v8C);
                }
            }
        }
        if (ml_vec3f_is_not_zero(cur->vec1C) != 0) {
            func_800FAF78(cur->pos2, cur->pos, cur->unk34, cur->unk28, cur->vec1C);
        }
    }
    if (i == 5) {
        if (arg0->unk56 == 0 && arg0->unk1C != 0 && arg2[1] < arg1[1]) {
            arg0->unk54 = 1;
        }
    }
    if (i == 5) {
        ml_vec3f_copy(arg2, v3E4);
    } else {
        ml_vec3f_copy(arg2, cur->pos);
    }
}
#endif

void func_800EA600(void *);
void func_800EA614(void);

void func_800D4D5C(f32 *arg0, ba_unknown_94_s *arg1) {
    func_800EA600(arg1->unkC);
    arg1->unk10(arg1);
    func_800C68AC(arg1->unk0, arg0);
    func_800C68CC(arg1->unk0, arg1->unk14);
    func_800C65E0(arg1->unk0);
    func_800EA614();
}
