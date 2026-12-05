#include "core2/1EA78C0.h"
#include "core2/1EB3750.h"
#include "core2/1E9A960.h"
#include "core2/1EABAC0.h"
#include "core2/1EC3810.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1EB45C0.h"
#include "core2/1ECE0B0.h"
#include "core2/1E691A0.h"
#include "core2/1E831D0.h"
#include "core2/1EAD6C0.h"
#include "core2/1EB2840.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC4CC0.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 pad17;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} Struct1EA78C0; /* size 0x20 */

typedef struct {
    /* 0x00 */ s16 unk0[4];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[7];
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
} Struct8012B160;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[0x12];
} Struct8011AA8E; /* size 0x14 */

typedef struct {
    /* 0x000 */ Struct1EA78C0 unk0[9];
    /* 0x120 */ u8 unk120;
    /* 0x121 */ u8 unk121;
} Struct8012B030Full;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
} Struct8011AA30; /* size 0x6 */

extern Struct8011AA30 D_8011AA30[];
extern Struct8011AA30 D_8011AA34[];

typedef struct {
    /* 0x00 */ s16 unk0[2];
    /* 0x04 */ u32 pad4_1 : 31;
    /* 0x04 */ u32 unk4_0 : 1;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 padB[8];
    /* 0x13 */ s8 unk13;
} LocalProp1EA78C0; /* size 0x14 */

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} Struct8011AA10;

extern Struct8011AA10 D_8011AA10[];

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
} Struct8011AA80; /* size 0x14 */

extern Struct8011AA80 D_8011AA80[];
extern u8 D_8012B020[];
extern Struct1EA78C0 D_8012B030[];
extern s16 D_8012B15E[];
extern Struct8012B160 D_8012B160;
extern s16 D_8012B162;
extern s16 D_8012B164;
extern s16 D_8012B166;
extern s16 D_8012B168;
extern s16 D_8012B16A;
extern u8 D_8012B16C;
extern f32 D_8012B170;
extern f32 D_8012B174;
extern f32 D_8012B178;
extern s32 D_8012B17C;
extern Struct8011AA8E D_8011AA8E[];

void func_800DAA8C(void*, s32, s32);
void func_8008FBC0(void);
Struct1EA78C0* func_800CE3E0(s32 arg0);
void func_800CE9E8(s32 arg0, s32 arg1);
s32 func_800CEB08(Struct1EA78C0* arg0, f32 arg1);
f32 func_800CEF00(s32 arg0);
void func_800CE3F4(Struct1EA78C0* arg0, s32 arg1);
void func_800CE438(Struct1EA78C0* arg0, s32 arg1);
void func_800CE49C(Struct1EA78C0* arg0, s32 arg1, s32 arg2);
void func_800CE980(s32 arg0, f32 arg1, s32 arg2);
s32 func_800CE59C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800CF01C(void);
void func_800CF190(void);
s32 func_800CF580(void);
s32 func_800A16A4(void);
void func_800CF160(f32 arg0, s32 arg1);
void func_800CF184(void);
void func_800FCD14(u32, s32);
extern s16 D_8011AA68[];
s32 func_800CE21C(s32 arg0);
s32 func_800CE1A8(s32* arg0, s32* arg1, s32 arg2);
s32 func_800DAB54(void*, s32);
s16** func_800BDD24(s32*);
s32 _gspropctrl_entrypoint_0(void*);
s32 _gspropctrl_entrypoint_1(void*, s32*);
void func_800D5318(void*, Unk80132ED0*);
void func_800CEC94(Struct1EA78C0* arg0, s32 arg1, s32 arg2);
void func_800DAB8C(void*, s32);
void func_800BE52C(s16**, s16**);
s32 func_800E9DD4(s16*);
void func_800DAAF8(void*, s32, s32);
s32 func_800F6604(s32);
void func_800CF734(s32 arg0, s32 arg1);
f32 func_800CEA60(s32 arg0);
s32 func_800CF6D0(void);
s32 func_800CF640(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CDFD0.s")
#else
// NONMATCHING: frame 0x70 vs 0x78 and local slots shifted (coords/coordsS swapped), register choice (t5/t6/t7), range tests scheduled in a different order; same loads, stores, constants and calls
void func_800CDFD0(Unk80132ED0* arg0)
{
    s32 coords[3];
    s32 propPos[3];
    s16 coordsS[3];
    s32 kind;
    s16** list;
    Prop* p;
    Prop* end;
    s32 r;

    kind = func_800CE21C(arg0->unk24_22);
    if (kind == -1) {
        return;
    }
    if (func_800DAB54(D_8012B020, kind) != 1) {
        return;
    }
    func_800EC370(arg0, coordsS);
    coords[0] = coordsS[0];
    coords[1] = coordsS[1];
    coords[2] = coordsS[2];
    list = func_800BDD24(coords);
    while (*list != NULL) {
        p = func_800E9D68(*list);
        end = p + func_800E9DD4(*list);
        while (p < end) {
            if (_gspropctrl_entrypoint_0(p) == kind) {
                r = _gspropctrl_entrypoint_1(p, propPos);
                if (propPos[1] - r < coords[1] && coords[1] < propPos[1] + r) {
                    if (((s8*)p)[0x13] < 0) {
                        if (func_800CE1A8(coords, propPos, r)) {
                            func_800D5318(p, arg0);
                        }
                    } else if (propPos[0] - r < coords[0] && coords[0] < propPos[0] + r
                            && propPos[2] - r < coords[2] && coords[2] < propPos[2] + r) {
                        func_800D5318(p, arg0);
                    }
                }
            }
            p++;
        }
        list++;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CE1A8.s")
#else
// NONMATCHING: float via .rodata instead of R_ label; sums kept in different regs, first test inverted (bgez vs bltz), tail branch shape
s32 func_800CE1A8(s32* arg0, s32* arg1, s32 arg2)
{
    s32 scaled;
    s32 dx;
    s32 dz;
    s32 sum;
    s32 diff;

    scaled = (s32)((f32)arg2 * 1.414213538f);
    dx = arg0[0] - arg1[0];
    dz = arg0[2] - arg1[2];
    sum = dx + scaled + dz;
    if (sum < 0) {
        return 0;
    }
    if (scaled * 2 < sum) {
        return 0;
    }
    diff = dx + scaled - dz;
    if (diff <= 0) {
        return 0;
    }
    return diff < scaled * 2;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CE21C.s")
#else
// NONMATCHING: original names each entry by its own symbol (D_8011AA12..1A) and re-loads the base; ours uses D_8011AA10+offset via one base register
s32 func_800CE21C(s32 arg0)
{
    Struct8011AA10* p;

    if (arg0 == D_8011AA10[0].unk0) {
        return D_8011AA10[0].unk2;
    }
    if (arg0 == D_8011AA10[1].unk0) {
        return D_8011AA10[1].unk2;
    }
    if (arg0 == D_8011AA10[2].unk0) {
        return D_8011AA10[2].unk2;
    }
    p = &D_8011AA10[3];
    if (arg0 == p[0].unk0) {
        return p[0].unk2;
    }
    if (arg0 == p[1].unk0) {
        return p[1].unk2;
    }
    if (arg0 == p[2].unk0) {
        return p[2].unk2;
    }
    if (arg0 == p[3].unk0) {
        return p[3].unk2;
    }
    return -1;
}
#endif

void func_800CE2DC(void)
{
    func_800DAA8C(D_8012B020, 7, 2);
}

void func_800CE308(void)
{
    s16* start;
    s16* end;
    LocalProp1EA78C0* q;
    LocalProp1EA78C0* qend;

    func_800DAB8C(D_8012B020, 0);
    func_800BE52C(&start, &end);
    for (; start < end; start += 4) {
        if (func_800E9DD4(start)) {
            q = (LocalProp1EA78C0*)func_800E9D68(start);
            qend = (LocalProp1EA78C0*)func_800E9D90(start);
            for (; q < qend; q++) {
                if (!q->unk4_0) {
                    func_800DAAF8(D_8012B020, q->unkA, 1);
                }
            }
        }
    }
}

Struct1EA78C0* func_800CE3E0(s32 arg0)
{
    return &D_8012B030[arg0];
}

void func_800CE3F4(Struct1EA78C0* arg0, s32 arg1)
{
    func_800D2498(D_8011AA30[arg1].unk0, arg0->unkA, 0);
}

void func_800CE438(Struct1EA78C0* arg0, s32 arg1)
{
    arg0->unk0 = ml_map_f(arg0->unkA, 0.0f, arg0->unk10, 0.0f, arg0->unkC);
    func_800CE3F4(arg0, arg1);
}

void func_800CE49C(Struct1EA78C0* arg0, s32 arg1, s32 arg2)
{
    arg0->unkA = ml_map_f(arg0->unk0, 0.0f, arg0->unkC, 1.0f, arg0->unk10 + 1.0f) - 0.0001f;
    if (arg2) {
        func_800CE3F4(arg0, arg1);
    }
}

void func_800CE524(void)
{
    s32 i;
    Struct1EA78C0* p;

    for (i = 0; i != 9; i++) {
        p = func_800CE3E0(i);
        p->unk8 = 0;
        p->unkA = p->unk8;
        p->unk0 = 0.0f;
        p->unk4 = 0.0f;
        p->unk16 = 0;
        p->unk15 = 0;
        p->unk14 = 0;
        p->unk12 = 0;
        p->unk13 = 0;
        p->unk18 = 0;
        p->unk1C = 0;
    }
}

s32 func_800CE59C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    u16 flags = D_8011AA34[arg0].unk0;

    if (arg1 && (flags & 4)) {
        return 0;
    }
    if (arg2 && (flags & 1)) {
        return 0;
    }
    if (arg3 && (flags & 2)) {
        return 0;
    }
    if (arg4 && (flags & 8)) {
        return 0;
    }
    return 1;
}

void func_800CE628(void)
{
    s32 idx;
    f32 delta;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 i;
    Struct1EA78C0* p;
    s32 ok;
    Struct8011AA30* t;
    s32 cb;
    s32 arg;

    if (func_800EA09C() != 2) {
        return;
    }
    idx = character_getActiveIndex();
    delta = func_800D9004();
    a = func_800DB9B0();
    b = func_800F6D24(idx);
    c = func_800F8004(idx);
    d = func_800F68B8(idx);
    for (i = 0, t = D_8011AA30; i != 9; i++, t++) {
        p = func_800CE3E0(i);
        ok = func_800CE59C(i, a, b, c, d);
        if (p->unk12 > 0 && !p->unk13 && !p->unk14 && ok) {
            p->unk4 = p->unk0;
            p->unk8 = p->unkA;
            p->unk0 -= delta;
            if (p->unk0 < 0.0f) {
                p->unk0 = 0.0f;
                if (p->unk18 != 0) {
                    cb = p->unk18;
                    arg = p->unk1C;
                    p->unk18 = 0;
                    p->unk1C = 0;
                    ((void (*)(s32, s32))cb)(i, arg);
                }
                p->unk12 = 0;
            }
            func_800CE49C(p, i, 1);
        }
        if (t->unk2) {
            func_800CEC94(p, i, ok);
        }
        p->unk14 = 0;
    }
}

void func_800CE7DC(void)
{
    if (((Struct8012B030Full*)D_8012B030)->unk120) {
        func_800C2FDC(((Struct8012B030Full*)D_8012B030)->unk120);
        ((Struct8012B030Full*)D_8012B030)->unk120 = 0;
    }
    if (((Struct8012B030Full*)D_8012B030)->unk121) {
        func_800FC74C(0x92);
        ((Struct8012B030Full*)D_8012B030)->unk121 = 0;
    }
}

void func_800CE83C(s32 arg0, s32 arg1)
{
    func_800CE3E0(arg0)->unk13 = arg1;
}

void func_800CE864(s32 arg0)
{
    func_800CE3E0(arg0)->unk14 = 1;
}

void func_800CE88C(s32 arg0, s32 arg1)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    if (arg1) {
        p->unk12++;
    } else if (p->unk12) {
        p->unk12--;
    }
}

void func_800CE8D8(s32 arg0, f32 arg1, s32 arg2)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    p->unk15 = 0;
    p->unk18 = 0;
    p->unk10 = p->unkA = p->unk8 = arg2;
    p->unk0 = p->unk4 = p->unkC = arg1;
}

void func_800CE928(s32 arg0, s32 arg1, s32 arg2)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    p->unk18 = arg1;
    p->unk1C = arg2;
}

s32 func_800CE95C(s32 arg0)
{
    return func_800CE3E0(arg0)->unk18;
}

void func_800CE980(s32 arg0, f32 arg1, s32 arg2)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    if (p->unkC < arg1) {
        p->unkC = arg1;
    }
    p->unk4 = arg1;
    p->unk0 = arg1;
    func_800CE49C(p, arg0, arg2 == 0);
}

void func_800CE9E8(s32 arg0, s32 arg1)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    if (p->unk10 < arg1) {
        p->unk10 = arg1;
    }
    p->unk8 = arg1;
    p->unkA = arg1;
    func_800CE438(p, arg0);
}

void func_800CEA38(s32 arg0, s32 arg1)
{
    func_800CE3E0(arg0)->unk15 = arg1;
}

f32 func_800CEA60(s32 arg0)
{
    return func_800CE3E0(arg0)->unk0;
}

s32 func_800CEA84(s32 arg0)
{
    return func_800CE3E0(arg0)->unkA;
}

s32 func_800CEAA8(s32 arg0)
{
    return func_800CE3E0(arg0)->unk12 > 0;
}

s32 func_800CEAD0(s32 arg0)
{
    return func_800CEA60(arg0) == 0.0f;
}

s32 func_800CEB08(Struct1EA78C0* arg0, f32 arg1)
{
    if (arg0->unk12 != 0 && arg1 <= arg0->unk4 && arg0->unk0 < arg1) {
        return 1;
    }
    return 0;
}

s32 func_800CEB54(s32 arg0, f32 arg1)
{
    return func_800CEB08(func_800CE3E0(arg0), arg1);
}

s32 func_800CEB80(s32 arg0, s32 arg1)
{
    Struct1EA78C0* p = func_800CE3E0(arg0);

    if (p->unk12 != 0 && arg1 < p->unk8 && arg1 >= p->unkA) {
        return 1;
    }
    return 0;
}

void func_800CEBD8(s32 arg0, s32 arg1)
{
    s32 idx = character_getActiveIndex();

    if (arg1 && func_800CE59C(arg0, func_800DB9B0(), func_800F6D24(idx), func_800F8004(idx), func_800F68B8(idx))) {
        func_800CE3F4(func_800CE3E0(arg0), arg0);
        return;
    }
    func_800D284C(D_8011AA30[arg0].unk0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CEC94.s")
#else
// NONMATCHING: boolean tree built with bnezl chains not slt/sltiu moves, float literal via .rodata not D_801259C4, div.s kept vs folded divide, 0xB8 vs 0xB0 frame; same calls in the same order
void func_800CEC94(Struct1EA78C0* arg0, s32 arg1, s32 arg2)
{
    Struct8012B030Full* g;
    s32 grow;
    s32 shrink;
    s32 growOn;
    s32 shrinkOn;
    u8 id;

    g = (Struct8012B030Full*)D_8012B030;
    grow = (arg0->unk0 > 1.0f) && (arg0->unk0 < 5.0f);
    shrink = (arg0->unk0 > 0.0f) && (arg0->unk0 < 1.0f);
    if (!((arg0->unk12 > 0) && (arg0->unk13 == 0) && (arg0->unk14 == 0)
        && (arg2 != 0) && (arg0->unk15 != 0))) {
        grow = 0;
        shrink = 0;
    }
    growOn = grow != 0;
    shrinkOn = shrink != 0;
    if (!growOn && !shrinkOn && arg0->unk16 == 0) {
        return;
    }
    if (growOn) {
        if (!g->unk121) {
            func_800FC6B0(0x92);
            g->unk121 = 1;
        }
        func_800FCD14(0x92, (s32)((arg0->unk0 - 1.0f) * 200000.0f / 4 + 200000.0f));
    } else if (g->unk121) {
        func_800FC74C(0x92);
        g->unk121 = 0;
    }
    if (shrinkOn) {
        if ((id = g->unk120) == 0) {
            id = g->unk120 = func_800C4350(0, 0, D_8011AA68);
        }
        func_800C3BDC(id);
    } else if (g->unk120) {
        func_800C2FDC(g->unk120);
        g->unk120 = 0;
    }
    arg0->unk16 = shrinkOn;
    if (growOn) {
        arg0->unk16 = growOn;
    }
}
#endif

f32 func_800CEF00(s32 arg0)
{
    return D_8011AA80[arg0].unk0 * func_800CF6D0();
}

f32 func_800CEF48(s32 arg0)
{
    return D_8011AA8E[arg0].unk0;
}

void func_800CEF6C(void)
{
    D_8012B170 = 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CEF7C.s")
#else
// NONMATCHING: original shares one lui for the four sh to D_8012B160..166 (and one for 16A/16C); ours emits one per store; bc1tl vs bc1t+nop; frame 0x20 vs 0x28
void func_800CEF7C(void)
{
    f32 f;

    f = func_800CEF00(0);
    func_800CE8D8(1, f, func_800CF6D0());
    if (D_8012B170 != 0.0f) {
        func_800CE980(1, D_8012B170, 1);
    }
    *(s16*)&D_8012B160 = 9;
    D_8012B162 = 9;
    D_8012B164 = 9;
    D_8012B166 = 9;
    D_8012B168 = 0;
    D_8012B16A = func_800CEA84(1);
    D_8012B16C = 0;
}
#endif

void func_800CF01C(void)
{
    s32 n;
    s32 v;
    f32 cur;
    f32 max;
    Struct8011AA80* e;
    f32 f;
    s32 x;
    s32 y;

    n = func_800CEAA8(1) + D_8012B168;
    cur = func_800CEA60(1);
    max = func_800CEF00(0);
    if (!func_800CF580()) {
        func_800CE864(1);
        return;
    }
    if (n == 0 && cur < max) {
        cur += time_getDelta();
        if (max < cur) {
            cur = max;
        }
        func_800CE980(1, cur, 0);
    }
    v = func_800CEA84(1);
    if (v != D_8012B16A) {
        e = &D_8011AA80[func_800CF640()];
        f = e->unk8;
        x = e->unk4;
        y = e->unk6;
        if (f >= 0.0f) {
            func_800C3FF0(x, f, y);
        } else {
            func_800FC63C(x, y);
        }
        D_8012B16A = v;
    }
}

void func_800CF160(f32 arg0, s32 arg1)
{
    D_8012B160.unkC = 1;
    D_8012B160.unk14 = arg0;
    D_8012B160.unk1C = arg1;
    D_8012B160.unk18 = 0.0f;
}

void func_800CF184(void)
{
    D_8012B16C = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CF190.s")
#else
// NONMATCHING: D_8012B178 loaded via a v1 base (lui+addiu) instead of the at hi/lo pair; comparison inverted (c.lt vs c.le) and bc1tl vs bc1fl
void func_800CF190(void)
{
    if (func_800CF67C() != 0.0f) {
        func_800CF184();
        return;
    }
    if (!func_800CF580()) {
        return;
    }
    func_800CF7F4(1);
    func_8008FBE0(1);
    timer_reachedZero(&D_8012B178);
    if (D_8012B178 > 0.0f) {
        return;
    }
    D_8012B178 = D_8012B174;
    func_8008FBC0();
    if (activePlayer_getCurrentHealth() != 0) {
        return;
    }
    func_800F7B9C(character_getActiveIndex(), D_8012B17C);
    func_800CF184();
}
#endif

void func_800CF264(void)
{
    if (func_800EA09C() == 2) {
        func_800CF01C();
        if (D_8012B16C) {
            func_800CF190();
        }
    }
}

void func_800CF2B0(void)
{
    D_8012B170 = func_800CEA60(1);
}

void func_800CF2D4(s32 arg0)
{
    s32 n;
    f32 a;
    f32 b;

    if (cheat_isActive(9)) {
        return;
    }
    n = func_800CEAA8(1);
    D_8012B160.unk0[n] = arg0;
    a = func_800CF67C();
    b = func_800CEF00(arg0);
    func_800CE8D8(1, b, func_800CF6D0());
    func_800CE980(1, a * b, 0);
    func_800CE928(1, (s32)func_800CF734, 0);
    func_800CE88C(1, 1);
    if (func_800F6604(character_getActiveIndex())) {
        if (func_800CEF48(arg0) == 0.0f) {
            func_800F7B9C(character_getActiveIndex(), 0x57);
        }
    } else {
        if (func_800CEF48(arg0) != 0.0f) {
            func_800F7B9C(character_getActiveIndex(), 0x56);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA78C0/func_800CF40C.s")
#else
// NONMATCHING: frame 0x28 vs 0x20 (temp at sp+0x24, not fused into f2); float register allocation/scheduling differ; same ops
void func_800CF40C(s32 arg0)
{
    f32 cur;
    f32 rate;
    f32 max;
    f32 next;

    cur = func_800CEA60(1);
    max = func_800CEF00(func_800CF640());
    rate = func_800CF6D0();
    next = cur + (f32)arg0 * max / rate;
    if (max < next) {
        next = max;
    }
    func_800CE980(1, next, 0);
}
#endif

void func_800CF494(void)
{
    s32 n;
    f32 a;
    f32 b;

    if (cheat_isActive(9)) {
        return;
    }
    n = func_800CEAA8(1);
    if (D_8012B160.unk8 != 0) {
        D_8012B160.unk8--;
        return;
    }
    if (n > 0) {
        D_8012B160.unk0[n] = 9;
        a = func_800CF67C();
        func_800CE88C(1, 0);
        b = func_800CEF00(func_800CF640());
        func_800CE8D8(1, b, func_800CF6D0());
        func_800CE980(1, a * b, 0);
        if (func_800F6604(character_getActiveIndex())) {
            func_800F7B9C(character_getActiveIndex(), 0x57);
        }
    }
}

s32 func_800CF580(void)
{
    s32 idx;

    if (func_800A9C98()) {
        return 0;
    }
    if (cheat_isActive(9)) {
        return 0;
    }
    idx = character_getActiveIndex();
    if (!character_existsAtIndex(idx)) {
        return 0;
    }
    if (func_800F6D24(idx)) {
        return 0;
    }
    if (character_includedInTransformMask(idx, 0x1A000)) {
        return 0;
    }
    if (bs_getSplitStatus() == 3) {
        return 0;
    }
    return 1;
}

s32 func_800CF640(void)
{
    s32 idx;
    s32 ret;

    idx = func_800CEAA8(1);
    if (idx) {
        ret = D_8012B15E[idx];
    } else {
        ret = 0;
    }
    return ret;
}

f32 func_800CF67C(void)
{
    return func_800CEA60(1) / func_800CEF00(func_800CF640());
}

void func_800CF6B0()
{
    func_800CEA84(0x1);
}

s32 func_800CF6D0(void)
{
    s32 ret;

    if (flag_getValue(0x1BF)) {
        ret = 10;
    } else {
        ret = 6;
    }
    return ret;
}

void func_800CF700(void)
{
    flag_setValueTrue(0x1BF);
    func_800CE9E8(1, func_800CF6D0());
}

void func_800CF734(s32 arg0, s32 arg1)
{
    s32 idx;
    s32 n;
    s32 i;

    idx = func_800CF640();
    if (D_8011AA80[idx].unk10 > 0.0f) {
        func_800CF160(D_8011AA80[idx].unk10, D_8011AA80[idx].unkC);
    }
    n = func_800CEAA8(1);
    for (i = 0; i < n; i++) {
        func_800CF494();
    }
    D_8012B168 = n;
    func_800CE928(1, (s32)func_800CF734, 0);
}

void func_800CF7F4(u32 a0)
{
    if ((func_800CF580() && !func_800A16A4()) || !a0) {
        func_800CEBD8(1, a0);
    }
}

void func_800CF840(s32 arg0)
{
    func_800CE83C(1, arg0);
}
