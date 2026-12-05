#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct274Inner;

struct Struct274Outer {
    Struct274Inner *unk0;
};

typedef struct {
    union {
        s32 w;
        s16 h;
        u8 b;
        struct Struct274Outer *p;
    } unk0;
    u8 pad4[0x270];
} Struct274;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    u8 unk8[0x1D8];
    u8 unk1E0[0x18];
    s32 unk1F8;
    u8 pad1FC[0x10];
    s32 unk20C;
    u8 pad210[0x28];
    s32 unk238;
    u8 pad23C[0x30];
    s16 unk26C;
    s16 unk26E;
    u8 pad270[4];
} Struct274b;

extern u16 D_8007AE78;
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9[3];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Struct8007AE58;

extern Struct8007AE58 D_8007AE58;

void func_80016DF8(s32);
void func_80016ED0(u8, s32);
void func_80017330(u8);
void func_8001713C(u8, s32);
void func_800E96B0(s32);
void func_800E9574(void);
s32 func_800D738C(s32);
s32 func_80012EDC(void);
void func_80022084(void *, s32);
void func_800221B0(void *, void *);
void func_80017244(void);
void func_80024EE0(void *, void *);
void func_80025E80(void *, void *);
void func_80017850(s32);
s32 func_800FCDB4(s32);
void func_800178C4(s32, s32, f32);
void func_80024E90(void *);
void func_80025F20(void *);
void func_80025ED0(void *, s32);
void func_800D721C(s32, s32);
void func_800D70F8(s32, s32);
void func_800D6CEC(s32);
s32 func_80017778(s32);
s32 func_80017D74(s32, s32, f32);
void func_80025FE0(void *, s32, s32);
void func_80025668(void *);
s32 func_800D73CC(s32);
void func_800D5B24(void);
void *asset_load(s32 a0);
void func_800D70D0(s32);
void func_800D71F4(s32);

extern u16 D_8003F600[];
extern Struct274b D_80079FA0[];
extern u8 D_80079FA2;
extern Struct274 D_8007A198[];
extern Struct274 D_8007A1AC[];
extern Struct274 D_8007A1B0[];
extern Struct274 D_8007A20C[];
extern Struct274 D_8007A180[];
extern Struct274 D_8007B038;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016C00.s")
#else
// NONMATCHING: -O0 original (args/locals spilled, unfilled slots, beql loop); local i in s0 where orig has s1 (swap
// s0/s1/s2), the scan loop's condition built as a separate slti->beqz instead of beql, and the slot-2..5 clears run
// q[1]..q[3],q[0] where the original interleaves the schedule differently (same stores, same offsets)
void func_80016C00(void) {
    Struct274 *p;
    Struct274b *q;
    s32 i;

    func_800E9574();
    i = 0x1ED7;
    if (func_800D738C(i) == 4) {
        i--;
        while (i >= 0x1DDE && func_800D738C(i) == 4) {
            i--;
        }
    }
    D_8007AE78 = i - 0x1DDC;
    D_8007AE58.unk0 = 0x18;
    D_8007AE58.unk4 = 0x78;
    D_8007AE58.unk8 = 0x20;
    D_8007AE58.unkC = func_80012EDC();
    D_8007AE58.unk10 = 0;
    D_8007AE58.unk14 = 0;
    D_8007AE58.unk18 = 0;
    func_80022084(&D_8007AE58, 0x30);
    p = &D_8007A180;
    do {
        func_800221B0(p, &D_8007AE58);
        p++;
    } while (p < &D_8007B038);
    D_80079FA0[0].unk2 = 0;
    D_80079FA0[0].unk3 = 0;
    D_80079FA0[0].unk26E = 0;
    D_80079FA0[0].unk4 = 0;
    D_80079FA0[0].unk5 = 0;
    D_80079FA0[1].unk2 = 0;
    D_80079FA0[1].unk3 = 0;
    D_80079FA0[1].unk26E = 0;
    D_80079FA0[1].unk4 = 0;
    D_80079FA0[1].unk5 = 0;
    q = &D_80079FA0[2];
    q[1].unk2 = 0;
    q[1].unk3 = 0;
    q[1].unk26E = 0;
    q[1].unk4 = 0;
    q[1].unk5 = 0;
    q[2].unk2 = 0;
    q[2].unk3 = 0;
    q[2].unk26E = 0;
    q[2].unk4 = 0;
    q[2].unk5 = 0;
    q[3].unk2 = 0;
    q[3].unk3 = 0;
    q[3].unk26E = 0;
    q[3].unk4 = 0;
    q[3].unk5 = 0;
    q->unk2 = 0;
    q->unk3 = 0;
    q->unk26E = 0;
    q->unk4 = 0;
    q->unk5 = 0;
    func_80017244();
}
#endif

void func_80016DA0(s32 arg0, s32 arg1) {
    s32 id = arg0 + 0x1DDD;

    if (!func_800D73CC(id)) {
        if (arg1) {
            func_800D5B24();
        }
        asset_load(id);
        func_800D70D0(1);
        func_800D71F4(1);
    }
}

void func_80016DF8(s32 arg0) {
    s32 i;

    if (func_800D73CC(arg0 + 0x1DDD)) {
        for (i = 0; i < 6; i++) {
            if (arg0 == D_80079FA0[i].unk26C) {
                return;
            }
        }
        func_800D721C(arg0 + 0x1DDD, 0);
        func_800D70F8(arg0 + 0x1DDD, 0);
        func_800D6CEC(arg0 + 0x1DDD);
    }
}

void func_80016E7C(void) {
    s32 i;

    for (i = 0; i < D_8007AE78; i++) {
        func_80016DF8(i);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80016ED0.s")
#else
// NONMATCHING: -O0 original (frame 0x40, every argument/local spilled and reloaded, no delay slots filled, dead
// osGetTime result stored at 0x38/0x3C(sp), `nop` after jr ra); registers/frame 0x28 vs 0x40 differ, all calls in
// the original's order and every store present
void func_80016ED0(u8 arg0, s32 arg1) {
    Struct274b *p = &D_80079FA0[arg0];
    s32 idx = arg0;
    s32 loaded;

    if (arg1 == -1) {
        if (p->unk26C != arg1) {
            func_80024E90(p->unk1E0);
        }
        p->unk26C = arg1;
    } else {
        if (p->unk26C != -1) {
            func_80016ED0(idx, -1);
        }
        osGetTime();
        while (p->unk20C) {
            osGetTime();
        }
        p->unk2 = 0;
        p->unk3 = 0;
        p->unk26C = arg1;
        p->unk5 = 0;
        func_80016DA0(p->unk26C, 1);
        loaded = asset_load(p->unk26C + 0x1DDD);
        func_80024EE0(p->unk8, loaded);
        func_80025E80(p->unk1E0, p->unk8);
        func_80017850(idx);
        if (p->unk26C != -1) {
            func_800178C4(idx, func_800FCDB4(p->unk26C), 0);
        }
        func_80017D74(idx, -1, 0);
        func_80025ED0(p->unk1E0, p->unk0);
        func_80025F20(p->unk1E0);
        p->unk4 = 2;
    }
}
#endif

u32 func_80017070(u8 arg0) {
    struct Struct274Outer *p = D_8007A198[arg0].unk0.p;
    s32 n;

    if (p == NULL) {
        return -1;
    }
    n = 0x20 - p->unk0->unk4;
    return ((u32)-1 << n) >> n;
}

s32 func_800170D4(u8 arg0) {
    return D_8007A1B0[arg0].unk0.w;
}

s32 func_80017108(u8 arg0) {
    return D_8007A20C[arg0].unk0.h;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_8001713C.s")
#else
// NONMATCHING: frame 0x28 vs 0x30, extra saved s1 (orig keeps the pointer in s0 only), spills 8 bytes lower and no dead store of the osGetTime result; the -1 test branches the opposite way
void func_8001713C(u8 arg0, s32 arg1) {
    Struct274b *p = &D_80079FA0[arg0];
    s32 cur = p->unk26C;

    if (arg1 == cur || cur != -1) {
        func_80016ED0(arg0, arg1);
    } else {
        func_80016ED0(arg0, -1);
        osGetTime();
        while (p->unk20C) {
            osGetTime();
        }
        p->unk1F8 = 0;
        func_80016DF8(cur);
        func_80016ED0(arg0, arg1);
    }
}
#endif

s32 func_80017210(u8 arg0) {
    return D_8007A1AC[arg0].unk0.w;
}

void func_80017244(void) {
    s32 i;
    s32 cnt;
    volatile OSTime t;

    for (i = 0; i < 6; i++) {
        func_80016ED0(i, -1);
    }
    t = osGetTime();
    do {
        cnt = 0;
        for (i = 0; i < 6; i++) {
            if (func_80017210(i)) {
                cnt++;
            }
        }
        osGetTime();
    } while (cnt != 0);
}

void func_800172D4(u8 arg0, s32 arg1) {
    Struct274b *p = &D_80079FA0[arg0];

    p->unk26E = arg1;
    p->unk2 = 1;
    p->unk5 = 1;
    p->unk3 = 0;
    p->unk0 = D_8003F600[arg1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017330.s")
#else
// NONMATCHING: base pointer lands in v0 (orig v1), so `li a0,1` fills the first delay slot where the orig has `move v0,a1`
void func_80017330(u8 arg0) {
    Struct274b *p = &D_80079FA0[arg0];
    s16 f = p->unk26C;

    if (f == 0x10 || f == 0x18) {
        p->unk2 = 1;
        p->unk3 = 0;
        p->unk26E = f;
    } else {
        p->unk26E = -1;
        p->unk3 = 1;
        p->unk2 = 1;
        p->unk5 = 1;
        p->unk0 = 0;
    }
}
#endif

void func_800173B0(u8 arg0, s16 arg1) {
    Struct274b *p = &D_80079FA0[arg0];

    p->unk3 = 1;
    p->unk2 = 1;
    p->unk5 = 1;
    p->unk0 = arg1;
    p->unk26E = p->unk26C;
}

void func_80017404(u8 arg0, s16 arg1) {
    D_80079FA0[arg0].unk0 = arg1;
    func_80025ED0(D_80079FA0[arg0].unk1E0, arg1);
    if (D_80079FA0[arg0].unk3 && arg1) {
        func_800173B0(arg0, arg1);
    } else if (!D_80079FA0[arg0].unk3 && !arg1 && !func_80017778(arg0)) {
        func_80017330(arg0);
    }
}

void func_800174C0(u8 arg0, s32 arg1) {
    if (!func_80017778(arg0)) {
        if (D_80079FA0[arg0].unk2 == 0) {
            func_80017D74(arg0, arg1, 0);
        }
    }
}

void func_80017534(u8 arg0, s32 arg1, s32 arg2) {
    if (!func_80017778(arg0)) {
        func_80025FE0(D_80079FA0[arg0].unk1E0, arg1, arg2);
    }
}

void func_800175A0(u8 arg0) {
    func_80025668(D_80079FA0[arg0].unk8);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800175F0.s")
#else
// NONMATCHING: identical instruction for instruction except the final decrement's scratch register
// (original addiu t6,v0,-1, ours addiu t5,v0,-1)
void func_800175F0(void) {
    Struct274b *p;
    s32 i;
    u8 idx;

    func_800E96B0(0);
    p = D_80079FA0;
    for (i = 0; i < 6; i++, p++) {
        switch (p->unk20C) {
        case 1:
            if (p->unk2 != 0 && p->unk5 == 0 && p->unk4 == 0) {
                func_80024E90(p->unk1E0);
                if (p->unk3 != 0) {
                    p->unk2 = 0;
                }
            } else {
                p->unk5 = 0;
            }
            if (p->unk4 > 0) {
                p->unk4--;
            }
            break;
        case 0:
            if (p->unk2 != 0 && p->unk4 == 0 && p->unk238 == 0) {
                idx = i;
                if (p->unk3 != 0) {
                    func_80025F20(p->unk1E0);
                    p->unk4 = 2;
                } else {
                    func_8001713C(idx, p->unk26E);
                }
                p->unk3 = 0;
                p->unk2 = 0;
                p->unk5 = 0;
                func_80017404(idx, p->unk0);
            }
            if (p->unk4 > 0) {
                p->unk4--;
            }
            break;
        case 2:
            break;
        }
    }
}
#endif

s32 func_80017764(s32 arg0) {
    return D_8003F600[arg0];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_80017778.s")
#else
// NONMATCHING: base pointer/field in v0/v1 swapped, so a trailing `move v0,v1` is added
s32 func_80017778(s32 arg0) {
    Struct274b *p = &D_80079FA0[arg0];
    s32 ret;

    ret = p->unk20C == 0;
    if (ret) {
        ret = p->unk3 == 0;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2E730/func_800177C4.s")
#else
// NONMATCHING: base pointer/field in v0/v1 swapped, so a trailing `move v0,v1` is added
s32 func_800177C4(s32 arg0) {
    Struct274b *p = &D_80079FA0[arg0];
    s32 ret;

    ret = p->unk20C == 0;
    if (ret) {
        ret = p->unk3 != 0;
    }
    return ret;
}
#endif

void *func_80017810(s32 arg0) {
    return D_80079FA0[arg0].unk1E0;
}

void func_80017840(void) {
}
