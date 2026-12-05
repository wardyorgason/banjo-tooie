#include "su/quiz.h"
#include "gc/frontend.h"
#include "core2/1EB5980.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 unk24;
    u8 unk25;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
    s8 unk2A[7];
    u8 unk31;
    u8 unk32;
    u8 pad33;
    s16 unk34;
} SuQuizState;

extern SuQuizState *D_80127614;
extern f32 D_80801050_suquiz[][3][2];
extern f32 D_80801054_suquiz[][3][2];
extern f32 D_80800F74_suquiz[][2];
extern f32 D_80800F94_suquiz[][6][2];
extern f32 D_80800F90_suquiz[][6][2];
extern f32 D_808010F0_suquiz[];
extern f32 D_80800F70_suquiz[][2];

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8;
} SuQuizEntry;

extern SuQuizEntry D_808010FC_suquiz[][4];
s32 func_800D3948(void);
s32 _gcstatusDll_entrypoint_17(void);
void func_800C3F48(u32);

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void heap_free(void* mem);
void* heap_alloc(s32 size);
void rare_memset(void* dst, u8 value, int length);
s32 _gcstatusDll_entrypoint_11(void);
void suquiz_entrypoint_21(s32 arg0, s32 arg1);
void suquiz_entrypoint_28(s32 arg0, s32 arg1, s32 arg2);
s32 suquiz_entrypoint_11(s32 arg0);
s32 func_808000C4_suquiz(s32 arg0);
f32 func_800D9004(void);
void func_800D2498(u32 itemDisplayUI, u32 value, u32 a2);
s32 rand_iBounded(s32, s32);
int func_800DB9B0(void);
typedef struct {
    s32 unk0[4];
} SuQuizList;
extern SuQuizList D_808010E0_suquiz;
int rand_percentChance(f32);
Actor* func_80108474(u32, f32*, s32);
void _glcutDll_entrypoint_6(u32, u32);
void _glcutDll_entrypoint_17();
void func_80015E80(s32, s32 *);
s32 suquiz_entrypoint_4(void);
s8 suquiz_entrypoint_10(s32 arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/quiz/func_80800000_suquiz.s")
#else
// NONMATCHING: li v1,2; move v0,v1 vs li v0,2 on the return-2 path, jump table label
s32 func_80800000_suquiz(u32 arg0) {
    s32 ret;

    switch (arg0) {
        case 0:
        case 1:
            if (suquiz_entrypoint_4() == 0) {
                return (&D_80127614->unk31)[arg0];
            }
            ret = 2;
            return ret;
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        case 2:
        default:
            return 0;
    }
}
#endif

f32 func_80800074_suquiz(s32 arg0, s32 arg1, s32 arg2) {
    return D_80801050_suquiz[arg1][arg2][0];
}

f32 func_8080009C_suquiz(s32 arg0, s32 arg1, s32 arg2) {
    return D_80801054_suquiz[arg1][arg2][0];
}

s32 func_808000C4_suquiz(s32 arg0) {
    s32 sp18[6];

    func_80015E80(arg0, sp18);
    return sp18[1] == 1;
}

void suquiz_entrypoint_0(void) {
    flag_setValueTrue(0x6B6);
    if (D_80127614 == NULL) {
        D_80127614 = heap_alloc(sizeof(SuQuizState));
    }
    rare_memset(D_80127614, 0, sizeof(SuQuizState));
    if (func_800D3948()) {
        suquiz_entrypoint_21(3, 0);
        suquiz_entrypoint_21(4, 1);
        suquiz_entrypoint_21(5, (_gcstatusDll_entrypoint_11() < 3) ? -1 : 2);
        suquiz_entrypoint_21(6, (_gcstatusDll_entrypoint_11() < 4) ? -1 : 3);
    } else {
        suquiz_entrypoint_21(0, -1);
        suquiz_entrypoint_21(1, -1);
        suquiz_entrypoint_21(2, 0);
        if (rand_percentChance(0.5f)) {
            D_80127614->unk31 = 0;
        } else {
            D_80127614->unk31 = 1;
        }
        if (D_80127614->unk31 == 0) {
            D_80127614->unk32 = 1;
        } else {
            D_80127614->unk32 = 0;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/quiz/suquiz_entrypoint_1.s")
#else
// NONMATCHING: stack slots (delta 0x38 vs 0x5C, list 0x50 vs 0x3C, loop bound 0x2C vs 0x30), the suquiz_entrypoint_11 test uses bnezl where the original has beqzl to the loop end, same jal order
void suquiz_entrypoint_1(void) {
    SuQuizList list;
    s32 i;
    s32 j;
    s32 hi;
    s32 start;
    s32 flag;
    f32 delta;

    delta = func_800D9004();
    list = D_808010E0_suquiz;
    i = 0;
    if (D_80127614 == NULL) {
        return;
    }
    flag = D_80127614->unk24;
    if (func_800D3948()) {
        flag = (flag != 0) && (0.0f < _gcstatusDll_entrypoint_17());
    }
    if (flag) {
        D_80127614->unk20 = D_80127614->unk20 - delta;
        if (D_80127614->unk20 <= 0.0f) {
            func_800C3F48(0x7FFFFE90);
            D_80127614->unk24 = 0;
        }
        func_800D2498(0x117, (s32)D_80127614->unk20, 0);
    }
    D_80127614->unk1C = D_80127614->unk1C + delta;
    if (D_80127614->unk28 != -1) {
        return;
    }
    if (func_800D3948()) {
        start = 3;
        hi = 6;
    } else {
        start = 0;
        hi = 2;
    }
    for (j = start; j <= hi; j++) {
        if (j == D_80127614->unk29) {
            continue;
        }
        if (!suquiz_entrypoint_11(j)) {
            continue;
        }
        if (!func_808000C4_suquiz(suquiz_entrypoint_10(j))) {
            continue;
        }
        list.unk0[i] = j;
        i++;
    }
    if (i != 0) {
        j = rand_iBounded(0, i);
        D_80127614->unk28 = list.unk0[j];
    }
    if (D_80127614->unk28 == -1 && D_80127614->unk18 <= D_80127614->unk1C) {
        D_80127614->unk28 = D_80127614->unk26;
    }
    if (func_800DB9B0() && D_80127614->unk28 != -1) {
        suquiz_entrypoint_28(0, D_80127614->unk28, 0);
    }
}
#endif

void suquiz_entrypoint_2(void) {
    if (D_80127614 != NULL) {
        flag_setValueFalse(0x6B6);
        heap_free(D_80127614);
        D_80127614 = NULL;
    }
}

s32 suquiz_entrypoint_3(void) {
    if (flag_getValue(0x441)) {
        return 4;
    }
    if (flag_getValue(0x6E3)) {
        flag_setValueFalse(0x6E3);
        flag_setValueFalse(0x6EB);
        return 5;
    }
    switch (flag_getMultipleValue(0x442, 3)) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
            return 6;
    }
    return 0;
}

s32 suquiz_entrypoint_4(void) {
    switch (flag_getMultipleValue(0x442, 3)) {
        case 2:
            return 1;
        case 3:
            return 2;
        case 4:
            return 3;
    }
    return 0;
}

s32 suquiz_entrypoint_5(void) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk28 != -1;
    }
    return 0;
}

s32 suquiz_entrypoint_6(void) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk28;
    }
    return -1;
}

s32 suquiz_entrypoint_7(void) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk25;
    }
    return 6;
}

f32 suquiz_entrypoint_8(s32 arg0) {
    return D_80800F94_suquiz[suquiz_entrypoint_4()][arg0][0];
}

s32 suquiz_entrypoint_9(s32 arg0) {
    switch (arg0) {
        case 1:
            return flag_getValue(0x582);
        case 0:
            return flag_getValue(0x583);
    }
    return 0;
}

s8 suquiz_entrypoint_10(s32 arg0) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk2A[arg0];
    }
    return 0;
}

s32 suquiz_entrypoint_11(s32 arg0) {
    if (flag_getValue(0x6B6)) {
        return suquiz_entrypoint_10(arg0) != -1;
    }
    return 0;
}

s32 suquiz_entrypoint_12(void) {
    return rand_percentChance(D_80800F74_suquiz[suquiz_entrypoint_4()][0]);
}

void suquiz_entrypoint_13(f32 *arg0) {
    ml_vec3f_copy(arg0, D_80127614->unk0);
}

void suquiz_entrypoint_14(f32 *arg0) {
    ml_vec3f_copy(arg0, D_80127614->unkC);
}

s32 suquiz_entrypoint_15(s32 arg0) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk27;
    }
    return 0;
}

s32 suquiz_entrypoint_16(void) {
    if (flag_getValue(0x6B6)) {
        return D_80127614->unk20 <= 0.0f;
    }
    return 1;
}

s32 suquiz_entrypoint_17()
{
    return flag_getValue(FLAG2_6E3_UNK);
}

void suquiz_entrypoint_18(u32 arg0) {
    switch (arg0) {
        case 0:
            flag_setValueFalse(0x441);
            flag_setMultipleValue(0x442, 0, 3);
            break;
        case 1:
            flag_setValueFalse(0x441);
            flag_setMultipleValue(0x442, 1, 3);
            _gcfrontend_entrypoint_9(0x74);
            break;
        case 2:
            flag_setValueFalse(0x441);
            flag_setMultipleValue(0x442, 2, 3);
            _gcfrontend_entrypoint_9(0x75);
            break;
        case 3:
            flag_setValueFalse(0x441);
            flag_setMultipleValue(0x442, 3, 3);
            _gcfrontend_entrypoint_9(0x76);
            break;
        case 4:
            flag_setValueTrue(0x441);
            flag_setMultipleValue(0x442, 4, 3);
            _gcfrontend_entrypoint_9(0x84);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/quiz/suquiz_entrypoint_19.s")
#else
// NONMATCHING: frame 88 vs 80, loop back-edge i!=hi+1 vs i<=hi, branch-likely/scheduling around tail, rodata labels
void suquiz_entrypoint_19(u32 arg0) {
    s32 i;
    s32 hi;
    s32 j;
    s32 sel;
    f32 f20;
    f32 tmp;

    switch (arg0) {
        case 0:
        case 2:
            D_80127614->unk26 = -1;
            D_80127614->unk28 = -1;
            D_80127614->unk29 = -1;
            break;
        case 1:
            D_80127614->unk26 = -1;
            break;
        case 4:
            D_80127614->unk29 = D_80127614->unk28;
            D_80127614->unk26 = -1;
            D_80127614->unk28 = -1;
            break;
        case 3:
        case 5:
            break;
    }
    if (arg0 == 0 || arg0 == 1 || arg0 == 2 || arg0 == 4) {
        if (func_800D3948()) {
            i = 3;
            hi = 6;
        } else {
            i = 0;
            hi = 2;
        }
        for (; i <= hi; i++) {
            if (i == D_80127614->unk29) {
                continue;
            }
            if (suquiz_entrypoint_9(i)) {
                continue;
            }
            if (suquiz_entrypoint_11(i)) {
                continue;
            }
            j = func_80800000_suquiz(i);
            f20 = func_80800074_suquiz(i, arg0, j);
            if (rand_f() <= f20) {
                sel = suquiz_entrypoint_4();
                f20 = rand_fBounded(D_80800F90_suquiz[sel][arg0][0], D_80800F90_suquiz[suquiz_entrypoint_4()][arg0][1] - 0.4f);
                tmp = func_8080009C_suquiz(i, arg0, j);
                {
                    f32 r = rand_f();
                    D_80127614->unk26 = i;
                    D_80127614->unk18 = f20;
                    D_80127614->unk27 = (r <= tmp);
                }
                break;
            }
        }
    }
    D_80127614->unk1C = 0.0f;
    D_80127614->unk25 = arg0;
}
#endif

void suquiz_entrypoint_20(s32 arg0) {
    if (arg0 != 0) {
        if (arg0 == 1) {
            flag_setValueTrue(0x582);
        }
    } else {
        flag_setValueTrue(0x583);
    }
}

void suquiz_entrypoint_21(s32 arg0, s32 arg1) {
    D_80127614->unk2A[arg0] = arg1;
}

void suquiz_entrypoint_22(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(D_80127614->unk0, arg0);
    ml_vec3f_copy(D_80127614->unkC, arg1);
}

void suquiz_entrypoint_23(void) {
    if (func_800D3948()) {
        D_80127614->unk20 = _gcstatusDll_entrypoint_17() * 60.0f;
    } else {
        D_80127614->unk20 = D_80800F70_suquiz[suquiz_entrypoint_4()][0];
    }
    D_80127614->unk24 = 1;
}

void suquiz_entrypoint_24(u32 arg0, s32 arg1) {
    D_80127614->unk34 = arg1;
    flag_setValueTrue(0x6E3);
    flag_setValueFalse(0x6EB);
    _glcutDll_entrypoint_6(arg0, 0x8A);
}

void suquiz_entrypoint_25(void) {
    if (!flag_getValue(0x6EB)) {
        _glcutDll_entrypoint_17();
        flag_setValueTrue(0x6EB);
    }
}

s16 suquiz_entrypoint_26(void) {
    return D_80127614->unk34;
}

void suquiz_entrypoint_27(void) {
    func_80108474(0x217, D_808010F0_suquiz, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/quiz/suquiz_entrypoint_28.s")
#else
// NONMATCHING: 1023.0f loads from .rodata (offset 0x60) instead of label R_80800F60_suquiz; registers t3-t5 vs t5-t9
void suquiz_entrypoint_28(s32 arg0, s32 arg1, s32 arg2) {
    SuQuizEntry* e = &D_808010FC_suquiz[arg1][arg0];

    func_800C3F48(((u32)(e->unk4 * 1023.0f) << 21) + ((e->unk0 & 0x7FF) + (((e->unk8 >> 5) & 0x3FF) << 11)));
}
#endif
