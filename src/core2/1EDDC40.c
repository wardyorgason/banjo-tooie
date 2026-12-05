#include "core2/1EDDC40.h"

extern FreeList* D_80136E80;
extern u8 D_80136E88;
extern u8 D_80136E8B;
extern s32 D_80136EAC;
extern u8 D_80136EB0;

extern void func_800AAD28(f32*);
extern s32 func_80104544(Actor*);
extern s32 func_800C84B0(s32);
extern s32 func_800C696C(f32*, f32, f32, s32, f32*);
extern void ml_vec3f_to_vec3s(s16*, f32*);
extern void ml_vec3f_assign_value(f32*, f32, f32, f32);

typedef struct {
    /* 0x00 */ s16 next_free;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 vec[3][3];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 col[3][4];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 unk28;
} MyElement;

/* Prototypes for this file's functions and their callees. */
extern void ml_vec3s_clear(s16*);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_translateAngleDist(f32*, f32, f32);
extern f32 ml_max_f(f32, f32);
extern void func_800AAAE0(void*);
extern void func_800F1988(f32*, f32*, f32*);
extern s32 func_800F1B78(f32*, f32*, f32, f32);
extern s32 func_800BEF00(f32*, f32*, s32*, u32);
extern void _subaddiefade_entrypoint_11(Actor*, s32*);
extern void _subaddiefade_entrypoint_12(Actor*, s32, s32, s32);
extern void func_801049B4(MyElement*, f32*, s32*);
extern void func_801045AC(Actor*, f32*, f32*, s32);
extern void func_8010486C(MyElement*, f32*);
extern void func_801048E4(MyElement*, f32*);
extern void func_80104D80(s32*, s32);
extern void func_80104958(Actor*);
extern void func_80104E24(s32*, s32*);
extern void func_80105390(s32*, s32*);

extern s32 func_800D3948(void);
extern void func_8010D640(f32*);
extern f32 ml_vec3f_distance_sq(f32*, f32*);
extern s32 func_80101E14(Actor*, f32);
extern s32 func_801053D4(Actor*);
extern s32 _fxstep_entrypoint_15(s32, s32, s32*, s32*, f32*);
extern void func_800C4B64(f32);
extern void func_800C4B70(s32);
extern void func_800C4B7C(s32);
extern void func_8010D930(s32, s32, f32*, s32*);
extern f32 D_80124420[];
extern s32 D_8012442C;

extern void ml_vec3s_to_vec3f(f32*, s16*);
extern void ml_vec3i_assign_value(s32*, s32, s32, s32);
extern void ml_vec3i_copy(s32*, s32*);
extern int func_800F36D4(s32*, s32*);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_cross_product(f32*, f32*, f32*);
extern f32 ml_vec3f_dot_product(f32*, f32*);
extern f32 ml_vec3f_magnitude(f32*);

void func_80104350(void) {
	D_80136E80 = freelist_new(0x2C, 8);
}

void func_80104378(void) {
    freelist_free(D_80136E80);
    D_80136E80 = NULL;
}

void func_801043A0()
{
    if(D_80136E80)
    {
       D_80136E80 = freelist_defrag(D_80136E80);
    }
}
MyElement* func_801043D8(Actor* arg0) {
    if (arg0->unk8E == 0) {
        return NULL;
    }
    return freelist_at(D_80136E80, arg0->unk8E);
}

void* func_80104410(Actor* arg0) {
    if (arg0->unk8E == 0) {
        D_80136E8B = 0;
        D_80136EAC = 0;
        D_80136EB0 = 0;
        return &D_80136E88;
    }
    return freelist_at(D_80136E80, arg0->unk8E);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80104460.s")
#else
// NONMATCHING: arg in s1 not s0 (element ptr in s0), frame 8 bytes small
void func_80104460(Actor* arg0) {
    MyElement* p;
    s32 i;
    s32 idx;

    idx = 0;
    p = freelist_next(&D_80136E80, &idx);
    arg0->unk8E = idx;
    p->unk3 = 0;
    p->unk24 = 0;
    p->unk28 = 0;
    for (i = 0; i < 3; i++) {
        ml_vec3s_clear(p->vec[i]);
        p->col[i][0] = 0xFF;
        p->col[i][1] = 0xFF;
        p->col[i][2] = 0xFF;
        p->col[i][3] = 0xFF;
    }
}
#endif

void func_80104504(Actor* arg0) {
    if (arg0->unk8E != 0) {
        freelist_erase(D_80136E80, arg0->unk8E);
        arg0->unk8E = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80104544.s")
#else
// NONMATCHING: result kept in a0 instead of v0 (p in v1), epilogue duplicated into the branch
s32 func_80104544(Actor* arg0) {
    MyElement* p = func_801043D8(arg0);
    return p != NULL && p->unk3 != 0;
}
#endif

void func_80104580(Actor* arg0) {
    MyElement* p = func_801043D8(arg0);
    if (p != NULL) {
        p->unk3 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_801045AC.s")
#else
// NONMATCHING: stores p->unk3 before the loads; mfc1 target t8 not t7
void func_801045AC(Actor* arg0, f32* arg1, f32* arg2, s32 arg3) {
    MyElement* p;
    s32 sp30[3];
    s32 sp24[3];

    p = func_80104410(arg0);
    func_80104958(p);
    func_800AAAE0((u8*)p + 0x18);
    func_8010486C(p, arg1);
    p->unk3 = 1;
    p->unk16 = (s16)arg2[1];
    p->unk24 = arg3;
    if (!p->unk28) {
        func_801049B4(p, arg2, sp30);
        func_80104D80(sp30, 0x28);
        func_80104E24(sp30, sp24);
        _subaddiefade_entrypoint_11(arg0, sp24);
        p->unk28 = 1;
    }
}
#endif

s32 func_80104668(Actor* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4) {
    MyElement* p;
    f32 sp18[3];

    if (func_80104544(arg0) == 0) {
        return 0;
    }
    p = func_801043D8(arg0);
    if (p->unk24 & 0x8000) {
        return 0;
    }
    ml_vec3f_copy(arg2, arg1);
    arg2[1] = (f32)p->unk16;
    arg4[0] = ml_max_f(0.0f, arg1[1] - arg2[1]);
    func_801048E4(p, sp18);
    func_800F1988(sp18, arg3, arg3 + 1);
    arg3[2] = 0.0f;
    return 1;
}

f32 func_8010473C(Actor* arg0, s32 arg1) {
    MyElement* p = func_801043D8(arg0);
    if (arg1 != 0) {
        func_801048E4(p, arg1);
    }
    return p->unk16;
}

typedef struct {
    u8 pad0[0x78];
    u32 unk78_2 : 30;
    u32 unk78_1 : 1;
    u32 unk78_0 : 1;
} Actor78Bits;

void func_80104780(Actor* arg0) {
    MyElement* p;
    s32 sp38[3];
    s32 sp2C[3];
    s32 i;

    p = func_801043D8(arg0);
    if (!((Actor78Bits*)arg0)->unk78_1) {
        return;
    }
    if (arg0->unk74_5) {
        return;
    }
    if (p->unk3 == 0) {
        return;
    }
    func_801049B4(p, arg0->position, sp38);
    func_80104D80(sp38, 0x28);
    func_80104E24(sp38, sp2C);
    if (arg0->unk70_2 && !(p->unk24 & 0x4200000)) {
        func_80105390(sp2C, sp2C);
    }
    for (i = 0; i < 3; i++) {
        ((u8*)arg0)[0x98 + i] = (((u8*)arg0)[0x98 + i] * 3 + sp2C[i]) >> 2;
    }
}

void func_8010486C(MyElement* arg0, f32* arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        ((s8*)arg0)[i] = arg1[i] * 127.0f;
    }
}

void func_801048E4(MyElement* arg0, f32* arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg1[i] = ((s8*)arg0)[i] * 0.007874014787f;
    }
}

typedef struct {
    s32 unk0;
    s16 unk4[3][3];
} Struct_80104958;

void func_80104958(Actor* arg0) {
    f32 sp34[3][3];
    s32 i;

    func_800AAD28(sp34[0]);
    for (i = 0; i < 3; i++) {
        ml_vec3f_to_vec3s(((Struct_80104958*)arg0)->unk4[i], sp34[i]);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_801049B4.s")
#else
// NONMATCHING: stack slot assignment of the many local vec3s, register allocation, add.s operand order (commutative), .rodata vs D_8012644x labels, and li a2,0 vs mfc1 a2,$f20 for the 0.0f arg
void func_801049B4(MyElement* arg0, f32* arg1, s32* arg2) {
    f32 sp114[3];
    f32 pos[3][3];
    s32 col[3][3];
    f32 sp108[3];
    f32 spD4[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp70[3];
    f32 spE0[3];
    f32 spC8[3];
    f32 spFC[3];
    f32 d;
    f32 s;
    s32 i;
    s32 j;

    if (arg0->unk24 & 0x200000) {
        ml_vec3i_assign_value(arg2, 0xFF, 0xFF, 0xFF);
        return;
    }
    ml_vec3f_copy(sp114, arg1);
    for (i = 0; i < 3; i++) {
        ml_vec3s_to_vec3f(pos[i], arg0->vec[i]);
        for (j = 0; j < 3; j++) {
            col[i][j] = arg0->col[i][j];
        }
    }
    if (func_800F36D4(col[0], col[1]) && func_800F36D4(col[0], col[2])) {
        ml_vec3i_copy(arg2, col[0]);
        return;
    }
    ml_getdiff_vec3f(sp108, sp114, pos[0]);
    ml_getdiff_vec3f(spD4, pos[0], pos[1]);
    ml_getdiff_vec3f(sp64, pos[1], pos[0]);
    ml_getdiff_vec3f(sp58, pos[2], pos[0]);
    ml_getdiff_vec3f(sp4C, pos[2], pos[1]);
    ml_vec3f_cross_product(sp70, sp64, sp58);
    ml_vec3f_cross_product(spE0, sp4C, sp70);
    d = ml_vec3f_dot_product(sp108, spE0);
    if (d == 0.0f) {
        d = 0.1f;
    }
    s = -ml_vec3f_dot_product(spD4, spE0) / d;
    ml_vec3f_assign_value(spC8, sp108[0] * s + pos[0][0], 0.0f, sp108[1] * s + pos[0][1]);
    ml_getdiff_vec3f(spFC, spC8, pos[1]);
    s = ml_vec3f_magnitude(spFC) / (ml_vec3f_magnitude(spE0) + 0.01f);
    for (i = 0; i < 3; i++) {
        arg2[i] = (s32)((f32)(col[2][i] - col[1][i]) * s + (f32)col[1][i]);
    }
    ml_getdiff_vec3f(spFC, spC8, pos[0]);
    s = 1.0f - ml_vec3f_magnitude(sp108) / (ml_vec3f_magnitude(spFC) + 0.01f);
    for (i = 0; i < 3; i++) {
        arg2[i] = (s32)((f32)(col[0][i] - arg2[i]) * s + (f32)arg2[i]);
    }
    if (arg0->unk24 & 0x4000000) {
        func_80105390(arg2, arg2);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80104D80.s")
#else
// NONMATCHING: $f2/$f0 swapped for the converted arg and the scale factor
void func_80104D80(s32* arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = (s32)(arg0[i] * (1.0f - (f32)arg1 * 0.00390625f) + (f32)arg1);
    }
}
#endif

void func_80104E24(s32* arg0, s32* arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < 0) {
            arg1[i] = 0;
        } else if (arg0[i] >= 0x100) {
            arg1[i] = 0xFF;
        } else {
            arg1[i] = arg0[i];
        }
    }
}

s32 func_80104E78(Actor* arg0) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    s32 ret;

    ml_vec3f_copy(sp3C, arg0->position);
    ml_vec3f_copy(sp30, arg0->position);
    sp3C[1] -= 300.0f;
    sp30[1] += 100.0f;
    ret = func_800BEF00(sp30, sp3C, sp24, arg0->unk14);
    if (ret != 0) {
        func_801045AC(arg0, sp24, sp3C, *(s32*)((u8*)ret + 8));
        return 1;
    }
    _subaddiefade_entrypoint_12(arg0, 0xFF, 0xFF, 0xFF);
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80104F2C.s")
#else
// NONMATCHING: sp24 buffer at sp+0x28 instead of sp+0x24 (4-byte stack slot)
void func_80104F2C(Actor* arg0, s32 arg1, s32 arg2) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp24[3];
    void* res;

    if (arg1 == 0 && arg2 == 0) {
        return;
    }
    ml_vec3f_copy(sp4C, arg0->position);
    ml_vec3f_copy(sp40, arg0->position);
    sp4C[1] -= 300.0f;
    sp40[1] += 100.0f;
    res = (void*)func_800BEF00(sp40, sp4C, sp34, arg0->unk14);
    if (res == NULL) {
        return;
    }
    if (arg1 != 0) {
        func_801045AC(arg0, sp34, sp4C, *(s32*)((u8*)res + 8));
    }
    if (arg2 != 0) {
        arg0->position[1] = sp4C[1];
        if (func_800F1B78(sp24, sp34, arg0->rotation[1], 1.0f) != 0) {
            arg0->rotation[0] = sp24[0];
            arg0->rotation[2] = sp24[2];
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80105010.s")
#else
// NONMATCHING: stack slots 4/8 bytes high, unk3 store moved before the loads
s32 func_80105010(Actor* arg0) {
    MyElement* p;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    s32 sp30[3];
    s32 sp24[3];
    void* res;

    p = func_80104410(arg0);
    ml_vec3f_copy(sp58, arg0->position);
    ml_vec3f_copy(sp4C, arg0->position);
    ml_translateAngleDist(sp58, arg0->rotation[1], 80.0f);
    ml_translateAngleDist(sp4C, arg0->rotation[1], -80.0f);
    res = (void*)func_800BEF00(sp58, sp4C, sp40, arg0->unk14);
    if (res != NULL) {
        func_80104958(p);
        func_800AAAE0((u8*)p + 0x18);
        func_8010486C(p, sp40);
        p->unk3 = 1;
        p->unk16 = (s16)sp4C[1];
        p->unk24 = *(s32*)((u8*)res + 8);
        func_801049B4(p, sp4C, sp30);
        func_80104D80(sp30, 0x28);
        func_80104E24(sp30, sp24);
        _subaddiefade_entrypoint_11(arg0, sp24);
        p->unk28 = 1;
        return 1;
    }
    _subaddiefade_entrypoint_12(arg0, 0xFF, 0xFF, 0xFF);
    return 0;
}
#endif

s32 func_80105138(Actor* arg0, f32* arg1, f32 arg2, f32 arg3, f32* arg4) {
    f32* a0;
    f32* out;

    if (arg1 != NULL) {
        a0 = arg1;
    } else {
        a0 = (f32*)((u8*)arg0 + 4);
    }
    out = arg4;
    return func_800C696C(a0, arg2, arg3, arg0->unk14, out);
}

s32 func_8010518C(Actor* arg0) {
    if (func_80104544(arg0) == 0) {
        return 0;
    }
    return func_801043D8(arg0)->unk24;
}

s32 func_801051C8(Actor* arg0, f32* arg1) {
    if (func_80104544(arg0) == 0) {
        ml_vec3f_assign_value(arg1, 0.0f, 1.0f, 0.0f);
        return 0;
    }
    func_801048E4(func_801043D8(arg0), arg1);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDDC40/func_80105230.s")
#else
// NONMATCHING: stack slots 4 bytes off (sp+0x58 vs 0x5C for the local vec3), register/scheduling only, and .rodata vs D_80126450 label for the 2250000.0f constant
s32 func_80105230(Actor* arg0, f32* arg1) {
    f32 sp58[3];
    s32 sp50;
    s32 sp4C;
    f32 sp48;
    f32* p;
    s32 idx;

    if (func_800D3948()) {
        return 0;
    }
    func_8010D640(sp58);
    if (2250000.0f <= ml_vec3f_distance_sq(sp58, arg0->position)) {
        return 0;
    }
    if (arg1 != NULL) {
        p = arg1;
    } else {
        p = D_80124420;
    }
    idx = 0;
    while (*p != -1.0f) {
        if (func_80101E14(arg0, *p)) {
            if (_fxstep_entrypoint_15(func_801053D4(arg0), idx & 1, &sp50, &sp4C, &sp48)) {
                func_800C4B64(sp48);
                func_800C4B70(sp4C);
                func_800C4B7C(sp50);
                func_8010D930(2, arg0->unk70_0, arg0->position, &D_8012442C);
            }
            return 1;
        }
        p++;
        idx++;
    }
    return 0;
}
#endif

void func_80105390(s32* arg0, s32* arg1) {
    s32 v = (s32)((f32)(arg1[0] + arg1[1] + arg1[2]) / 3.0f);
    arg0[0] = v;
    arg0[1] = v;
    arg0[2] = v;
}

s32 func_801053D4(Actor* arg0) {
    s32 v = func_800C84B0(func_8010518C(arg0));
    if (v == 0) {
        v = 1;
    }
    return v;
}
