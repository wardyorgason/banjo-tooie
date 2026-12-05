#include "core2/1EC1AD0.h"
#include "core2/1E80A70.h"
#include "core2/1EC8070.h"
#include "freelist.h"
#include "core2/1ECB9F0.h"

typedef struct {
    f32 x;
    f32 y;
    s32 flag;
} Unk8012D600Slot;

typedef struct {
    FreeList* list;
    Unk8012D600Slot slots[2][5];
    s32 unk7C;
} Unk8012D600State;

extern Unk8012D600State D_8012D600;

s32 func_800E8918(u8, s32, f32*, f32*);

typedef struct {
    s32 unk0;
    s32 unk4;
} D_801234C0Elem;

extern D_801234C0Elem D_801234C0[];
extern u16 func_8001A0C0(s32, s32);
extern s32 func_800C4C34(s32, s32, s32, s32*);
extern f32 func_800E3928(s32, s32);
extern s32 D_8012D67C;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E81E0.s")
#else
// NONMATCHING: register choice for the shift/add pair (a1/a2 vs t3/t4) and one float load reordered
f32 func_800E81E0(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    s32 v;
    s32 sh;
    s32 q;
    f32 d;
    f32 a;
    f32 ret;

    v = func_8001A0C0(arg0, arg1);
    sh = ((v >> 2) & 0x7FF) << D_801234C0[(v >> 13) & 7].unk0;
    q = (D_801234C0[(v >> 13) & 7].unk4 + sh) / 256;
    a = (f32)(q - 0x1FF) / 511.0f;
    d = a - arg2;
    if (mlAbsF(d) < 9.999999975e-07f) {
        ret = 0.0f;
    } else {
        ret = arg3 / d;
    }
    return ret;
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk800E829C_E;

typedef struct {
    Unk800E829C_E e[5];
} Unk800E829C_S;

void func_800E829C(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            ((Unk800E829C_S*)&D_8012D600)[i].e[j + 1].unk0 = 0;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E82EC.s")
#else
// NONMATCHING: 2.0f*a built as a+a (original mul.s by a hoisted 2.0f in $f22), frame 168 vs 160, last range-check -1 store duplicated instead of shared, operand order of one bne
f32 func_800E81E0(s32, s32, f32, f32);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
    f32 unk28[3];
    s16 unk34;
    s16 unk36;
} Unk800E82ECElem;

void func_800E82EC(void) {
    Unk800E82ECElem* p;
    f32* target;
    u8* elem;
    f32 a;
    f32 b;
    f32 d;
    f32 s;
    s32 cap;
    s32 i;
    s32 k;
    s32 num;

    for (i = 0; i < 5; i++) {
        target = func_800A8984(i);
        if (target != NULL) {
            func_800CA6D4(target, &a, &b);
            d = a - b;
            s = 1.0f / d;
            D_8012D600.slots[D_8012D600.unk7C][i].x = -((a + b) * s);
            D_8012D600.slots[D_8012D600.unk7C][i].y = -((2.0f * a * b) * s);
            D_8012D600.slots[D_8012D600.unk7C][i].flag = 1;
        } else {
            D_8012D600.slots[D_8012D600.unk7C][i].flag = 0;
        }
    }
    D_8012D600.unk7C++;
    if (D_8012D600.unk7C >= 2) {
        D_8012D600.unk7C = 0;
    }
    if (flag_getValue(0xD4E) != 0 || flag_getValue(0xD4F) != 0) {
        _chjiggygamenew_entrypoint_2();
    }
    if (D_8012D600.list == NULL) {
        return;
    }
    cap = freelist_capacity(D_8012D600.list);
    if (cap < 2) {
        return;
    }
    num = 1;
    do {
        if (freelist_is_element_alive(D_8012D600.list, num) == 0) {
            continue;
        }
        elem = freelist_at(D_8012D600.list, num);
        for (k = 0; k < 5; k++) {
            p = (Unk800E82ECElem*)(elem + D_8012D600.unk7C * 0x118 + k * 0x38 + 0x10);
            if (p->unk36 != 0 && D_8012D600.slots[D_8012D600.unk7C][k].flag != 0) {
                if (p->unk0 < 0.0f || p->unk0 >= 304.0f || p->unk4 < 0.0f || p->unk4 >= 228.0f) {
                    p->unk34 = -1;
                } else {
                    if (*(s16*)(elem + 0x240) != 0) {
                        if (*(s16*)(elem + 0x240) == 1) {
                            d = func_800E81E0((s32)p->unk0, (s32)p->unk4,
                                              D_8012D600.slots[D_8012D600.unk7C][k].x,
                                              D_8012D600.slots[D_8012D600.unk7C][k].y);
                            p->unkC = -d;
                            s = p->unk8 - p->unkC;
                            if (mlAbsF(s) < *(f32*)(elem + 0xC)) {
                                p->unk34 = 1;
                            } else if (s > 0.0f) {
                                p->unk34 = 0;
                            } else {
                                p->unk34 = 1;
                            }
                            ml_getdiff_vec3f(p->unk28, p->unk1C, p->unk10);
                            ml_vec3f_apply_scale(p->unk28, p->unkC / p->unk8);
                            ml_vec3f_add(p->unk28, p->unk10);
                        }
                    } else {
                        if (func_8001A0C0((s32)p->unk0, (s32)p->unk4) == 0xFFFC) {
                            p->unk34 = 1;
                        } else {
                            p->unk34 = 0;
                        }
                    }
                }
            } else {
                p->unk34 = -1;
            }
            p->unk36 = 0;
        }
    } while (++num < cap);
}
#endif

void func_800E86DC(void) {
    if (D_8012D600.list != NULL) {
        freelist_free(D_8012D600.list);
        D_8012D600.list = NULL;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E8714.s")
#else
// NONMATCHING: registers/stack slots only (return byte reads slot+3, mine +3 off a different slot) and the 10 `sh -1` stores are one flat loop here, two induction variables in the original; same addresses
s32 func_800E8714(s32 arg0) {
    u8* elem;
    s32 slot;
    s32 j;
    s16* p;

    if (D_8012D600.list == NULL) {
        D_8012D600.list = freelist_new(0x244, 4);
    }
    elem = freelist_next(&D_8012D600.list, &slot);
    bzero(elem, 0x244);
    for (j = 0; j < 2; j++) {
        p = (s16*)(elem + j * 0x118 + 0x44);
        p[0x00] = -1;
        p[0x1C] = -1;
        p[0x38] = -1;
        p[0x54] = -1;
        p[0x70] = -1;
    }
    *(f32*)(elem + 0xC) = 20.0f;
    *(s16*)(elem + 0x240) = arg0;
    return ((u8*)&slot)[3];
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E87E0.s")
#else
// NONMATCHING: the u8 mask of arg0 lands in a1 after the D_8012D600 load (mine spills a0/moves a2)
void func_800E87E0(s32 arg0) {
    freelist_erase(D_8012D600.list, (u8)arg0);
    if (freelist_used_count(D_8012D600.list) == 0) {
        freelist_free(D_8012D600.list);
        D_8012D600.list = NULL;
    }
}
#endif

void func_800E8830(u8 arg0, f32* arg1) {
    ml_vec3f_copy(freelist_at(D_8012D600.list, arg0), arg1);
}

void func_800E8870(u8 arg0, f32 arg1) {
    *(f32*)((u8*)freelist_at(D_8012D600.list, arg0) + 0xC) = arg1;
}

void func_800E88AC(u8 arg0, s32 arg1) {
    func_800E8918(arg0, func_800A89F8(), 0, arg1);
}

void func_800E88E4(u8 arg0) {
    func_800E8918(arg0, func_800A89F8(), 0, 0);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    f32 unk1C[3];
    f32 unk28[3];
    s16 unk34;
    s16 unk36;
} Unk800E8918Elem;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC1AD0/func_800E8918.s")
#else
// NONMATCHING: register/stack-slot choice only (out-arg at sp+0x24 vs sp+0x38, elem spill 0x2C vs 0x34)
s32 func_800E8918(u8 arg0, s32 arg1, f32* arg2, f32* arg3) {
    Unk800E8918Elem* p;
    s32 sp24;
    u8* elem;
    s32 sp34[4];
    s32 ret;

    elem = freelist_at(D_8012D600.list, arg0);
    p = (Unk800E8918Elem*)(elem + D_8012D67C * 280 + arg1 * 56 + 0x10);
    if (p->unk36 != 0) {
        p->unk36 = 0;
    }
    ret = func_800C4C34(arg1, (s32)elem, (s32)p, &sp24);
    if (sp24 != 0 && ret != 0) {
        p->unk8 = func_800E3928(elem, sp34);
        func_800E3980(p->unk10);
        ml_vec3f_copy(p->unk1C, (f32*)elem);
        p->unk36 = 1;
    }
    if (arg3 != NULL) {
        arg3[0] = p->unk0;
        arg3[1] = p->unk4;
    }
    if (arg2 != NULL) {
        ml_vec3f_copy(arg2, p->unk28);
    }
    return p->unk34;
}
#endif

void func_800E8A20(void) {
    if (D_8012D600.list != NULL) {
        D_8012D600.list = freelist_defrag(D_8012D600.list);
    }
}
