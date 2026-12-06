#include "core2/1ED4E30.h"
#include "core2/1EB3750.h"
#include "freelist.h"

extern s32 D_80135960;
extern s16 D_80123DE0[];

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    u32 unk2C;
    u8 unk30_4 : 4;
    u8 unk30_0 : 4;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 pad35[3];
    FreeList* unk38;
    s32 unk3C[5];
} Struct800FB5F8;

extern Struct800FB5F8 D_801357D0[];
extern u8 D_801359B0;

Struct800FB5F8* func_800FB5F8(s32 arg0);
void func_800FBF9C(Struct800FB5F8*, s32*, s32*, s32*);
void func_800FBEC8(Struct800FB5F8*, s32*, s32*);
void func_800FC508(s32, s32, s32, s32);
void func_800FCB54(s32, s32, s32, f32);
void func_800FCB9C(s32, s32, s32, f32, s32*);
void func_800174C0(u8, s32);
void func_80017244(void);
void func_80016E7C(void);
s32 func_800FC3D8(s32, s32, s32, f32);
extern u8 D_80123E40;
s32 func_800FE7A8(s32);
void func_800FCB00(s32, s32, s32, s32);
s32 func_80017108(u8);
s32 func_80017D74(s32, s32, s32);
void func_800172D4(u8, s32);
s32 func_80017764(s32);
s32 func_80017210(u8);
s32 func_800177C4(s32);
s32 func_800178C4(u8, s32, s32);
void func_800FE614(void);
void func_80017864(void);
void func_800FB908(void);
extern f32 D_80135964;
extern s32 D_80135980;
extern s16 D_80135988;
extern s16 D_8013598A;
extern f32 D_801359B4;
extern f32 D_801359B8;
void func_80017404(u8, s32);
void func_800FB6E0(Struct800FB5F8*, s32);
void func_800FB774(Struct800FB5F8*);

void func_800FB540(unkStruct800FB540* arg0) {
    s16* var_v1;
    s32 var_v0;

    if (arg0->unk33 == 0) {
        func_800FED70(arg0->unk28, arg0);
        arg0->unk33 = 1U;
        var_v1 = &D_80123DE0;
        for (var_v0 = 0;var_v0 != 0x30;var_v0++)
        {
        if (arg0->unk28 == D_80123DE0[var_v0]) 
        {
            flag_setValueTrue(var_v0 + 0x53E);
            return;
        }
        var_v1 ++;
        }
    }
}

void func_800FB5BC(unkStruct800FB540* arg0) {
    if (arg0->unk33 != 0) {
        func_800FED90(arg0->unk28, arg0);
        arg0->unk33 = 0U;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FB5F8.s")
#else
// NONMATCHING: only the order of the two address-setup addiu (LO16 relocs) differs
Struct800FB5F8* func_800FB5F8(s32 arg0) {
    Struct800FB5F8* ret;
    Struct800FB5F8* p;

    ret = NULL;
    p = D_801357D0;
    do {
        if (arg0 == p->unk28) {
            return p;
        }
        if (ret == NULL && p->unk28 < 0) {
            ret = p;
        }
        p++;
    } while (p < D_801357D0 + 6);
    return ret;
}
#endif

s32 func_800FB650(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp24;
    s32 i;
    s32* v;

    freelist_clear(((Struct800FB5F8*)arg0)->unk38);
    for (i = 0; i < 5; i++) {
        ((Struct800FB5F8*)arg0)->unk3C[i] = 0;
    }
    v = freelist_next(&((Struct800FB5F8*)arg0)->unk38, &sp24);
    v[0] = arg1;
    v[1] = arg2;
}

void func_800FB6C0(s32 arg0, s32 arg1) {
    func_800FB650(arg0, arg1, arg1);
}

void func_800FB6E0(Struct800FB5F8* arg0, s32 arg1) {
    arg0->unk0 = 0.0f;
    arg0->unk4 = 0.0f;
    arg0->unk8 = D_801359B4;
    arg0->unkC = D_801359B8;
    arg0->unk18 = D_801359B4;
    arg0->unk1C = D_801359B8;
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    arg0->unk28 = 0xFFFF;
    arg0->unk2A = 0;
    arg0->unk2C = -1;
    arg0->unk30_0 = 0;
    arg0->unk31 = 0;
    arg0->unk32 = 0;
    arg0->unk34 = 0;
    arg0->unk10 = 0;
    arg0->unk14 = 1.0f;
    if (!arg1) {
        arg0->unk33 = 0;
    }
}

void func_800FB774(Struct800FB5F8* arg0) {
    func_800FB6C0((s32)arg0, func_80017764(arg0->unk28));
    func_800FB5BC((unkStruct800FB540*)arg0);
    arg0->unk28 = -1;
    arg0->unk30_4 = 0;
    func_80017404(arg0 - D_801357D0, (s16)arg0->unk20);
    func_800FB6E0(arg0, 0);
    func_800172D4(arg0 - D_801357D0, -1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FB808.s")
#else
// NONMATCHING: only the order of the two address-setup addiu (LO16 of D_801357D0 / D_801359B0) differs
void func_800FB808(void) {
    Struct800FB5F8* p;
    s32 j;

    if (D_80123E40) {
        func_800FB908();
    }
    D_80123E40 = 1;
    D_801359B4 = 0;
    D_801359B8 = 1.0f;
    p = D_801357D0;
    do {
        p->unk28 = -1;
        p->unk20 = 0;
        p->unk2A = 0;
        p->unk24 = 0;
        p->unk4 = 0.0f;
        p->unk30_4 = 0;
        p->unk38 = freelist_new(8, 4);
        func_800FB6E0(p, 0);
        for (j = 0; j < 5; j++) {
            p->unk3C[j] = 0;
        }
        p++;
    } while (p < D_801357D0 + 6);
    func_800FE614();
    func_80017864();
}
#endif

void func_800FB908(void) {
    Struct800FB5F8* p;

    func_80017244();
    func_80016E7C();
    for (p = D_801357D0; p < D_801357D0 + 6; p++) {
        freelist_free(p->unk38);
        p->unk38 = NULL;
    }
    D_80123E40 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FB968.s")
#else
// NONMATCHING: frame is 96 not 88, the 0.05f constants come from .rodata instead of the
// D_80126150 label in .late_rodata, bltzl/beqzl/bnezl vs plain branches, and $s/$v register
// choice. Call list is identical.
s32 func_80090200(void);
s32 func_800A5490(void);
f32 time_getDelta(void);
f32 ml_min_f(f32, f32);
s32 func_80017778(s32);
void func_80017534(u8, s32, s32);
void func_800175F0(void);
void func_800FDC58(s32);
void func_80017EC0(s32);
s32 func_800170D4(u8);
u32 func_80017070(u8);

void func_800FB968(void) {
    Struct800FB5F8* base;
    Struct800FB5F8* p;
    u8* flagp;
    f32 delta;
    s32 flag;
    s32 idx;
    u8 idx8;
    s32 s2;
    u32 mask;
    u32 a0;
    s32 v0;
    s32 v;

    delta = time_getDelta();
    flagp = (u8*)&D_801359B0 + 1;
    flag = *flagp;
    if (func_80090200() != 0) {
        flag = func_800A5490();
        *flagp = flag;
    }
    base = D_801357D0;
    p = base;
    do {
        if (p->unk28 >= 0) {
            p->unk4 = ml_min_f(p->unk4 + delta, 600.0f);
            if (p->unk4 > 1.0f && func_80017778(p - base) != 0) {
                func_800FB774(p);
            } else if (flag != 0) {
                if (p->unk18 != p->unk10 || p->unk1C != p->unk14) {
                    p->unk18 += (p->unk10 - p->unk18) * 0.05f;
                    p->unk1C += (p->unk14 - p->unk1C) * 0.05f;
                    func_80017534(p - base, *(s32*)&p->unk18, *(s32*)&p->unk1C);
                }
            } else {
                if (p->unk18 != p->unk8 || p->unk1C != p->unkC) {
                    p->unk18 += (p->unk8 - p->unk18) * 0.05f;
                    p->unk1C += (p->unkC - p->unk1C) * 0.05f;
                    func_80017534(p - base, *(s32*)&p->unk18, *(s32*)&p->unk1C);
                }
            }
        }
        p++;
    } while (p < (Struct800FB5F8*)&D_801359B0);

    func_800175F0();
    func_800FDC58(flag);

    p = base;
    do {
        if (p->unk28 >= 0) {
            idx = p - base;
            func_80017EC0(idx);
            idx8 = idx;
            s2 = func_800170D4(idx8);
            mask = func_80017070(idx8);
            v0 = func_800177C4(idx);
            s2 &= mask;
            a0 = p->unk2C & mask;
            if ((v0 != 0 && a0 != 0) || (v0 == 0 && s2 == 0)) {
                if (s2 != 0 || a0 != 0) {
                    func_80017404(idx8, *(s16*)((u8*)p + 0x22));
                    p->unk34 = 0;
                } else {
                    func_80017404(idx8, 0);
                    p->unk34 = 1;
                }
            }
        }
        p++;
    } while (p < (Struct800FB5F8*)&D_801359B0);

    if (D_801359B0 != 0) {
        D_801359B0 = 0;
        p = base;
        do {
            if (p->unk28 >= 0 && p->unk2A != 0) {
                if (p->unk0 > 0.0f) {
                    p->unk0 -= time_getDelta();
                    D_801359B0 = 1;
                } else if (p->unk2A < 0) {
                    v = p->unk20 + p->unk2A;
                    p->unk20 = v;
                    if (p->unk31 != 0 && p->unk24 == 0 && v <= 0) {
                        func_800FB774(p);
                    } else {
                        if (p->unk24 < p->unk20) {
                            D_801359B0 = 1;
                        } else {
                            /* the original's sb here (0x800FBD8C) is jumped over: dead code */
                            p->unk20 = p->unk24;
                            p->unk2A = 0;
                        }
                        if (p->unk34 == 0) {
                            func_80017404(p - base, *(s16*)((u8*)p + 0x22));
                        }
                    }
                } else {
                    if (p->unk20 < p->unk24) {
                        if (p->unk20 == 0) {
                            p->unk4 = 0.0f;
                        }
                        v = p->unk20 + p->unk2A;
                        p->unk20 = v;
                        if (v < p->unk24) {
                            D_801359B0 = 1;
                        } else {
                            p->unk20 = p->unk24;
                            p->unk2A = 0;
                        }
                        if (p->unk34 == 0) {
                            func_80017404(p - base, *(s16*)((u8*)p + 0x22));
                        }
                    } else {
                        p->unk2A = 0;
                    }
                }
            }
            p++;
        } while (p < (Struct800FB5F8*)&D_801359B0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FBEC8.s")
#else
// NONMATCHING: branch-likely vs plain branch, register choice and order only
void func_800FBEC8(Struct800FB5F8* arg0, s32* arg1, s32* arg2) {
    s32 best;
    s32 best2;
    s32 i;
    s32 cap;
    s32* e;

    cap = freelist_capacity(arg0->unk38);
    best = 0x7FFF;
    best2 = 0x40000000;
    for (i = 1; i < cap; i++) {
        if (freelist_is_element_alive(arg0->unk38, i)) {
            e = freelist_at(arg0->unk38, i);
            if (e[0] < best) {
                best = e[0];
                best2 = e[1];
            } else if (e[0] == best) {
                if (e[1] < best2) {
                    best = e[0];
                    best2 = e[1];
                }
            }
        }
    }
    *arg1 = best;
    *arg2 = best2;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FBF9C.s")
#else
// NONMATCHING: frame 56 vs 64 (one saved-arg slot pair) and the order of the leading loads/moves only
void func_800FBF9C(Struct800FB5F8* arg0, s32* arg1, s32* arg2, s32* arg3) {
    s32 sp34;
    s32 v;
    s32* e;

    sp34 = *arg2;
    v = *arg1;
    if (*arg3 != 0 && !freelist_is_element_alive(arg0->unk38, *arg3)) {
        *arg3 = 0;
    }
    if (v < 0) {
        e = freelist_at(arg0->unk38, 1);
        if (e[0] < func_80017764(arg0->unk28)) {
            v = func_80017764(arg0->unk28);
        } else {
            v = e[0];
        }
        if (*arg3 != 0) {
            e = freelist_at(arg0->unk38, *arg3);
            *arg2 = e[1];
            freelist_erase(arg0->unk38, *arg3);
            *arg3 = 0;
            func_800FBEC8(arg0, arg1, &sp34);
            return;
        }
    }
    if (*arg3 == 0) {
        e = freelist_at(arg0->unk38, 1);
        if (v > e[0] || (v == e[0] && sp34 >= e[1])) {
            func_800FB650((s32)arg0, v, sp34);
        } else {
            freelist_next(&arg0->unk38, arg3);
        }
    }
    if (*arg3 != 0) {
        e = freelist_at(arg0->unk38, *arg3);
        e[0] = v;
        e[1] = sp34;
    }
    func_800FBEC8(arg0, arg1, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FC124.s")
#else
// NONMATCHING: the a1 argument move comes after the a0 %lo addiu (instruction order only)
void func_800FC124(u32 arg0) {
    s32 v;

    if (arg0 == D_80135988) {
        return;
    }
    func_800FB6E0((Struct800FB5F8*)&D_80135960, 0);
    func_800172D4(5, arg0);
    D_80135988 = arg0;
    v = func_80017764(arg0);
    D_80135980 = v;
    D_8013598A = 0;
    D_80135964 = 0.0f;
    func_800FB6C0((s32)&D_80135960, v);
}
#endif

void func_800FC1A8()
{
    func_800FB774((Struct800FB5F8*)&D_80135960);
}

void func_800FC1CC(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].unk28 >= 0) {
            func_800FCB00(D_801357D0[i].unk28, arg0, arg1, 1);
        }
    }
}

void func_800FC240(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].unk28 >= 0 && !func_800FE7A8(D_801357D0[i].unk28)) {
            func_800FCB00(D_801357D0[i].unk28, arg0, arg1, 1);
        }
    }
}

void func_800FC2C4(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].unk28 >= 0 && (*(u32*)((u8*)&D_801357D0[i] + 0x30) >> 28) == 0) {
            func_800FCB00(D_801357D0[i].unk28, arg0, arg1, 1);
        }
    }
}

void func_800FC348(u32 arg0, u32 arg1, u32 arg2) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].unk28 >= 0 && !func_800FE7A8(D_801357D0[i].unk28)) {
            func_800FCB00(D_801357D0[i].unk28, arg0, arg1, arg2);
        }
    }
}

s32 func_800FC3D8(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    s32 v;
    s32 ret;

    if (arg3 == 0.0f) {
        return 0x7FFF;
    }
    if (arg2 == -1) {
        arg2 = func_80017764(arg0);
    }
    if (arg1 == arg2) {
        return 1;
    }
    if (arg3 == 0.0f) {
        ret = arg1 - arg2;
    } else {
        v = (s32)((f32)(arg1 - arg2) / (arg3 * 30.0f) + 1.0f);
        ret = v;
        if (v < 0) {
            ret = -v;
        } else if (v == 0) {
            ret = 1;
        }
    }
    return ret;
}

s32 func_800FC4B0(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    Struct800FB5F8* p;

    if (arg1 == -1) {
        p = func_800FB5F8(arg0);
        if (p == NULL) {
            return 0;
        }
        arg1 = p->unk20;
    }
    return func_800FC3D8(arg0, arg1, arg2, arg3);
}

void func_800FC508(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Struct800FB5F8* p;

    if (arg1 == -1) {
        arg1 = func_80017764(arg0);
    }
    if (arg3 == -1) {
        arg3 = arg1;
    }
    p = func_800FB5F8(arg0);
    if (p == NULL) {
        return;
    }
    if (p->unk28 < 0 || arg2 != 0) {
        func_800FB6E0(p, arg2);
        p->unk28 = arg0;
        p->unk2A = 0;
        p->unk31 = 0;
        p->unk4 = 0.0f;
        func_800FB6C0((s32)p, arg3);
        func_800172D4(p - D_801357D0, arg0);
    }
    if (p->unk34 == 0) {
        func_80017404(p - D_801357D0, (s16)arg1);
    }
    p->unk20 = arg1;
    func_800FB540((unkStruct800FB540*)p);
}

void func_800FC618(s32 arg0, s32 arg1) {
    func_800FC508(arg0, arg1, 0, -1);
}

void func_800FC63C(u32 arg0, u32 arg1) {
    func_800FC508(arg0, arg1, 1, -1);
}

void func_800FC660(s32 arg0) {
    func_800FC508(arg0, -1, 1, -1);
}

void func_800FC688(s32 arg0, s32 arg1) {
    func_800FC508(arg0, 1, 1, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FC6B0.s")
#else
// NONMATCHING: order of `move a1,v0` / `sw v0,32(s0)` / `move a0,s0` differs
void func_800FC6B0(u32 arg0) {
    Struct800FB5F8* p;
    s32 v;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        if (p->unk28 < 0) {
            func_800FB6E0(p, 0);
            p->unk2A = 0;
            p->unk28 = arg0;
            p->unk4 = 0.0f;
            func_800172D4(p - D_801357D0, arg0);
            v = func_80017764(arg0);
            p->unk20 = v;
            func_800FB6C0((s32)p, v);
        }
        func_800FB540((unkStruct800FB540*)p);
    }
}
#endif

void func_800FC74C(u32 arg0) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL && p->unk28 >= 0) {
        func_800FB774(p);
    }
}

void func_800FC788(s32 arg0, s32 arg1) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        p->unk30_4 = arg1;
    }
}

void func_800FC7C4() {
    Struct800FB5F8* p;

    for (p = D_801357D0; p < D_801357D0 + 6; p++) {
        if (p->unk28 >= 0) {
            func_800FB774(p);
        }
    }
}

void func_800FC81C() {
    Struct800FB5F8* p;

    for (p = D_801357D0; p < D_801357D0 + 6; p++) {
        if (p->unk28 >= 0 && !func_800FE7A8(p->unk28)) {
            func_800FB774(p);
        }
    }
}

void func_800FC884(void) {
    Struct800FB5F8* p;

    for (p = D_801357D0; p < D_801357D0 + 6; p++) {
        if (p->unk28 >= 0 && (*(u32*)((u8*)p + 0x30) >> 28) == 0) {
            func_800FB774(p);
        }
    }
}

void func_800FC8EC(s32 arg0) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        p->unkC = 1.0f;
        p->unk14 = 1.0f;
        p->unk8 = 0.0f;
        p->unk10 = 0.25f;
    }
}

void func_800FC934(s32 arg0, f32 arg1, f32 arg2) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        p->unk8 = arg1;
        p->unkC = arg2;
        p->unk30_0 = 1;
    }
}

void func_800FC97C(s32 arg0, f32 arg1, f32 arg2) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        p->unk10 = arg1;
        p->unk14 = arg2;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FC9B4.s")
#else
// NONMATCHING: instruction order only (two addiu setups and the loads/stores)
void func_800FC9B4(s32 arg0, f32 arg1) {
    Struct800FB5F8* p;

    if (arg0) {
        D_801359B4 = arg1;
        D_801359B8 = 1.0f;
    } else {
        D_801359B4 = 0.0f;
        D_801359B8 = 1.0f;
    }
    p = D_801357D0;
    do {
        if (!(p->unk28 < 0 || func_800FE7A8(p->unk28) || p->unk30_0)) {
            p->unk8 = D_801359B4;
            p->unkC = D_801359B8;
        }
        p++;
    } while (p != (Struct800FB5F8*)&D_80135960);
}
#endif

void func_800FCA90(u32 arg0) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        p->unk31 = 1;
        if (p->unk20 == 0 || p->unk34 != 0) {
            func_800FB774(p);
        }
    }
}

void func_800FCAE0(u32 arg0, u32 arg1, u32 arg2) {
    func_800FCB54(arg0, arg1, arg2, 0.0f);
}

void func_800FCB00(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800FCB9C(arg0, arg1, arg2, 0.0f, &func_800FB5F8(arg0)->unk3C[arg3]);
}

void func_800FCB54(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    func_800FCB9C(arg0, arg1, arg2, 0.0f, func_800FB5F8(arg0)->unk3C);
}

void func_800FCB9C(s32 arg0, s32 arg1, s32 arg2, f32 arg3, s32* arg4) {
    Struct800FB5F8* p;
    u8 idx;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        if (p->unk28 < 0) {
            if (arg1 == 0) {
                return;
            }
            func_800FB6E0(p, 0);
            idx = ((u8*)p - (u8*)D_801357D0) / 0x50;
            func_800172D4(idx, arg0);
            p->unk28 = arg0;
            p->unk20 = 0;
            p->unk4 = 0.0f;
            func_800FB6C0((s32)p, 0);
            if (p->unk34 == 0) {
                func_80017404(idx, 0);
            }
        }
        func_800FBF9C(p, &arg1, &arg2, arg4);
        p->unk0 = arg3;
        if (p->unk20 < arg1) {
            p->unk2A = arg2;
        } else {
            p->unk2A = -arg2;
        }
        p->unk24 = arg1;
        if (arg1 != 0) {
            func_800FB540((unkStruct800FB540*)p);
        } else {
            func_800FB5BC((unkStruct800FB540*)p);
        }
        D_801359B0 = 1;
    }
}

s32 func_800FCCD4(s32 arg0) {
    Struct800FB5F8* p;
    s32 ret;

    p = func_800FB5F8(arg0);
    if (p == NULL || p->unk28 == -1) {
        ret = 0;
    } else {
        ret = 1;
    }
    return ret;
}

void func_800FCD14(s32 arg0, s32 arg1) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        func_800174C0(p - D_801357D0, arg1);
    }
}

void func_800FCD5C(void) {
    Struct800FB5F8* p;

    if (D_80123E40) {
        for (p = D_801357D0; p < D_801357D0 + 6; p++) {
            p->unk38 = freelist_defrag(p->unk38);
        }
    }
}

s32 func_800FCDB4(s32 arg0) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        return p->unk2C;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED4E30/func_800FCDE0.s")
#else
// NONMATCHING: frame 48 vs 32 and register choice (idx spilled) only
s32 func_800FCDE0(u32 arg0, s32 arg1, s32 arg2) {
    Struct800FB5F8* ret;
    s32 idx;

    ret = func_800FB5F8(arg0);
    if (ret == NULL) {
        return 0;
    }
    if (ret->unk32 != 0 && arg1 == ret->unk2C) {
        return 1;
    }
    idx = ret - D_801357D0;
    if (func_80017108(idx) != arg0) {
        goto fail;
    }
    if (func_80017210(idx) != 1 && !func_800177C4(idx)) {
        goto fail;
    }
    if (func_800178C4(idx, arg1, arg2)) {
        ret->unk2C = arg1;
        ret->unk32 = 1;
        return 1;
    }
fail:
    ret->unk32 = 0;
    ret->unk2C = arg1;
    return 0;
}
#endif

s32 func_800FCED0(s32 arg0, s32 arg1, s32 arg2) {
    Struct800FB5F8* p;

    p = func_800FB5F8(arg0);
    if (p != NULL) {
        if (func_80017108(p - D_801357D0) != arg0) {
            return 0;
        }
        return func_80017D74(p - D_801357D0, arg1, arg2);
    }
    return 0;
}

s32 func_800FCF50(s32 arg0) {
    s32 i;

    for (i = 0; i != 0x30; i++) {
        if (arg0 == D_80123DE0[i]) {
            return flag_getValue(i + 0x53E);
        }
    }
    return 1;
}
