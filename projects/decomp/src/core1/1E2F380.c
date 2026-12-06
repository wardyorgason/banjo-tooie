#include "core1/1E2F380.h"

extern u8 D_8007AEE8[];
extern s32 D_8007AEA0[];
extern s32 D_8007AEB8[];

void* func_80017810(s32);
s32 func_80017778(s32);
s32 func_800260B0();
void func_80026330(void*, s32, s32*);
void func_80017EC0(s32);

void func_80017850(s32 arg0) {
    D_8007AEE8[arg0] = 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017864.s")
#else
// NONMATCHING: v0/v1 swapped in the fill loop; the two peeled stores of the 6-byte loop get one lui each (original shares one lui at) and are scheduled in the other order
extern u8 D_8007AE80[];

void func_80017864(void) {
    u8 *p;
    s32 i;

    p = D_8007AE80;
    do {
        *p = 0xFF;
        p++;
    } while (p < (u8 *)D_8007AEA0);
    for (i = 0; i < 6; i++) {
        D_8007AEE8[i] = 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800178C4.s")
#else
// NONMATCHING: stack frame is 0x28 bytes smaller, register numbering and one fmul/and operand order differ
extern u8 D_8007AE80[];
extern s32 D_8007AED0[];
extern f32 D_80041720;
void func_800262DC(void*, s32, s32);
void func_80026238(void*, s32, u8, s32);

typedef struct {
    u32 unk0;
    u32 unk4;
} MotorSub800178C4;

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
    u8 pad0C[0x2C];
} MotorElem800178C4;

typedef struct {
    u8 pad0[0x18];
    MotorSub800178C4** unk18;
    u8 pad1C[0x44];
    MotorElem800178C4* unk60;
} MotorObj800178C4;

s32 func_800178C4(s32 arg0, s32 arg1, f32 arg2)
{
    MotorObj800178C4* p;
    s32 i;
    u32 r;

    p = func_80017810(arg0);
    if (p == NULL) {
        return 0;
    }
    if (p->unk18 != NULL) {
        r = func_800260B0(p);
        if ((u32)(arg2 * D_80041720 * (f32)(*p->unk18)->unk0 / (f32)r) == 0) {
            for (i = 0; i < (*p->unk18)->unk4; i++) {
                if (D_8007AEE8[arg0] != 0 || (arg1 & (1 << i)) != (D_8007AED0[arg0] & (1 << i))) {
                    if (arg1 & (1 << i)) {
                        func_800262DC(p, i, D_8007AE80[i]);
                    } else {
                        func_800262DC(p, i, 0);
                    }
                }
            }
        } else {
            for (i = 0; i < (*p->unk18)->unk4; i++) {
                if (D_8007AEE8[arg0] != 0 || (arg1 & (1 << i)) != (D_8007AED0[arg0] & (1 << i))) {
                    p->unk60[i].unkB = (u32)(arg2 * 10.0f);
                    func_80026238(p, i, (arg1 & (1 << i)) ? D_8007AE80[i] : 0, 0);
                }
            }
        }
        D_8007AED0[arg0] = arg1;
        for (i = 0; i < (*p->unk18)->unk4; i++) {
            D_8007AE80[i] = 0xFF;
        }
        return 1;
    }
    for (i = 0; i < 0x20; i++) {
        if (D_8007AEE8[arg0] != 0 || (arg1 & (1 << i)) != (D_8007AED0[arg0] & (1 << i))) {
            if (arg1 & (1 << i)) {
                func_800262DC(p, i, D_8007AE80[i]);
            } else {
                func_800262DC(p, i, 0);
            }
        }
    }
    D_8007AED0[arg0] = arg1;
    for (i = 0; i < 0x20; i++) {
        D_8007AE80[i] = 0xFF;
    }
    return 0;
}
#endif

extern u8 D_8007AEE8[];
extern s32 D_8007AEA0[];
extern s32 D_8007AEB8[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017D74.s")
#else
// NONMATCHING: the -1 constant lands in $a1 (forcing an extra move a1,s0) where the original uses $v0; spills 4 bytes low
s32 func_80017D74(s32 arg0, s32 arg1, f32 arg2) {
    void* p;
    s32* state;
    s32 r;
    s32 d;

    p = func_80017810(arg0);
    if (((s32*)p)[6] != 0) {
        if (arg1 == -1) {
            D_8007AEA0[arg0] = -1;
            D_8007AEB8[arg0] = 0;
            return 1;
        }
        state = &D_8007AEA0[arg0];
        if (arg1 != *state) {
            r = func_800260B0(p, arg1, state);
            if (arg2 == 0.0f) {
                func_80026330(p, arg1, state);
                *state = arg1;
                return 1;
            }
            if (r < arg1) {
                d = arg1 - r;
            } else {
                d = r - arg1;
            }
            *state = arg1;
            D_8007AEB8[arg0] = (s32)((f32)d / (arg2 * 30.0f));
        }
        return 1;
    }
    D_8007AEA0[arg0] = -1;
    D_8007AEB8[arg0] = 0;
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80017EC0.s")
#else
// NONMATCHING: register allocation, stack slots (frame 0x38 vs 0x28) and branch-likely only
void func_80017EC0(s32 arg0)
{
    void* sp24;
    s32* state;
    s32 res;
    s32 val;
    s32 limit;
    s32 x;

    sp24 = func_80017810(arg0);
    if (sp24 != NULL && ((s32*)sp24)[6] != 0) {
        state = &D_8007AEB8[arg0];
        if (*state != 0 && func_80017778(arg0) == 0) {
            val = func_800260B0(sp24, arg0 * 4, state);
            limit = D_8007AEA0[arg0];
            if (val == limit) {
                *state = 0;
                return;
            }
            res = *state;
            x = res + val;
            if (x < limit) {
                if (limit < x) {
                    res = limit;
                } else {
                    res = x;
                }
            } else {
                x = val - res;
                res = limit;
                if (limit < x) {
                    if (x < limit) {
                        res = limit;
                    } else {
                        res = x;
                    }
                } else {
                    *state = 0;
                }
            }
            func_80026330(sp24, res, state);
        }
    }
}
#endif

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ OSPfs unk1C;
} MotorEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 pad4[0x8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ u8 pad14[0x70];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 pad88[0x8];
    /* 0x90 */ f32 unk90;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ u8 pad98[0x70];
} MotorPair;

extern MotorEntry D_8007B2D0[];
extern OSPfs D_8007B2EC[];
extern s32 D_8007B4E0;
extern f32 D_80041730;
extern OSMesgQueue* D_8007AF0C;
extern OSMesgQueue D_8007AEF0;
extern OSMesg D_8007AF08;
extern OSThread D_8007AF10;
extern __OSThreadOddFpStorage D_8007B0C0;
void func_800C9EAC(f32, u32*, s32, s32, s32, s32);
OSMesgQueue* func_80016928(void);
void func_8001DCB0(OSThread*, __OSThreadOddFpStorage*, s32, void (*)(void*), void*, void*, s32);
void func_80014F64(OSMesgQueue*, OSMesg);
void func_8001817C(void*);
void func_80016934(s32);
u8 func_80016800(s32);
void func_800187B4(s32, f32, f32, f32);
f32 time_getDelta(void);

void func_80017FC0(s32 arg0)
{
    MotorEntry* e;

    e = &D_8007B2D0[arg0];
    if (e->unk4 != 0) {
        func_80016934(4);
        e->unk4 = (u32)__osMotorAccess(&e->unk1C, 1) < 1;
        func_80016934(0);
    }
}

void func_80018028(s32 arg0)
{
    MotorEntry* e;

    e = &D_8007B2D0[arg0];
    if (e->unk4 != 0) {
        func_80016934(4);
        e->unk4 = (u32)__osMotorAccess(&e->unk1C, 0) < 1;
        func_80016934(0);
    }
}

void func_80018090(s32 arg0)
{
    MotorEntry* e;

    e = &D_8007B2D0[arg0];
    if (e->unk4 == 0) {
        func_80016934(4);
        e->unk4 = (u32)osMotorInit(D_8007AF0C, &e->unk1C, arg0) < 1;
        func_80016934(0);
    }
}

void func_80018108(s32 arg0)
{
    MotorEntry* e;

    if (func_80016800(arg0) == 0) {
        return;
    }
    func_80016934(4);
    e = &D_8007B2D0[arg0];
    e->unk0 = (u32)osMotorInit(D_8007AF0C, &e->unk1C, arg0) < 1;
    func_80016934(0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_8001817C.s")
#else
// NONMATCHING: address registers hoisted (pointer walk), 1.0f constant loaded once, c.eq operand order
void func_80018108(s32);
void func_80018028(s32);
void func_80018090(s32);
s32 func_800A9CAC(void);
f32 ml_map_f(f32, f32, f32, f32, f32);

void func_8001817C(void* arg0)
{
    s32 i;
    s32 old;
    s32 v;
    f32 m;
    MotorEntry* e;

    while (1) {
        osRecvMesg(&D_8007AEF0, NULL, 1);
        D_8007B4E0++;
        if ((D_8007B4E0 & 0xF) == 0) {
            func_80018108((D_8007B4E0 >> 4) & 3);
        }
        for (i = 0, e = D_8007B2D0; i < 4; i++, e++) {
            if (e->unk0 != 0) {
                if (e->unk4 == 0 && (D_8007B4E0 % 60) == 0) {
                    func_80018090(i);
                }
                old = e->unk8;
                if (e->unk10 == e->unkC) {
                    e->unk8 = 0;
                } else {
                    m = ml_map_f(e->unk10, 0.0f, e->unkC, e->unk14, e->unk18);
                    v = (s32)((1.0f - m) * 8.0f + 1.0f);
                    if (v < 2) {
                        e->unk8 = (v != 0) || (m > 0.0f);
                    } else {
                        e->unk8 = (D_8007B4E0 % v) == 0;
                    }
                }
                if (old != e->unk8 && func_800A9CAC() == 0) {
                    if (e->unk8 != 0) {
                        func_80017FC0(i);
                    } else {
                        func_80018028(i);
                    }
                }
            }
        }
    }
}
#endif

void func_800183D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_800187B4(arg0, (f32)arg1 / 524288.0f, (f32)arg2 / 524288.0f, (f32)arg3 / 524288.0f);
}

void func_80018444(void)
{
    f32 dt;
    s32 i;

    dt = time_getDelta();
    for (i = 0; i < 4; i++) {
        if (D_8007B2D0[i].unk0 != 0) {
            if (D_8007B2D0[i].unkC < D_8007B2D0[i].unk10 + dt) {
                D_8007B2D0[i].unk10 = D_8007B2D0[i].unkC;
            } else {
                D_8007B2D0[i].unk10 += dt;
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800184E8.s")
#else
// NONMATCHING: only the D_8007B2D0 / D_8007B2EC base registers are swapped ($s1/$s2)
void func_800184E8(void) {
    s32 i;
    s32 r;

    func_80016934(4);
    D_8007AF0C = func_80016928();
    for (i = 0; i < 4; i++) {
        r = osPfsInit(D_8007AF0C, &D_8007B2D0[i].unk1C, i);
        if (r == 0xA || r == 0xB) {
            r = osMotorInit(D_8007AF0C, &D_8007B2D0[i].unk1C, i);
        }
        D_8007B2D0[i].unk0 = (u32)r < 1;
        D_8007B2D0[i].unk4 = (u32)r < 1;
    }
    func_80016934(0);
    osCreateMesgQueue(&D_8007AEF0, &D_8007AF08, 1);
    func_8001DCB0(&D_8007AF10, &D_8007B0C0, 8, func_8001817C, 0, D_8007B2D0, 0x19);
    osStartThread(&D_8007AF10);
    func_80014F64(&D_8007AEF0, 0);
}
#endif

void func_8001862C(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018634.s")
#else
// NONMATCHING: register allocation (s1/s2 swap) and instruction order only
void func_80018634(void)
{
    s32 i;
    MotorEntry* e;
    s32 j;
    s32 r;

    for (i = 0; i < 4; i++) {
        e = &D_8007B2D0[i];
        if (e->unk4 != 0) {
            j = 0;
            func_80016934(4);
            e->unk4 = (u32)osMotorInit(D_8007AF0C, &e->unk1C, i) < 1;
            if (e->unk4 != 0) {
                do {
                    r = (u32)__osMotorAccess(&e->unk1C, 0) < 1;
                    e->unk4 = r;
                    j++;
                } while (j < 3 && r != 0);
            }
            func_80016934(0);
        }
    }
}
#endif

void func_80018704(s32, f32, f32, f32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018704.s")
#else
// NONMATCHING: same instructions; IDO hoists the e->unkC store into the branch delay slots and orders the loads/stores differently
void func_80018704(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    MotorEntry* e;
    f32 zero;

    e = &D_8007B2D0[arg0];
    zero = 0.0f;
    if (arg3 != zero) {
        if (e->unk0 != 0) {
            if (arg4 == 0 && e->unkC - e->unk10 > D_80041730
                    && arg1 + arg2 < e->unk14 + e->unk18) {
                return;
            }
            e->unkC = arg3;
            e->unk14 = arg1;
            e->unk10 = zero;
            e->unk18 = arg2;
        }
    }
}
#endif

void func_800187B4(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(arg0, arg1, arg2, arg3, 0);
}

void func_800187E8(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(arg0, arg1, arg2, arg3, 1);
}

void func_80018820(s32 arg0, f32 arg1, f32 arg2) {
    func_800187B4(arg0, arg1, arg1, arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_80018854.s")
#else
// NONMATCHING: frame 0x48 vs 0x40 (two locals spilled 4 bytes higher), everything else identical
void func_80018854(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    s32 a;
    s32 b;

    if (D_8007B2D0[arg0].unk0 == 0) {
        return;
    }
    a = (s32)(arg1 * 524288.0f);
    func_800C9EAC(0.0f, (u32*)func_800183D4, arg0, 0, a, (s32)(arg3 * 524288.0f));
    b = (s32)(arg2 * 524288.0f);
    func_800C9EAC(arg3, (u32*)func_800183D4, arg0, a, b, (s32)(arg4 * 524288.0f));
    func_800C9EAC(arg3 + arg4, (u32*)func_800183D4, arg0, b, b, (s32)(arg5 * 524288.0f));
    func_800C9EAC(arg3 + arg4 + arg5, (u32*)func_800183D4, arg0, b, 0, (s32)(arg6 * 524288.0f));
}
#endif

typedef struct {
    f32 x;
    f32 y;
} MotorSeg;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2F380/func_800189A8.s")
#else
// NONMATCHING: register allocation (s0-s4) and loop test slt+bnez vs bne i,n
void func_800189A8(s32 arg0, MotorSeg* arg1, s16 arg2, f32 arg3, f32 arg4) {
    s32 n;
    s32 i;

    if (D_8007B2D0[arg0].unk0 == 0) {
        return;
    }
    n = arg2 - 1;
    for (i = 0; i < n; i++) {
        f32 x0;
        f32 y0;
        f32 x1;
        f32 y1;

        x0 = arg1->x * arg3;
        x1 = arg1[1].x * arg3;
        y0 = arg1->y * arg4;
        y1 = arg1[1].y * arg4;
        func_800C9EAC(x0, (u32*)func_800183D4, arg0, (s32)(y0 * 524288.0f),
                      (s32)(y1 * 524288.0f), (s32)((x1 - x0) * 524288.0f));
        arg1++;
    }
}
#endif
