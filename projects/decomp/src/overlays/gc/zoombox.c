#define _fxdialog_entrypoint_4 _fxdialog_entrypoint_4_header_proto
#include "gc/zoombox.h"
#undef _fxdialog_entrypoint_4

void _fxdialog_entrypoint_4(GraphicsBuffers*, s32, s32, f32, f32, s32, s32);

void func_80800228_gczoombox(ZoomboxStruct*);
void func_80802BF4_gczoombox(ZoomboxStruct*);
void func_80802C80_gczoombox(ZoomboxStruct*, s32);
void _gczoomboxdata_entrypoint_2(s32, void*, void*);
s32 _gczoomboxdata_entrypoint_3(s32);
void _gczoomboxdata_entrypoint_4(s32, s32, s16*, s16*, f32*);
s32 rand2_iBounded(s32, s32);
void func_808004D0_gczoombox(ZoomboxStruct*);
s32 gczoombox_entrypoint_7(ZoomboxStruct*, s32, s32*);
u16 _gczoomboxdata_entrypoint_1(s32);
s32 func_800AF5A0(s32);
void func_80015E80(s32, s32*);
void func_80015F28(s32, s32*);
void func_80015ECC(s32, s32*);
void func_80015F5C(s32, s32*);

void gczoombox_entrypoint_16(ZoomboxStruct*);
void gczoombox_entrypoint_15(ZoomboxStruct*);
void gczoombox_entrypoint_18(ZoomboxStruct*);

typedef struct {
    u8 pad0[0x171];
    u8 unk171;
    u8 pad172[0x72];
    u8 unk1E4;
    u8 unk1E5;
    u8 unk1E6;
    u8 unk1E7;
} ZoomboxBytes;

extern s16 D_80803E80_gczoombox[];


void func_80800000_gczoombox(ZoomboxStruct* arg0)
{
    s32 var_s1;

    if (arg0->unk14C == -1.0f)
    {
        if (func_800FCCD4(arg0->unk144[0]) != 0)
        {
            func_800FC74C(arg0->unk144[0]);
        }
    }
    else
    {
        for (var_s1 = 0; var_s1 < 5; var_s1++)
        {
            if (arg0->unk144[var_s1] != 0)
            {
                func_800C2FDC(arg0->unk144[var_s1]);
                arg0->unk178--;
            }

        }
    }
    for (var_s1 = 0; var_s1 < 5; var_s1++)
    {
        arg0->unk144[var_s1] = 0;
    }
}

void func_808000C4_gczoombox(ZoomboxStruct* arg0)
{
    if (arg0->unk142 != 0) {
        arg0->unk142 = 0U;
    }
}

void func_808000DC_gczoombox(ZoomboxStruct* arg0)
{
    if (arg0->unk140 != 0)
    {
        arg0->unk140 = 0U;
    }
    func_808000C4_gczoombox(arg0);
}

void gczoombox_entrypoint_0(ZoomboxStruct* arg0)
{
    if (arg0 != NULL) {
        func_800D52B0();
        func_80800000_gczoombox(arg0);
        func_808000DC_gczoombox(arg0);
        heap_free(arg0);
    }
}

void func_8080014C_gczoombox(u8* arg0, u8* arg1, s32 arg2, s32 arg3)
{
    s32 i;

    for (i = arg2; i < arg3; i++) {
        arg1[i - arg2] = arg0[i];
    }
}

void func_808001D4_gczoombox(char* arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < arg1; i++) {
        arg0[i] = 0;
    }
}

typedef struct {
    u8 pad0[0x1A4];
    f32 unk1A4;
    f32 unk1A8;
    u8 pad1AC[0x4];
    s16 unk1B0;
    u8 pad1B2[0x32];
    u32 unk1E4;
} ZoomboxLocalA;

void func_80800228_gczoombox(ZoomboxStruct* arg0)
{
    ZoomboxLocalA* p = (ZoomboxLocalA*)arg0;
    u32 flag;
    s32 v;

    flag = (u32)(p->unk1E4 << 12) >> 31;
    if (flag != 0) {
        v = 0xF;
    } else {
        v = 0xC;
    }
    p->unk1A4 = p->unk1B0 - v / 2;
    if (flag != 0) {
        v = 0xF;
    } else {
        v = 0xC;
    }
    p->unk1A8 = (f32)v + p->unk1A4;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80800294_gczoombox.s")
#else
// NONMATCHING: same instructions/offsets; scratch registers one number lower (t7/t8 vs t8/t9)
void func_80800294_gczoombox(arg0) ZoomboxStruct* arg0;
{
    ZoomboxLocalA* p = (ZoomboxLocalA*)arg0;

    if ((p->unk1E4 & 0x80000000) != 0 && (p->unk1E4 & 0x04000000) == 0) {
        p->unk1A4 = (f32)p->unk1B0;
    } else {
        func_80800228_gczoombox(arg0);
    }
}
#endif

typedef struct {
    u8 pad0[0x171];
    u8 unk171;
    u8 pad172[0x2A];
    u8 unk19C;
    u8 unk19D;
    u8 unk19E;
    u8 pad19F[0x25];
    f32 unk1C4;
    u8 pad1C8[0x4];
    u8 unk1CC;
    u8 pad1CD[0x17];
    u32 unk1E4_31 : 1;
    u32 unk1E4_30 : 1;
    u32 unk1E4_29 : 1;
    u32 unk1E4_28 : 1;
    u32 unk1E4_27 : 1;
    u32 unk1E4_26 : 1;
    u32 unk1E4_25 : 1;
    u32 unk1E4_24 : 1;
    u32 unk1E4_23_3 : 21;
    u32 unk1E4_2 : 1;
    u32 unk1E4_1 : 1;
    u32 unk1E4_0 : 1;
    u8 pad1E8[0x4];
    f32 unk1EC;
    f32 unk1F0;
} ZoomboxLocalB;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808002E4_gczoombox.s")
#else
// NONMATCHING: same instructions/offsets/constants; scratch registers one number lower (t6.. vs t7..)
// and the two tail `lbu`s are coloured differently (t2/t3 swapped)
void func_808002E4_gczoombox(ZoomboxStruct* arg0)
{
    ZoomboxLocalB* p = (ZoomboxLocalB*)arg0;

    if (p->unk1E4_26 || p->unk1E4_31) {
        p->unk171 = 3;
        p->unk1C4 = (f32)p->unk1CC / 60.0f;
    } else {
        p->unk171 = 4;
    }
    *((u8*)p + 0x1E5) &= 0x7F;
    p->unk19E = p->unk19C;
}
#endif

void func_80800358_gczoombox(ZoomboxStruct* arg0, f32 arg1) {
    arg0->unk1F0 = arg1;
}

f32 _glintrosyncDll_entrypoint_5(void);

typedef struct {
    u8 pad0[0x1E4];
    u32 unk1E4_3 : 29;
    u32 unk1E4_2 : 1;
    u32 unk1E4_1 : 1;
    u32 unk1E4_0 : 1;
    u8 pad1E8[0x4];
    f32 unk1EC;
    f32 unk1F0;
} ZoomboxLocalE;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80800364_gczoombox.s")
#else
// NONMATCHING: ret spill slot sp+0x18 vs sp+0x1C
f32 func_80800364_gczoombox(ZoomboxStruct* arg0)
{
    ZoomboxLocalE* p = (ZoomboxLocalE*)arg0;
    f32 ret;
    f32 d;

    ret = p->unk1EC;
    if (p->unk1E4_1) {
        d = _glintrosyncDll_entrypoint_5();
    } else {
        d = time_getDelta();
    }
    d = d / p->unk1F0;
    if (!p->unk1E4_2) {
        d = -d;
    }
    p->unk1EC += d;
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808003D8_gczoombox.s")
#else
// NONMATCHING: result copied through v1 (move v1,v0 / move v0,v1) and an extra trailing jr; original uses v0 only
s32 func_808003D8_gczoombox(ZoomboxStruct* arg0, f32 arg1, f32 arg2)
{
    ZoomboxLocalE* p = (ZoomboxLocalE*)arg0;
    s32 ret;

    if (p->unk1E4_2) {
        ret = arg1 <= arg2;
        if (ret) {
            return arg2 < p->unk1EC;
        }
    } else {
        ret = arg2 <= arg1;
        if (ret) {
            return p->unk1EC < arg2;
        }
    }
    return ret;
}
#endif

void gczoombox_entrypoint_17(ZoomboxStruct*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80800470_gczoombox.s")
#else
// NONMATCHING: identical instruction sequence, only the scratch registers differ
void func_80800470_gczoombox(ZoomboxStruct* arg0)
{
    *(u8*)((u8*)arg0 + 0x1E7) |= 4;
    *(u8*)((u8*)arg0 + 0x1E5) |= 1;
    arg0->unk171 = 5;
    if (arg0->unk1E4_4)
    {
        func_80800358_gczoombox(arg0, 0.2f);
    }
    arg0->unk170 = 0;
    gczoombox_entrypoint_17(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808004D0_gczoombox.s")
#else
// NONMATCHING: same instructions/calls/loop; scratch-register colouring, store scheduling,
// and `andi 0xffbf`/`0xfffb` where mine uses the byte-equivalent `andi 0xbf`/`0xfb`
void func_808004D0_gczoombox(ZoomboxStruct* arg0)
{
    ZoomboxBytes* p = (ZoomboxBytes*)arg0;
    s32 i;

    p->unk1E5 |= 1;
    p->unk1E7 &= 0xFB;
    p->unk171 = 6;
    p->unk1E5 &= 0x7F;
    func_808001D4_gczoombox((char*)arg0, 0x30);
    func_808001D4_gczoombox((char*)arg0 + 0x30, 0x30);
    p->unk1E4 &= 0xBF;
    p->unk1E4 &= 0xDF;
    p->unk1E4 &= 0xF7;
    p->unk1E4 &= 0xFB;
    p->unk1E4 &= 0x7F;
    if (arg0->unk14C == -1.0f) {
        if (func_800FCCD4(arg0->unk144[0]) != 0) {
            func_800FC74C(arg0->unk144[0]);
        }
    } else if (arg0->unk178 != 0) {
        for (i = 0; i < arg0->unk178; i++) {
            if (func_800C3D78(arg0->unk144[i]) != 0) {
                func_800C3CE8(arg0->unk144[i]);
            }
        }
    }
    arg0->unk170 = 0;
    gczoombox_entrypoint_18(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808005F0_gczoombox.s")
#else
// NONMATCHING: same compares/constants/order; scratch registers differ (v1/a1 vs v0) and
// the last two branches come out branch-likely (bnezl) instead of bnez+nop
s32 func_808005F0_gczoombox(u8 arg0, u8 arg1)
{
    if (arg1 == 0) {
        return arg0 == 0x2E || arg0 == 0x21 || arg0 == 0x2C || arg0 == 0x2D || arg0 == 0x3F;
    }
    return arg0 == 1 || arg0 == 0x34 || arg0 == 0x40 || arg0 == 0x42;
}
#endif

s32 gczoombox_entrypoint_1(char* arg0)
{
    return string_length(arg0);
}

s32 func_808006B4_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    s32 temp = 0;
    if (arg1 == -1)
    {
        temp = 0;
    }
    else
    {
        temp = arg1 == arg0->unk12_1;
    }
    return temp;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808006E0_gczoombox.s")
#else
// NONMATCHING: register allocation, pointer walk vs index, addr scheduling only
void func_808006E0_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    u8* buf = (u8*)D_80803E80_gczoombox;
    u8* out = (u8*)arg0;
    u8* q;
    s32 i = 0;
    s32 j = 0;
    s32 k;

    if (arg1 > 0) {
        do {
            if (i != 0) {
                if (rand2_f() < 0.5f) {
                    q = buf + i;
                    if (rand2_f() < 0.8f) {
                        *q = 1;
                    } else {
                        *q = 0;
                    }
                    i++;
                }
            } else {
                buf[i] = 1;
                i++;
            }
            j++;
        } while (j < arg1 && i < 0x20);
    }
    buf[i] = 0;
    i++;
    j = 0;
    for (k = 0; k < i; k++) {
        if (buf[k] == 1) {
            if (buf[k + 1] == 1) {
                if (buf[k + 2] == 1) {
                    if (rand2_f() < 0.3f) {
                        out[0xF0 + j] = 1;
                    } else {
                        out[0xF0 + j] = 2;
                    }
                } else if (rand2_f() < 0.5f) {
                    out[0xF0 + j] = 2;
                } else {
                    out[0xF0 + j] = (((u8*)arg0)[0x1D1] - 4) / 2;
                }
            } else {
                out[0xF0 + j] = ((u8*)arg0)[0x1D1] - 6;
            }
            j++;
        }
        out[0xF0 + j] = 0;
        j++;
    }
    ((u8*)arg0)[0x1D2] = j;
    ((u8*)arg0)[0x1D0] = 0;
}
#endif

u8 func_800C429C(s32, s32);
void func_800C34CC(u8, s32);

u8 func_808008F4_gczoombox(ZoomboxStruct* arg0, s32 arg1, s32 arg2)
{
    u8 id;

    id = func_800C429C(arg1, arg2);
    func_800C3418(id, 0);
    func_800C34CC(id, 0);
    if (arg0->unk172 == 0x80 || arg0->unk172 == 0xBB) {
        func_800C32C4(id, 0x40);
    }
    return id;
}

typedef struct {
    u8 pad0[0x1E4];
    u32 unk1E4_21 : 11;
    u32 unk1E4_20 : 1;
    u32 unk1E4_0 : 20;
} ZoomboxLocalF;

void func_80800964_gczoombox(ZoomboxStruct* arg0)
{
    s32 i;

    func_800D52B0();
    func_80800000_gczoombox(arg0);
    func_808000DC_gczoombox(arg0);
    for (i = 0; i < 8; i++) {
        arg0->unk17C[i] = 0;
    }
    arg0->unk171 = 0;
    ((ZoomboxBytes*)arg0)->unk1E5 &= 0xFFEF;
    arg0->unk174 = ((ZoomboxLocalF*)arg0)->unk1E4_20;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_808009E4_gczoombox.s")
#else
// NONMATCHING: register allocation and spills only (frame 0x48 vs 0x68, saved regs s0-s3 vs s0-s2, float temps), same calls/constants/branches
typedef struct {
    u8 pad0[0x130];
    s32 unk130;
    s16 unk134[3];
    s16 unk13A;
    s32 unk13C;
    u16 unk140;
    u16 unk142;
    u8 unk144[8];
    f32 unk14C[5];
    s16 unk160[5];
    s16 unk16A;
    u8 pad16C[4];
    u8 unk170;
    u8 unk171;
    s16 unk172;
    u8 unk174;
    u8 unk175;
    u8 unk176;
    u8 unk177;
    u8 unk178;
    u8 pad179[0x5A];
    u8 unk1D3;
} ZoomboxLocalJ;

typedef struct {
    u8 pad0[0x1E4];
    u32 pad1E4_a : 20;
    u32 unk1E4_11 : 1;
    u32 pad1E4_b : 11;
} ZoomboxBitsJ;

f32 func_80027170(s32);
f32 _suexpression_entrypoint_0(u8);
void func_800D52CC(s32);
void func_800D527C(s32);

#define QJ ((ZoomboxLocalJ*)arg0)
void func_808009E4_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    s32 s2 = 0;
    s32 i;
    f32 v[3];
    f32 f2;
    f32 f0;
    f32 lo;
    f32 hi;
    s32 a0;
    s32 a1;

    if (arg0 == NULL) {
        return;
    }
    if (QJ->unk178 == 0) {
        return;
    }
    if (((ZoomboxBitsJ*)arg0)->unk1E4_11 == 0) {
        return;
    }
    if (QJ->unk14C[0] == -1.0f) {
        if (func_800FCCD4(QJ->unk144[0]) == 0) {
            func_800FC6B0(QJ->unk144[0]);
        }
        return;
    }
    for (i = 0; i < QJ->unk178; i++) {
        if (func_800C3D78(QJ->unk144[i]) != 0) {
            func_800C3CE8(QJ->unk144[i]);
        }
    }
    if (QJ->unk178 != 1) {
        do {
            s2 = rand2_iBounded(0, QJ->unk178);
        } while (s2 == QJ->unk1D3 || QJ->unk160[s2] == 0);
    }
    QJ->unk1D3 = s2;
    f2 = QJ->unk14C[s2];
    if (f2 < -1.0f) {
        do {
            f0 = (f32)rand2_iBounded(-12, 0);
        } while (f0 == -11.0f || f0 == -9.0f || f0 == -7.0f || f0 == -6.0f || f0 == -4.0f || f0 == -2.0f || f0 == -1.0f);
        lo = f0;
        f2 = QJ->unk14C[s2];
        if (f2 < -2.0f) {
            lo = f0 - (f2 - -2.0f);
        }
        func_800C31DC(QJ->unk144[s2], func_80027170((s32)(lo * 100.0f)));
    } else {
        lo = f2 - 0.2f;
        lo = (lo < 0.1f) ? 0.1f : lo;
        if (2.0f <= lo) {
            lo = 1.99f;
        }
        hi = f2 - 0.0f;
        hi = (hi < 2.0f) ? hi : 2.0f;
        if (!(0.1f < hi)) {
            hi = 0.1f;
        }
        func_800C31DC(QJ->unk144[s2], rand2_fBounded(lo, hi));
    }
    if (QJ->unk13A == QJ->unk172) {
        if (func_808006B4_gczoombox((ZoomboxStruct*)QJ->unk130, QJ->unk13C) != 0) {
            func_800EC370((Unk80132ED0*)QJ->unk130, QJ->unk134);
            QJ->unk134[1] = (f32)QJ->unk134[1] + _suexpression_entrypoint_0(((u8*)arg0)[0x173]);
        }
        v[0] = (f32)QJ->unk134[0];
        v[1] = (f32)QJ->unk134[1];
        v[2] = (f32)QJ->unk134[2];
        a0 = QJ->unk160[s2] - 0x1770;
        if (a0 < 0) {
            a0 = 0;
        }
        a1 = QJ->unk160[s2];
        if (a1 < 0) {
            a1 = 0;
        }
        func_800C3058(QJ->unk144[s2], rand2_iBounded(a0, a1));
    } else {
        a0 = QJ->unk160[s2] - 0x1770;
        if (a0 < 0) {
            a0 = 0;
        }
        a1 = QJ->unk160[s2];
        if (a1 < 0) {
            a1 = 0;
        }
        func_800C3058(QJ->unk144[s2], rand2_iBounded(a0, a1));
    }
    func_800C3BDC(QJ->unk144[s2]);
    func_800D52CC(QJ->unk172);
    func_800D527C(s2);
}
#undef QJ
#endif

int func_80800E24_gczoombox(u8 arg0)
{
    return arg0 >= 0x7F && arg0 < 0x88;
}

void func_80800E44_gczoombox(ZoomboxStruct* arg0, char* dst, char* arg2)
{
    char* var_s0 = dst;
    char* var_s1 = arg2;
    s32 sp34[3];
    f32 temp_f0;
    temp_f0 = arg0->unk1AC / 255.0f;
    sp34[0] = arg0->unk1B4 * temp_f0;
    sp34[1] = arg0->unk1B5 * temp_f0;
    sp34[2] = arg0->unk1B6 * temp_f0;
    *dst = 0;
    while (*var_s1 != '\0')
    {
        //is this character between 0x7F and 0x88
        if (func_80800E24_gczoombox(*var_s1) != 0)
        {
            *var_s0 = 0;
            _fxfontstring_entrypoint_3(dst, D_80803E80_gczoombox[95 - *var_s1], arg0->unk1E8);
            var_s0 = dst;
            while (*var_s0 != '\0')
            {
                var_s0++;
            }
        }
        else
        {
            *var_s0 = *var_s1;
            var_s0++;
        }
        var_s1++;
    }

    *var_s0 = '\0';
}

typedef struct {
    u8 pad0[0x1A4];
    f32 unk1A4;
    f32 unk1A8;
    s16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    u8 pad1B2[2];
    u8 unk1B4;
    u8 unk1B5;
    u8 unk1B6;
    u8 pad1B7[5];
    s16 unk1BC;
    u8 pad1BE[0x1E];
    f32 unk1DC;
    u8 pad1E0[0x4];
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b25 : 1;
    u32 b24 : 1;
    u32 b23 : 1;
    u32 b22 : 1;
    u32 b21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 b18 : 1;
    u32 b17 : 1;
    u32 b16 : 1;
    u32 b15 : 1;
    u32 b14 : 1;
    u32 b13 : 1;
    u32 b12 : 1;
    u32 b11 : 1;
    u32 b10 : 1;
    u32 b9 : 1;
    u32 b8 : 1;
    u32 b7 : 1;
    u32 b6 : 1;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
    f32 unk1E8;
    u8 pad1EC[0x8];
    f32 unk1F4;
} ZoomboxLocalK;

void func_800B7A98(void);
void func_800B7B8C(s32, s32, s32);
void func_800B7ADC(s32);
void func_800B7B38(s32);
void func_800B7B2C(s32);
void func_800B798C(s32, s32, char*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80800FE0_gczoombox.s")
#else
// NONMATCHING: frame size/stack slots, scratch regs, 0.0f loaded once vs twice, .rodata vs R_ label
void func_80800FE0_gczoombox(ZoomboxStruct* arg0)
{
    ZoomboxLocalK* q = (ZoomboxLocalK*)arg0;
    f32 f0;
    f32 f12;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp34;
    s32 v;

    f0 = (f32)q->unk1AC / 255.0f;
    sp3C = (s32)((f32)(u32)q->unk1B4 * f0);
    sp40 = (s32)((f32)(u32)q->unk1B5 * f0);
    sp44 = (s32)((f32)(u32)q->unk1B6 * f0);
    func_800B7A98();
    func_800B7B8C(sp3C, sp40, sp44);
    func_800B7ADC(q->unk1BC);
    if (*(s16*)((u8*)arg0 + 0x1E6) < 0) {
        func_800B7B38(1);
    } else if (q->b19 != 0) {
        func_800B7B38(2);
    }
    if (arg0->unk172 == 0x44) {
        sp34 = (s32)((f32)q->unk1AE + 4.0f * q->unk1DC);
    } else if (*(u8*)((u8*)arg0 + 0x1E4) & 1) {
        if (func_800A8184() == 4) {
            sp34 = (s32)((f32)q->unk1AE - q->unk1F4 * (216.0f * q->unk1DC));
        } else {
            sp34 = (s32)((f32)(0x130 - q->unk1AE) + 8.0f * q->unk1DC);
        }
    } else if (*(s16*)((u8*)arg0 + 0x1E6) < 0) {
        sp34 = (s32)((f32)q->unk1AE + (24.0f * q->unk1DC + 8.0f));
    } else {
        sp34 = (s32)((f32)q->unk1AE + (24.0f * q->unk1DC + 4.0f));
    }
    if (q->b30 != 0) {
        if (q->b17 != 0) {
            if (q->b19 != 0) {
                v = 0xF;
            } else {
                v = 0xC;
            }
            func_800B7B2C(q->unk1B0 - v / 2);
        }
        func_80800E44_gczoombox(arg0, (char*)arg0 + 0x60, (char*)arg0);
        func_800B798C(sp34, (s32)q->unk1A4, (char*)arg0 + 0x60);
    }
    if (q->b29 != 0) {
        func_800B7B2C(-0x7FFF);
        func_80800E44_gczoombox(arg0, (char*)arg0 + 0x90, (char*)arg0 + 0x30);
        func_800B798C(sp34, (s32)q->unk1A8, (char*)arg0 + 0x90);
    }
    if (*(s8*)((u8*)arg0 + 0x1E7) < 0) {
        f12 = 1.0f;
    } else {
        f12 = -1.0f;
    }
    if (q->b1 != 0) {
        f0 = _glintrosyncDll_entrypoint_5();
    } else {
        f0 = time_getDelta();
    }
    q->unk1E8 = q->unk1E8 + f0 * 10.0f * f12;
    if (4.0f <= q->unk1E8) {
        q->b7 = q->b7 ^ 1;
        q->unk1E8 = 3.999f;
    } else if (q->unk1E8 < 0.0f) {
        q->b7 = q->b7 ^ 1;
        q->unk1E8 = 0.0f;
    }
}
#endif

typedef struct {
    u8 pad0[0x1AE];
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    u8 pad1B4[0x8];
    s16 unk1BC;
    u8 pad1BE[0x1E];
    f32 unk1DC;
    u8 unk1E0[0x4];
    u8 unk1E4;
    u8 pad1E5[0x7];
    f32 unk1EC;
} ZoomboxLocalD;

void func_80801424_gczoombox(ZoomboxStruct* arg0, GraphicsBuffers* gfx)
{
    ZoomboxLocalD* p = (ZoomboxLocalD*)arg0;
    s32 a2;

    _fxdialog_entrypoint_0();
    _fxdialog_entrypoint_1(p->unk1AE, p->unk1B0);
    _fxdialog_entrypoint_2(p->unk1DC);
    a2 = (p->unk1E4 & 1) ? 2 : 0;
    _fxdialog_entrypoint_3(gfx, p->unk1EC * (216.0f * p->unk1DC), a2, p->unk1BC);
}

void func_808014A8_gczoombox(ZoomboxStruct* arg0, GraphicsBuffers* gfx, s32 arg2, s32 arg3, s32 arg4, f32 arg5)
{
    ZoomboxLocalD* p = (ZoomboxLocalD*)arg0;

    if (arg0->unk172 != 0x44) {
        _fxdialog_entrypoint_4(gfx, arg4, *(s8*)((u8*)arg0 + 0x1CF), (f32)arg2 * p->unk1DC, (f32)arg3 * p->unk1DC,
            (s32)((f32)(arg0->unk1AC * arg0->unk1BC) * arg5 / 255.0f), p->unk1E4 & 1);
    }
}

typedef struct {
    u8 pad0[0x14C];
    f32 unk14C;
    u8 pad150[0x28];
    u8 unk178;
    u8 pad179[0x56];
    s8 unk1CF;
    u8 unk1D0;
    u8 unk1D1;
    u8 unk1D2;
    u8 pad1D3[0x11];
    u32 pad1E4_a : 9;
    u32 unk1E4_22 : 1;
    u32 unk1E4_21 : 1;
    u32 pad1E4_b : 8;
    u32 unk1E4_12 : 1;
    u32 pad1E4_c : 1;
    u32 unk1E4_10 : 1;
    u32 pad1E4_d : 10;
} ZoomboxLocalH;

void func_808009E4_gczoombox(ZoomboxStruct*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_8080156C_gczoombox.s")
#else
// NONMATCHING: frame size, scratch regs, delay-slot filling of rand2_f call, .rodata vs R_ labels.
// The button functions write 6 and 3 words, so sp38 and sp2C are arrays (DEC-133: as single
// s32 locals, sp38 sat at 0x38 in a 0x40 frame and its 6 words overwrote the saved arg1 at
// 0x44, so the voice was never started).
void func_8080156C_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    ZoomboxLocalH* p = (ZoomboxLocalH*)arg0;
    s32 sp38[6];
    s32 sp2C[3];
    s32 f22;

    if (p->unk1E4_10 == 0) {
        func_80015E80(0, sp38);
        func_80015F28(0, sp2C);
    } else {
        func_80015ECC(0, sp38);
        func_80015F5C(0, sp2C);
    }
    if (arg0->unk140 == 0) {
        return;
    }
    if (arg1 != 0 && p->unk1E4_12 != 0 && sp38[0] != 0) {
        if (p->unk14C == -1.0f) {
            func_808009E4_gczoombox(arg0, 1);
        } else {
            p->unk1CF++;
            p->unk1CF = p->unk1CF % 4;
            if (p->unk1CF == 0) {
                func_808009E4_gczoombox(arg0, 1);
            }
        }
    } else if ((f22 = p->unk1E4_22) != 0) {
        if (p->unk1E4_21 != 0) {
            p->unk1CF--;
            if (!(p->unk1D1 - 4 < p->unk1CF)) {
                p->unk1CF = 0;
                ((ZoomboxBytes*)arg0)->unk1E5 &= 0xFFDF;
                ((ZoomboxBytes*)arg0)->unk1E5 &= 0xBF;
            }
        } else {
            p->unk1CF++;
            if (!(p->unk1CF < p->unk1D1)) {
                p->unk1CF = p->unk1CF - 1;
                ((ZoomboxBytes*)arg0)->unk1E5 |= 0x20;
            }
        }
    } else if (arg1 != 0) {
        if (p->unk1E4_12 != 0 && sp2C[0] != 0 && (func_8001211C() & 1)) {
            return;
        }
        if (p->unk14C == -1.0f) {
            func_808009E4_gczoombox(arg0, 1);
        } else if (p->unk178 != 0 && p->unk1CF == 0 && p->unk1CF < ((u8*)arg0)[0xF0 + p->unk1D0]) {
            func_808009E4_gczoombox(arg0, 0);
        }
        ((ZoomboxBytes*)arg0)->unk1E5 &= 0xFFBF;
        ((ZoomboxBytes*)arg0)->unk1E5 &= 0xDF;
        if (p->unk1CF == ((u8*)arg0)[0xF0 + p->unk1D0]) {
            p->unk1D0++;
            if (!(p->unk1D0 < p->unk1D2)) {
                ((ZoomboxBytes*)arg0)->unk1E5 &= 0x7F;
                p->unk1D0 = 0;
                if (rand2_f() < 0.4f) {
                    ((ZoomboxBytes*)arg0)->unk1E5 |= 0x40;
                    p->unk1CF = p->unk1D1 - 4;
                }
            }
        } else if (p->unk1CF < ((u8*)arg0)[0xF0 + p->unk1D0]) {
            p->unk1CF = p->unk1CF + 1;
        } else {
            p->unk1CF = p->unk1CF - 1;
        }
    } else if (f22 == 0) {
        if (p->unk1CF > 0) {
            p->unk1CF = p->unk1CF - 1;
        } else if (rand2_f() < 0.01f) {
            ((ZoomboxBytes*)arg0)->unk1E5 |= 0x40;
            p->unk1CF = p->unk1D1 - 4;
        }
    }
    if (p->unk1CF < 0) {
        p->unk1CF = 0;
    } else if (!(p->unk1CF < p->unk1D1)) {
        p->unk1CF = p->unk1D1 - 1;
    }
}
#endif

typedef struct {
    u8 pad0[0x140];
    u16 unk140;
    u16 unk142;
    u8 pad144[0x32];
    u8 unk176;
    u8 pad177[0x35];
    s16 unk1AC;
    u8 pad1AE[0x9];
    s8 unk1B7;
    s8 unk1B8;
    s8 unk1B9;
    s8 unk1BA;
    u8 pad1BB[0x5];
    f32 unk1C0;
    u8 pad1C4[0x20];
    u32 pad1E4_a : 3;
    u32 unk1E4_28 : 1;
    u32 pad1E4_b : 9;
    u32 unk1E4_18 : 1;
    u32 pad1E4_c : 4;
    u32 unk1E4_13 : 1;
    u32 pad1E4_d : 6;
    u32 unk1E4_6 : 1;
    u32 unk1E4_5 : 1;
    u32 pad1E4_e : 5;
} ZoomboxLocalG;

void func_80800FE0_gczoombox(ZoomboxStruct*);
void func_80801424_gczoombox(ZoomboxStruct*, GraphicsBuffers*);
void func_808014A8_gczoombox(ZoomboxStruct*, GraphicsBuffers*, s32, s32, s32, f32);
void func_8080156C_gczoombox(ZoomboxStruct*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_2.s")
#else
// NONMATCHING: stack slot 0x28 vs 0x2C, flag word reloaded in clamp branches, scratch regs
void gczoombox_entrypoint_2(ZoomboxStruct* arg0, GraphicsBuffers* arg1)
{
    ZoomboxLocalG* p = (ZoomboxLocalG*)arg0;
    s32 limit;
    s32 flag;

    if (arg0 != NULL && p->unk1E4_28 != 0 && arg0->unk171 != 0) {
        if (p->unk1E4_6 != 0) {
            limit = 0xAA;
        } else {
            limit = 0x80;
        }
        func_80800FE0_gczoombox(arg0);
        func_80801424_gczoombox(arg0, arg1);
        if (p->unk176 == 2 || (func_800A819C() == 0 && flag_getValue(0x650) == 0)) {
            func_8080156C_gczoombox(arg0, 0);
        } else {
            func_8080156C_gczoombox(arg0, (u32)*((u8*)arg0 + 0x1E5) >> 7);
        }
        if (p->unk1E4_13 == 0) {
            func_808014A8_gczoombox(arg0, arg1, p->unk1B7, p->unk1B8, p->unk140, 1.0f);
        } else {
            func_808014A8_gczoombox(arg0, arg1, p->unk1B7, p->unk1B8, p->unk140, 1.0f - p->unk1C0);
            func_808014A8_gczoombox(arg0, arg1, p->unk1B9, p->unk1BA, p->unk142, p->unk1C0);
        }
        flag = p->unk1E4_18;
        if (flag == 0 && limit < p->unk1AC) {
            p->unk1AC -= 0x10;
            p->unk1AC = (limit < p->unk1AC) ? p->unk1AC : limit;
            flag = p->unk1E4_18;
        }
        if (flag != 0) {
            flag = p->unk1E4_5;
            if (p->unk1AC < (flag ? 0xAA : 0xFF)) {
                p->unk1AC += 0x10;
                p->unk1AC = (p->unk1AC < (flag ? 0xAA : 0xFF)) ? p->unk1AC : (flag ? 0xAA : 0xFF);
            }
        }
        if (p->unk1AC == 0xFF && p->unk1E4_5 != 0) {
            p->unk1AC = 0xAA;
        }
    }
}
#endif

void func_80801B30_gczoombox(ZoomboxStruct* arg0)
{
    arg0->unk171 = 8;
    gczoombox_entrypoint_15(arg0);
    arg0->unk1E0 = 0.0f;
    if (*(u8*)((u8*)arg0 + 0x1E4) & 1) {
        arg0->unk1AE = arg0->unk1B2 + 0x8C;
    } else {
        arg0->unk1AE = arg0->unk1B2 - 0x8C;
    }
}

void func_80801B90_gczoombox(ZoomboxStruct* arg0)
{
    arg0->unk171 = 9;
    gczoombox_entrypoint_16(arg0);
    arg0->unk1E0 = 0.0f;
}

s32 gczoombox_entrypoint_3(ZoomboxStruct* arg0)
{
    return arg0->unk170;
}

void func_80801BD0_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{

    if (arg1 != arg0->unk170)
    {
        arg0->unk170 = arg1;
        if (arg0->unk16C != NULL)
        {
            arg0->unk16C(arg0->unk172);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80801C0C_gczoombox.s")
#else
// NONMATCHING: register allocation (s-reg numbering), a few scratch regs and extra move v0,a0 only
s32 func_80801C0C_gczoombox(ZoomboxStruct* arg0, u8* arg1)
{
    u8* p = arg1;
    s32 limit;
    s32 font;
    s32 brk = 0;
    s32 idx = 0;
    s32 width = 0;
    s32 w;

    limit = (s32)(*(f32*)((u8*)arg0 + 0x1DC) * 216.0f - 24.0f * *(f32*)((u8*)arg0 + 0x1DC));
    if ((s32)(((u32*)arg0)[0x1E4 / 4] << 12) < 0) {
        font = 2;
    } else {
        font = (((s16*)arg0)[0x1E6 / 2] < 0) ? 1 : 0;
    }
    while (*p != 0) {
        if (*p == 0xFD) {
            idx++;
            p++;
        } else {
            if (func_80800E24_gczoombox(*p) != 0) {
                w = 0x18;
            } else {
                w = func_800D36C4(font, *p);
            }
            width += w;
            if (limit < width) {
                if (brk == 0) {
                    brk = idx;
                }
                if (*p == 0x20) {
                    width -= w;
                    break;
                }
            }
        }
        idx++;
        p++;
    }
    if (brk != 0) {
        if (!((f32)(width - limit) < 6.0f * *(f32*)((u8*)arg0 + 0x1DC))) {
            idx--;
            while (idx > 0 && arg1[idx] != 0x20) {
                idx--;
            }
            if (idx == 0) {
                idx = gczoombox_entrypoint_1((char*)arg1);
            }
        }
    }
    return idx;
}
#endif

typedef struct {
    u8 pad0[0x16A];
    s16 unk16A;
    u8 pad16C[4];
    u8 unk170;
    u8 unk171;
    u8 pad172[2];
    u8 unk174;
    u8 unk175;
    u8 pad176;
    u8 unk177;
    u8 pad178[4];
    s32 unk17C[8];
    u8 unk19C;
    u8 unk19D;
    u8 unk19E;
    u8 pad19F;
    u8* unk1A0;
    f32 unk1A4;
    f32 unk1A8;
    u8 pad1AC[2];
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    u8 pad1B4[0xC];
    f32 unk1C0;
    f32 unk1C4;
    f32 unk1C8;
    u8 pad1CC;
    u8 unk1CD;
    u8 unk1CE;
    u8 pad1CF[5];
    f32 unk1D4;
    f32 unk1D8;
    f32 unk1DC;
    f32 unk1E0;
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b25 : 1;
    u32 b24 : 1;
    u32 b23 : 1;
    u32 b22 : 1;
    u32 b21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 b18 : 1;
    u32 b17 : 1;
    u32 b16 : 1;
    u32 b15 : 1;
    u32 b14 : 1;
    u32 b13 : 1;
    u32 b12 : 1;
    u32 b11 : 1;
    u32 b10 : 1;
    u32 b9 : 1;
    u32 b8 : 1;
    u32 b7 : 1;
    u32 b6 : 1;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
    f32 unk1E8;
    f32 unk1EC;
    f32 unk1F0;
    f32 unk1F4;
} ZoomboxLocalM;

s32 func_800C710C(s32);
extern s32 D_80803E44_gczoombox[];
void func_8080014C_gczoombox(u8*, u8*, s32, s32);
void func_80800294_gczoombox();
void gczoombox_entrypoint_14(ZoomboxStruct*);
void func_808002E4_gczoombox(ZoomboxStruct*);
f32 func_80800364_gczoombox(ZoomboxStruct*);
s32 func_808003D8_gczoombox(ZoomboxStruct*, f32, f32);
void func_808000C4_gczoombox(ZoomboxStruct*);
void func_80800470_gczoombox(ZoomboxStruct*);
void func_80800964_gczoombox(ZoomboxStruct*);
void func_808006E0_gczoombox(ZoomboxStruct*, s32);
s32 func_808005F0_gczoombox(u8, u8);
void func_808001D4_gczoombox(char*, s32);
void func_80801B30_gczoombox(ZoomboxStruct*);
void func_80801B90_gczoombox(ZoomboxStruct*);
void func_80801BD0_gczoombox(ZoomboxStruct*, s32);
s32 func_80801C0C_gczoombox(ZoomboxStruct*, u8*);
f32 func_800D9004();
f32 func_800F3780(f32, s32[], s32);
s32 func_80101238(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_4.s")
#else
// NONMATCHING: frame (80 vs 104) and stack slot offsets, register choice, f2*2.0f emitted as add.s, extra a3 temp for sb 0x1CE/0x19E, .rodata vs jtbl/R_ labels
// The button functions write 6 and 3 words, so sp50 and sp44 are arrays (DEC-133).
#define p ((ZoomboxLocalM*)arg0)
void gczoombox_entrypoint_4(ZoomboxStruct* arg0)
{
    f32 delta;
    f32 f2;
    f32 sp38;
    f32 f0;
    s32 sp50[6];
    s32 sp44[3];
    s32 v;
    u8 r;

    if (arg0 == NULL) {
        return;
    }
    if (!p->b10) {
        func_80015E80(0, sp50);
        func_80015F28(0, sp44);
        if (p->b1) {
            delta = _glintrosyncDll_entrypoint_5();
        } else {
            delta = time_getDelta();
        }
    } else {
        func_80015ECC(0, sp50);
        func_80015F5C(0, sp44);
        delta = func_800D9004();
    }
    switch (p->unk171) {
    case 1:
        if (p->unk19D) {
            p->unk1A0 = p->unk1A0 + p->unk19C + 1;
        } else {
            p->unk1A0 = (u8*)p->unk17C[p->unk175];
            p->b19 = _gldialog_entrypoint_1(p->unk1A0);
        }
        r = func_80801C0C_gczoombox(arg0, p->unk1A0);
        p->unk19C = r;
        if (p->unk1A0[r] != 0) {
            p->unk19D = 1;
        } else {
            p->unk19D = 0;
        }
        func_8080014C_gczoombox(p->unk1A0, (u8*)arg0 + 0xC0, 0, p->unk19C);
        *((u8*)arg0 + 0xC0 + p->unk19C) = 0;
        if (!p->unk19D) {
            p->unk175++;
        }
        if (p->unk19D || p->unk175 < p->unk174) {
            p->b25 = 0;
            p->b31 = 0;
        } else {
            p->b25 = 1;
            p->b31 = 1;
        }
        if (p->b27) {
            p->b26 = 1;
            p->b30 = 1;
            p->b29 = 0;
        } else {
            p->b26 = 0;
        }
        func_808006E0_gczoombox(arg0, p->unk19C);
        p->unk171 = 2;
        p->unk1CE = 0;
        p->unk19E = 0;
        p->unk1D4 = 0.0f;
        if (p->b19) {
            p->unk19E = 2;
        }
        p->b23 = 1;
        func_80800294_gczoombox(arg0);
        return;
    case 2:
        f2 = p->unk1D8;
        if (p->b19) {
            f2 *= 1.5f;
        }
        if (p->b4) {
            f2 *= 0.01998901367f;
            p->b4 = 0;
        } else if (sp50[0] != 0 && p->b12) {
            f2 *= 0.4499969482f;
        } else if (sp44[0] != 0) {
            if (p->b12) {
                f2 *= 2.0f;
            }
        }
        p->unk1D4 = p->unk1D4 + delta;
        if (f2 < p->unk1D4) {
            while (!(p->unk19C < p->unk19E)) {
                p->unk19E++;
                if (func_808005F0_gczoombox(*((u8*)arg0 + 0xC0 + p->unk19E), p->b19)) {
                    if (sp50[0] != 0 && p->b12) {
                        f0 = 0.04999542236f;
                    } else {
                        f0 = 0.09999084473f;
                    }
                    p->unk1D4 = p->unk1D4 - f0;
                }
                p->unk1D4 = p->unk1D4 - f2;
                if (!(f2 < p->unk1D4)) {
                    break;
                }
            }
        }
        if (p->b26) {
            if (p->b3) {
                *((u8*)arg0 + 0x30) = 0xFD;
                *((u8*)arg0 + 0x31) = 0x68;
                func_8080014C_gczoombox((u8*)arg0 + 0xC0, (u8*)arg0 + 0x32, 0, p->unk19E);
                *((u8*)arg0 + 0x32 + p->unk19E) = 0;
            } else {
                func_8080014C_gczoombox((u8*)arg0 + 0xC0, (u8*)arg0 + 0x30, 0, p->unk19E);
            }
            p->b29 = 1;
        } else {
            if (p->b3) {
                *((u8*)arg0) = 0xFD;
                *((u8*)arg0 + 1) = 0x68;
                func_8080014C_gczoombox((u8*)arg0 + 0xC0, (u8*)arg0 + 2, 0, p->unk19E);
                *((u8*)arg0 + 2 + p->unk19E) = 0;
            } else {
                func_8080014C_gczoombox((u8*)arg0 + 0xC0, (u8*)arg0, 0, p->unk19E);
            }
            p->b27 = 1;
            p->b30 = 1;
        }
        if (p->unk19C < p->unk19E) {
            func_808002E4_gczoombox(arg0);
        }
        break;
    case 3:
        if ((sp50[0] != 0 && p->b12) || p->unk1C4 < 0.0f) {
            p->unk171 = 4;
            p->unk1C8 = 60.0f * delta * (f32)(u32)p->unk1CD;
        } else {
            p->unk1C4 = p->unk1C4 - delta;
        }
        break;
    case 4:
        if (sp50[0] != 0 && p->b12) {
            p->unk1C8 = 60.0f * delta * (f32)(p->unk1CD + 2);
            p->b23 = 0;
        } else if (p->b12 && sp44[0] != 0) {
            p->unk1C8 = 60.0f * delta * (f32)(p->unk1CD - 1);
        }
        p->b17 = 0;
        if (p->b26 || p->b31) {
            if (p->b25) {
                if (p->b6 && p->unk171 != 0xA && p->b26) {
                    func_80101238(0x6D, 0);
                }
                gczoombox_entrypoint_14(arg0);
                p->unk171 = 0xA;
            }
            if (!p->b23 && !p->b25) {
                p->b17 = 1;
                p->unk1A4 = p->unk1A4 - p->unk1C8;
                p->unk1A8 = p->unk1A8 - p->unk1C8;
            }
            if (p->b25) {
                break;
            }
            if (p->b19) {
                v = 0xF;
            } else {
                v = 0xC;
            }
            if (p->unk1A4 <= (f32)(p->unk1B0 - (v * 3) / 2)) {
                func_8080014C_gczoombox((u8*)arg0 + 0x30, (u8*)arg0, 0, 0x30);
                func_808001D4_gczoombox((char*)arg0 + 0x30, 0x30);
                func_80800228_gczoombox(arg0);
                p->unk171 = 1;
                p->b30 = 1;
                p->b29 = 0;
            }
        } else {
            if (!p->b23) {
                p->unk171 = 1;
            }
        }
        break;
    case 10:
        func_80801BD0_gczoombox(arg0, 3);
        if (p->unk177 & 8) {
            p->b27 = 0;
            func_808004D0_gczoombox(arg0);
        } else if (p->unk177 & 4) {
            p->unk170 = 0;
            p->unk171 = 4;
            p->b25 = 0;
        }
        break;
    case 5:
        sp38 = -1.0f;
        if (p->b16) {
            sp38 = func_80800364_gczoombox(arg0);
            if (p->b14) {
                p->unk1C0 = 1.0f - p->unk1EC / p->unk1F4;
            }
        }
        if (p->b11 && p->b16) {
            if (func_808003D8_gczoombox(arg0, sp38, p->unk1F4 * 0.1000000015f)) {
                if (func_800C710C(0)) {
                    _gcaudiolist_entrypoint_1(2, p->unk16A);
                }
            }
        }
        if (p->b16) {
            if (func_808003D8_gczoombox(arg0, sp38, p->unk1F4)) {
                p->unk1EC = p->unk1F4;
                if (p->b14) {
                    func_808000C4_gczoombox(arg0);
                }
                p->b13 = 0;
                p->b14 = p->b13;
                p->b16 = 0;
            }
        }
        if (p->b16) {
            break;
        }
        func_80801BD0_gczoombox(arg0, 2);
        if (p->unk177 & 4) {
            p->unk171 = 1;
        } else if (p->unk177 & 8) {
            func_808004D0_gczoombox(arg0);
        }
        break;
    case 6:
        f2 = -1.0f;
        if (p->b16) {
            f2 = func_80800364_gczoombox(arg0);
            if (p->b14) {
                p->unk1C0 = p->unk1EC / p->unk1F4;
            }
        }
        if (p->b11 && p->b16) {
            if (func_808003D8_gczoombox(arg0, f2, p->unk1F4 * 0.8999999762f)) {
                if (func_800C710C(1)) {
                    _gcaudiolist_entrypoint_1(3, p->unk16A);
                }
            }
        }
        if (p->b16) {
            if (p->unk1EC <= 0.0f) {
                p->unk1EC = 0.0f;
                if (p->b14) {
                    func_808000C4_gczoombox(arg0);
                }
                p->b13 = 0;
                p->b16 = 0;
                p->b14 = p->b13;
            }
        }
        if (p->b16) {
            break;
        }
        func_80801BD0_gczoombox(arg0, 4);
        if (p->unk177 & 0x10) {
            func_80801B90_gczoombox(arg0);
        } else if (p->unk177 & 2) {
            func_80800470_gczoombox(arg0);
        }
        break;
    case 7:
        func_80800964_gczoombox(arg0);
        func_80801BD0_gczoombox(arg0, 6);
        break;
    case 8:
        if (p->unk1E0 == 0.0f) {
            p->b28 = 1;
        }
        if (p->b11) {
            if (p->unk1E0 == 0.0f) {
                if (func_800C710C(2)) {
                    _gcaudiolist_entrypoint_1(4, p->unk16A);
                }
            }
        }
        if (p->b24) {
            p->unk1AE = (s16)((f32)p->unk1B2 + func_800F3780(p->unk1E0, D_80803E44_gczoombox, 7));
        } else {
            p->unk1AE = (s16)((f32)p->unk1B2 - func_800F3780(p->unk1E0, D_80803E44_gczoombox, 7));
        }
        if (1.0f <= p->unk1E0) {
            p->unk1AE = p->unk1B2;
            func_80801BD0_gczoombox(arg0, 1);
            if (p->unk177 & 2) {
                func_80800470_gczoombox(arg0);
            } else if (p->unk177 & 0x10) {
                func_80801B90_gczoombox(arg0);
            }
        } else {
            p->unk1E0 = p->unk1E0 + 5.0f * delta;
        }
        break;
    case 9:
        if (p->b11) {
            if (p->unk1E0 == 0.0f) {
                if (func_800C710C(3)) {
                    _gcaudiolist_entrypoint_1(5, p->unk16A);
                }
            }
        }
        if (p->b24) {
            p->unk1AE = (s16)((f32)p->unk1B2 + func_800F3780(1.0f - p->unk1E0, D_80803E44_gczoombox, 7));
        } else {
            p->unk1AE = (s16)((f32)p->unk1B2 - func_800F3780(1.0f - p->unk1E0, D_80803E44_gczoombox, 7));
        }
        if (1.0f <= p->unk1E0) {
            p->b28 = 0;
            func_80801BD0_gczoombox(arg0, 5);
            if (p->unk177 & 0x20) {
                p->unk171 = 7;
            } else if (p->unk177 & 1) {
                func_80801B30_gczoombox(arg0);
            }
        } else {
            p->unk1E0 = p->unk1E0 + 5.0f * delta;
        }
        break;
    case 11:
        if (p->unk177 & 1) {
            func_80801B30_gczoombox(arg0);
        }
        break;
    }
}
#undef p
#endif

void func_80802B94_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    if (arg1 != 0x44) {
        *(u16*)((u8*)arg0 + 0x140) = _gczoomboxdata_entrypoint_1(arg1);
        *(u8*)((u8*)arg0 + 0x1D1) = func_800AF5A0(asset_load(*(u16*)((u8*)arg0 + 0x140)));
        *(u8*)((u8*)arg0 + 0x1CF) = 0;
    } else {
        *(u16*)((u8*)arg0 + 0x140) = 0;
        *(u8*)((u8*)arg0 + 0x1D1) = 0;
    }
}

void func_800C431C(u8, s32);
void func_800C3528(u8, s32);

void func_80802BF4_gczoombox(ZoomboxStruct* arg0)
{
    s32 i;

    for (i = 0; i < arg0->unk178; i++) {
        if (((ZoomboxBytes*)arg0)->unk1E6 & 1) {
            func_800C431C(arg0->unk144[i], 0);
        }
        if (((ZoomboxLocalA*)arg0)->unk1E4 & 1) {
            func_800C3528(arg0->unk144[i], 1);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/func_80802C80_gczoombox.s")
#else
// NONMATCHING: identical instructions and calls; the two s16 temporaries sit at sp+0x5E/sp+0x5C instead of sp+0x62/sp+0x5A
void func_80802C80_gczoombox(ZoomboxStruct* arg0, s32 arg1)
{
    s32 i;
    s32 count;
    s16 tA;
    s16 tB;

    arg0->unk178 = 0;
    for (i = 0; i < 5; i++) {
        *((u8*)arg0 + 0x144 + i) = 0;
        *(s16*)((u8*)arg0 + 0x160 + 2 * i) = 0;
        *(f32*)((u8*)arg0 + 0x14C + 4 * i) = 0.0f;
    }
    if (arg0->unk176 != 2) {
        _gczoomboxdata_entrypoint_4(arg1, 0, &tA, (s16*)((u8*)arg0 + 0x160), (f32*)((u8*)arg0 + 0x14C));
        if (arg0->unk14C == -1.0f) {
            *((u8*)arg0 + 0x144) = tA;
        } else {
            count = _gczoomboxdata_entrypoint_3(arg1);
            for (i = 0; i < count; i++) {
                _gczoomboxdata_entrypoint_4(arg1, i, &tB, (s16*)((u8*)arg0 + 0x160 + 2 * i),
                    (f32*)((u8*)arg0 + 0x14C + 4 * i));
                if (*(s16*)((u8*)arg0 + 0x160 + 2 * i) != 0) {
                    *((u8*)arg0 + 0x144 + i) = func_808008F4_gczoombox(arg0, tB, 3);
                    arg0->unk178++;
                }
            }
            *((u8*)arg0 + 0x1D3) = rand2_iBounded(0, arg0->unk178);
        }
    }
    func_80802BF4_gczoombox(arg0);
}
#endif

typedef struct {
    u8 pad0[0x130];
    s32 unk130;
    s16 unk134[3];
    s16 unk13A;
    s32 unk13C;
    u16 unk140;
    u16 unk142;
    u8 pad144[0x28];
    void (*unk16C)(s32);
    u8 unk170;
    u8 unk171;
    s16 unk172;
    u8 unk174;
    u8 unk175;
    u8 unk176;
    u8 unk177;
    u8 unk178;
    u8 unk179;
    u8 pad17A[2];
    s32 unk17C[8];
    u8 unk19C;
    u8 unk19D;
    u8 unk19E;
    u8 pad19F[1];
    s32 unk1A0;
    f32 unk1A4;
    f32 unk1A8;
    s16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    u8 unk1B4;
    u8 unk1B5;
    u8 unk1B6;
    s8 unk1B7;
    s8 unk1B8;
    s8 unk1B9;
    s8 unk1BA;
    u8 pad1BB[1];
    s16 unk1BC;
    u8 pad1BE[2];
    f32 unk1C0;
    f32 unk1C4;
    u8 pad1C8[6];
    u8 unk1CE;
    s8 unk1CF;
    u8 unk1D0;
    u8 pad1D1[1];
    u8 unk1D2;
    u8 pad1D3[1];
    f32 unk1D4;
    f32 unk1D8;
    f32 unk1DC;
    f32 unk1E0;
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b25 : 1;
    u32 b24 : 1;
    u32 b23 : 1;
    u32 b22 : 1;
    u32 b21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 b18 : 1;
    u32 b17 : 1;
    u32 b16 : 1;
    u32 b15 : 1;
    u32 b14 : 1;
    u32 b13 : 1;
    u32 b12 : 1;
    u32 b11 : 1;
    u32 b10 : 1;
    u32 b9 : 1;
    u32 b8 : 1;
    u32 b7 : 1;
    u32 b6 : 1;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
    f32 unk1E8;
    f32 unk1EC;
    u8 pad1F0[4];
    f32 unk1F4;
} ZoomboxLocalI;

void gczoombox_entrypoint_20(ZoomboxStruct*, f32, s32, s32, s32, s32, s32);
void gczoombox_entrypoint_30(ZoomboxStruct*, s32);
s32 func_800E6A00(void);
void func_80802B94_gczoombox(ZoomboxStruct*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_5.s")
#else
// NONMATCHING: bitfield op scheduling and scratch regs; (s8)0 is constant-folded (orig keeps sll/sra); 0.4f passed as int bits instead of lwc1/swc1
ZoomboxStruct* gczoombox_entrypoint_5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void (*arg4)(s32))
{
    ZoomboxLocalI* q;
    s8 v;
    s32 i;
    s32 flag;
    f32 t;

    q = (ZoomboxLocalI*)heap_alloc(0x1F8);
    q->unk171 = 0xB;
    q->unk16C = arg4;
    q->unk174 = 0;
    q->unk170 = 0;
    q->unk175 = 0;
    q->unk172 = arg1;
    q->unk177 = 0x20;
    q->unk130 = 0;
    q->unk13A = 0;
    q->unk13C = -1;
    q->unk176 = arg2;
    for (i = 0; i < 8; i++) {
        q->unk17C[i] = 0;
    }
    q->b19 = 0;
    q->unk19E = 0;
    q->unk19D = 0;
    q->unk19C = 0;
    q->unk1A0 = 0;
    q->unk1AC = 0xFF;
    q->unk1BC = 0xFF;
    q->unk1B4 = 0xFF;
    q->unk1B5 = 0xFF;
    q->unk1B6 = 0xFF;
    q->b24 = arg3 & 1;
    q->b9 = 0;
    q->b8 = 1;
    q->b7 = 1;
    q->unk179 = 0;
    q->unk1E8 = 0.0f;
    if (q->b24 != 0) {
        q->unk1B2 = 0x104;
        q->unk1AE = 0x190;
    } else {
        q->unk1B2 = 0x2C;
        q->unk1AE = -0x60;
    }
    v = 0;
    t = (f32)v;
    q->unk1A4 = 0.0f;
    q->unk1A8 = 0.0f;
    q->unk1CF = v;
    q->unk1D0 = v;
    q->unk1C4 = t;
    q->unk1D2 = 0;
    q->unk1E0 = 0.0f;
    q->unk1D4 = 0.0f;
    q->unk1B0 = arg0;
    q->unk1DC = 1.0f;
    q->unk1CE = (s32)t;
    q->b1 = func_800E6A00() & 1;
    q->b13 = 0;
    flag = q->b13;
    q->b14 = flag;
    q->b15 = flag;
    q->b16 = flag;
    q->b17 = flag;
    q->b20 = flag;
    q->b21 = flag;
    q->b22 = flag;
    q->b23 = flag;
    q->b25 = flag;
    q->b26 = flag;
    q->b27 = flag;
    q->b28 = flag;
    q->b29 = flag;
    q->b30 = flag;
    q->b31 = flag;
    q->b0 = 0;
    q->b18 = 1;
    q->b11 = q->b18;
    q->b6 = 0;
    q->b5 = 0;
    q->b4 = 0;
    q->b3 = 0;
    func_80802B94_gczoombox((ZoomboxStruct*)q, arg1);
    q->b2 = 1;
    q->unk1EC = 0.0f;
    q->unk1F4 = 1.0f;
    gczoombox_entrypoint_20((ZoomboxStruct*)q, 15.0f, 5, 2, 0x3ECCCCCD, 0, 0);
    _gczoomboxdata_entrypoint_2(arg1, &q->unk1B7, &q->unk1B8);
    q->unk1BA = 0;
    q->unk1B9 = q->unk1BA;
    q->unk142 = 0;
    q->unk1C0 = 1.0f;
    func_80802C80_gczoombox((ZoomboxStruct*)q, arg1);
    gczoombox_entrypoint_30((ZoomboxStruct*)q, 0x4650);
    func_808001D4_gczoombox((char*)q, 0x30);
    func_808001D4_gczoombox((char*)q + 0x30, 0x30);
    func_808001D4_gczoombox((char*)q + 0xC0, 0x30);
    func_808001D4_gczoombox((char*)q + 0xF0, 0x40);
    return (ZoomboxStruct*)q;
}
#endif

s32 gczoombox_entrypoint_6(ZoomboxStruct* arg0) {
    return arg0->unk178;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_7.s")
#else
// NONMATCHING: same stores and counts (copy of the first n words, then groups of 4, then zero-fill to 8); loops have a different shape and register layout (extra slti hoisted, pointer offsets)
s32 gczoombox_entrypoint_7(ZoomboxStruct* arg0, s32 arg1, s32* arg2)
{
    s32 i;
    s32 n;
    s32* dst;
    s32* p;
    s32* q;
    s32* end;

    if ((arg0->unk177 & 4) == 0 && arg2 != NULL && arg1 != 0) {
        arg0->unk175 = 0;
        arg0->unk174 = arg1;
        dst = (s32*)((u8*)arg0 + 0x17C);
        if (arg1 > 0) {
            n = arg1 & 3;
            i = 0;
            if (n != 0) {
                do {
                    dst[i] = arg2[i];
                    i++;
                } while (i != n);
            }
            if (i != arg1) {
                p = arg2 + i;
                q = dst + i;
                end = arg2 + arg1;
                do {
                    q[0] = p[0];
                    q[1] = p[1];
                    q[2] = p[2];
                    q[3] = p[3];
                    p += 4;
                    q += 4;
                } while (p != end);
            }
        }
        if (arg1 < 8) {
            n = (8 - arg1) & 3;
            i = arg1;
            if (n != 0) {
                do {
                    dst[i] = 0;
                    i++;
                } while (i != arg1 + n);
            }
            if (i != 8) {
                do {
                    dst[i] = 0;
                    dst[i + 1] = 0;
                    dst[i + 2] = 0;
                    dst[i + 3] = 0;
                    i += 4;
                } while (i != 8);
            }
        }
        arg0->unk177 = arg0->unk177 | 4;
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_8.s")
#else
// NONMATCHING: same calls/stores; original keeps arg1 in a3 and returns the call result
// directly, mine uses a ret local (extra move v1/v0) and a branch-likely for the first test
s32 gczoombox_entrypoint_8(ZoomboxStruct* arg0, s32 arg1)
{
    s32 sp1C;
    s32 ret;

    ret = 0;
    if (!(arg0->unk177 & 4)) {
        if (arg1 != 0) {
            sp1C = arg1;
            ret = gczoombox_entrypoint_7(arg0, 1, &sp1C);
        }
    }
    return ret;
}
#endif

void gczoombox_entrypoint_9(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 1);
}

void gczoombox_entrypoint_10(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x10);
}

void gczoombox_entrypoint_11(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 2);
}

void gczoombox_entrypoint_12(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 8);
}

void gczoombox_entrypoint_13(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x20);
}

void gczoombox_entrypoint_14(ZoomboxStruct* arg0) {
    s32 var_v0;
    var_v0 = 0;
    for (var_v0 = 0; var_v0 < 8; var_v0++)
    {
        arg0->unk17C[var_v0] = 0;
    }
    arg0->unk174 = 0;
    arg0->unk175 = 0;
    arg0->unk177 = (u8)(arg0->unk177 & 0xFB);
}

void gczoombox_entrypoint_15(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFE);
}

void gczoombox_entrypoint_16(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xEF);
}
void gczoombox_entrypoint_17(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFD);
}

void gczoombox_entrypoint_18(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xF7);
}

void gczoombox_entrypoint_19(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xDF);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_20.s")
#else
// NONMATCHING: jalr through a cast for func_80800358 (same target), the 1D8 divide scheduled before the stores, a second lbu of 1E6 per flag
void gczoombox_entrypoint_20(ZoomboxStruct* arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    if (arg0 != NULL) {
        *(u8*)((u8*)arg0 + 0x1CC) = arg2;
        *(u8*)((u8*)arg0 + 0x1CD) = arg3;
        arg0->unk1D8 = 1.0f / arg1;
        ((void (*)(ZoomboxStruct*, s32))func_80800358_gczoombox)(arg0, arg4);
        if (arg5 != 0) {
            *(u8*)((u8*)arg0 + 0x1E6) |= 0x10;
        } else {
            *(u8*)((u8*)arg0 + 0x1E6) &= 0xEF;
        }
        if (arg6 != 0) {
            *(u8*)((u8*)arg0 + 0x1E6) |= 4;
        } else {
            *(u8*)((u8*)arg0 + 0x1E6) &= 0xFB;
        }
    }
}
#endif

void gczoombox_entrypoint_21(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_18 = 1;
        return;
    }
    arg0->unk1E4_18 = 0;
}

u32 gczoombox_entrypoint_22(ZoomboxStruct* arg0) {
    return arg0->unk1E4_18;
}

void gczoombox_entrypoint_23(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (arg1 != 0) {
            arg0->unk1E4_11 = 1;
            return;
        }
        arg0->unk1E4_11 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_24.s")
#else
// NONMATCHING: identical instructions, scratch registers one number lower (t6/t7/t8/t9 vs t7/t8/t9/t0)
void gczoombox_entrypoint_24(ZoomboxStruct* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        *(u8*)((u8*)arg0 + 0x1E6) |= 1;
    }
    else
    {
        *(u8*)((u8*)arg0 + 0x1E6) &= ~1;
    }
    func_80802BF4_gczoombox(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_25.s")
#else
// NONMATCHING: identical instructions, scratch registers one number lower (t6/t7/t8/t9 vs t7/t8/t9/t0)
void gczoombox_entrypoint_25(ZoomboxStruct* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        *(u8*)((u8*)arg0 + 0x1E7) |= 1;
    }
    else
    {
        *(u8*)((u8*)arg0 + 0x1E7) &= ~1;
    }
    func_80802BF4_gczoombox(arg0);
}
#endif

typedef struct {
    u8 pad0[0x1AE];
    s16 unk1AE;
    s16 unk1B0;
    s16 unk1B2;
    u8 pad1B4[0x28];
    f32 unk1DC;
    f32 unk1E0;
    u8 unk1E4;
    u8 unk1E5;
    u8 unk1E6;
    u8 unk1E7;
    f32 unk1E8;
    f32 unk1EC;
    f32 unk1F0;
    f32 unk1F4;
} ZoomboxLocalC;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_26.s")
#else
// NONMATCHING: same loads/stores/arith; only scratch-register colouring (t6/t4/t5 vs t7/t5/t6)
// and the clear is spelled `andi 0xFF7F` by the original, `andi 0x7F` by mine (same result on a byte)
void gczoombox_entrypoint_26(ZoomboxStruct* arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    ZoomboxLocalC* p = (ZoomboxLocalC*)arg0;

    if (arg0 != NULL) {
        if ((p->unk1E4 & 1) != 0) {
            p->unk1B2 = 0x130 - arg1;
            p->unk1AE = 0x1BC - arg1;
        } else {
            p->unk1B2 = arg1;
            p->unk1AE = arg1 - 0x8C;
        }
        p->unk1DC = arg2;
        p->unk1F4 = arg3;
        if (arg4 != 0) {
            p->unk1E6 |= 0x80;
        } else {
            p->unk1E6 &= 0x7F;
        }
    }
}
#endif

void gczoombox_entrypoint_27(ZoomboxStruct* arg0, s16* arg1)
{
    if (arg0 != NULL)
    {
        arg0->unk1B4 = (s8)arg1[0];
        arg0->unk1B5 = (s8)arg1[1];
        arg0->unk1B6 = (s8)arg1[2];
    }
}

void gczoombox_entrypoint_28(ZoomboxStruct* arg0, s16 arg1) {
    if (arg0 != NULL) {
        arg0->unk1BC = arg1;
    }
}

s32 gczoombox_entrypoint_29(ZoomboxStruct* arg0) {
    if (arg0 == NULL) {
        return 0xFF;
    }
    return arg0->unk1BC;
}

void gczoombox_entrypoint_30(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->unk16A = arg1;
    }
}

void gczoombox_entrypoint_31(ZoomboxStruct* arg0) {
    arg0->unk177 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_32.s")
#else
// NONMATCHING: same calls, stores and branches; the flag bits are written as one mask each (the original's shift-by-zero folds), v is spilled and reloaded around the calls, branch shape differs
s32 gczoombox_entrypoint_32(ZoomboxStruct* arg0)
{
    s32 v;

    if (arg0 == NULL) {
        return 0;
    }
    v = arg0->unk171;
    if (v == 0 || v == 11 || v == 9) {
        return 0;
    }
    func_808001D4_gczoombox((char*)arg0 + 0xC0, 0x30);
    func_808001D4_gczoombox((char*)arg0, 0x30);
    func_808001D4_gczoombox((char*)arg0 + 0x30, 0x30);
    *(u8*)((u8*)arg0 + 0x1E5) &= 0x7F;
    *(u8*)((u8*)arg0 + 0x1E4) &= 0x13;
    *(u8*)((u8*)arg0 + 0x19D) = 0;
    *(s32*)((u8*)arg0 + 0x1A0) = 0;
    if (v == 10 || v == 1 || v == 2 || v == 3 || v == 4) {
        arg0->unk171 = 10;
        arg0->unk170 = 3;
    }
    gczoombox_entrypoint_14(arg0);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_33.s")
#else
// NONMATCHING: branch-likely (bnel) for the 6-compare and a reloaded byte in v1 instead of v0, andi 0xfe for 0xfffe (same byte)
s32 gczoombox_entrypoint_33(ZoomboxStruct* arg0)
{
    u8 v;

    if (arg0 == NULL) {
        return 0;
    }
    v = arg0->unk171;
    if (v == 0 || v == 7 || v == 9) {
        return 0;
    }
    if (v == 6 && arg0->unk170 == 4) {
        return 0;
    }
    if (v == 8) {
        arg0->unk171 = 6;
        *(u8*)((u8*)arg0 + 0x1E5) &= 0xFE;
    } else if (v != 6) {
        func_808004D0_gczoombox(arg0);
    }
    gczoombox_entrypoint_14(arg0);
    gczoombox_entrypoint_17(arg0);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_34.s")
#else
// NONMATCHING: same calls/constants; mine fills the delay slots with branch-likely (beqzl/beql)
// and orders `sw ra` before `beqz a0`, original has plain branches and uses v1 for the result
s32 gczoombox_entrypoint_34(ZoomboxStruct* arg0)
{
    s32 ret;
    s32 st;

    ret = 0;
    if (arg0 != NULL) {
        st = arg0->unk171;
        if (st != 0 && st != 7 && st != 9) {
            gczoombox_entrypoint_10(arg0);
            gczoombox_entrypoint_13(arg0);
            func_808004D0_gczoombox(arg0);
            ret = 1;
        }
    }
    return ret;
}
#endif

void gczoombox_entrypoint_35(ZoomboxStruct* arg0, Unk80132ED0* arg1, s16 arg2, s32 arg3) {
    arg0->unk130 = arg1;
    arg0->unk13A = arg2;
    arg0->unk13C = arg3;
    func_800EC370(arg1, arg0->unk134);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_36.s")
#else
// NONMATCHING: no spill of arg1, operand order of the 172 compare swapped, andi 0xbf for 0xffbf (same byte), sb of 1E6 scheduled before sh of 172
void gczoombox_entrypoint_36(ZoomboxStruct* arg0, s32 arg1)
{
    s16 v;

    v = (s16)arg1;
    if (v != arg0->unk172) {
        arg0->unk140 = 0;
        func_808000C4_gczoombox(arg0);
        func_80802B94_gczoombox(arg0, v);
        _gczoomboxdata_entrypoint_2(v, (u8*)arg0 + 0x1B7, (u8*)arg0 + 0x1B8);
        func_80800000_gczoombox(arg0);
        func_80802C80_gczoombox(arg0, v);
        *(u8*)((u8*)arg0 + 0x1E6) &= 0xBF;
        *(u8*)((u8*)arg0 + 0x1E6) &= 0xDF;
        arg0->unk172 = v;
        *(f32*)((u8*)arg0 + 0x1C0) = 1.0f;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_37.s")
#else
// NONMATCHING: same calls, stores and branches; the arg1 spill is absent, the early-out test is a bne and the scratch registers differ (s1/v0/v1 vs t6/t7/t8)
s32 gczoombox_entrypoint_37(ZoomboxStruct* arg0, s32 arg1)
{
    s16 v;
    u8 st;
    u16 w;
    s8 b7;
    s8 b8;

    v = (s16)arg1;
    if (arg0 == NULL || v == arg0->unk172) {
        return 0;
    }
    st = arg0->unk171;
    if (st != 6 && st != 10 && st != 11 && st != 9) {
        return 0;
    }
    if (st == 11 || st == 9) {
        gczoombox_entrypoint_36(arg0, v);
        return 1;
    }
    if (arg0->unk142 != 0) {
        arg0->unk142 = 0;
    }
    w = arg0->unk140;
    if (w != 0) {
        arg0->unk142 = w;
    }
    b7 = *(s8*)((u8*)arg0 + 0x1B7);
    b8 = *(s8*)((u8*)arg0 + 0x1B8);
    *(s8*)((u8*)arg0 + 0x1B9) = b7;
    *(s8*)((u8*)arg0 + 0x1BA) = b8;
    func_80802B94_gczoombox(arg0, v);
    _gczoomboxdata_entrypoint_2(v, (u8*)arg0 + 0x1B7, (u8*)arg0 + 0x1B8);
    func_80800000_gczoombox(arg0);
    func_80802C80_gczoombox(arg0, v);
    *(u8*)((u8*)arg0 + 0x1E6) |= 0x40;
    *(u8*)((u8*)arg0 + 0x1E6) |= 0x20;
    arg0->unk172 = v;
    *(f32*)((u8*)arg0 + 0x1C0) = 1.0f;
    return 1;
}
#endif

void gczoombox_entrypoint_38(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->unk1B0 = arg1;
        func_80800294_gczoombox(arg0, arg1);
    }
}

int gczoombox_entrypoint_39(ZoomboxStruct* arg0) {
    return arg0 != NULL && arg0->unk171 == 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoombox/gczoombox_entrypoint_40.s")
#else
// NONMATCHING: same tests, copies, stores and call order; branch shape and scratch registers differ (branch-likely and delay-slot fills), flag bytes written as read-modify-write
void gczoombox_entrypoint_40(ZoomboxStruct* arg0, s32 arg1)
{
    u8 b1[0x30];
    u8 b2[0x30];
    u32 w;

    if (arg0 == NULL) {
        return;
    }
    w = *(u32*)((u8*)arg0 + 0x1E4);
    if (w & 0x40000000) {
        if (arg1 == 0) {
            if (w & 8) {
                if (*(u8*)arg0 == 0xFD) {
                    *((u8*)arg0 + 1) = 0x6C;
                }
                *((u8*)arg0 + 0x1E7) &= 0xF7;
                w = *(u32*)((u8*)arg0 + 0x1E4);
            }
        } else if (!(w & 8)) {
            if (*(u8*)arg0 == 0xFD) {
                *((u8*)arg0 + 1) = 0x68;
            } else {
                func_8080014C_gczoombox((u8*)arg0, b2, 0, 0x30);
                *((u8*)arg0) = 0xFD;
                *((u8*)arg0 + 1) = 0x68;
                func_8080014C_gczoombox(b2, (u8*)arg0 + 2, 0, 0x2E);
            }
            *((u8*)arg0 + 0x1E7) |= 8;
            w = *(u32*)((u8*)arg0 + 0x1E4);
        }
    }
    if (w & 0x20000000) {
        if (arg1 != 0) {
            if (*((u8*)arg0 + 0x30) != 0xFD) {
                func_8080014C_gczoombox((u8*)arg0 + 0x30, b1, 0, 0x30);
                *((u8*)arg0 + 0x30) = 0xFD;
                *((u8*)arg0 + 0x31) = 0x68;
                func_8080014C_gczoombox(b1, (u8*)arg0 + 0x32, 0, 0x2E);
            } else {
                *((u8*)arg0 + 0x31) = 0x68;
            }
            *((u8*)arg0 + 0x1E7) |= 8;
        } else {
            if (*((u8*)arg0 + 0x30) == 0xFD) {
                *((u8*)arg0 + 0x31) = 0x6C;
            }
            *((u8*)arg0 + 0x1E7) &= 0xF7;
        }
    }
}
#endif

void gczoombox_entrypoint_41(ZoomboxStruct* arg0, f32 arg1) {
    arg0->unk1D8 = (f32)(1.0f / arg1);
}

void gczoombox_entrypoint_42(ZoomboxStruct* arg0, f32 arg1) {
    func_80800358_gczoombox(arg0, arg1);
}

void gczoombox_entrypoint_43(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_6 = 1;
        return;
    }
    arg0->unk1E4_6 = 0;
}

void gczoombox_entrypoint_44(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_5 = 1;
        return;
    }
    arg0->unk1E4_5 = 0;
}

void gczoombox_entrypoint_45(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_4 = 1;
        return;
    }
    arg0->unk1E4_4 = 0;
}
