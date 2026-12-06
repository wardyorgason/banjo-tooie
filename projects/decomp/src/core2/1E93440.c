#include "core2/1E93440.h"
#include "core2/1EC8070.h"
void *asset_load(s32 a0);
s32 func_800D738C(s32);

s32 func_800AF5A0(void *);
void func_800B4790(s32);
void func_800B9B50(unkStruct800BA198 *, s32);
f32 rand_fBounded(f32, f32);
s32 func_800B5698(s16 *);
void func_800BA54C(unkStruct800BA198 *, s32);
void *heap_alloc(s32 size);
void rare_memset(void *dst, u8 value, int length);
void func_800BA4C4(unkStruct800BA198 *, f32);
void func_800BA554(unkStruct800BA198 *, f32, f32);
void func_800BA894(unkStruct800BA198 *, f32, f32);

void ml_vec3s_assign_value(s16 *dst, s16 arg1, s16 arg2, s16 arg3);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
void func_800F31EC(u8 *, s32, s32, s32);
void func_800F31FC(u8 *, s32, s32, s32, s32);
extern f32 D_8012579C;
extern f32 D_801257A0;

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x3C - 0xA];
} Unk800BA5D0Elem;


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E93440/func_800B9B50.s")
#else
// NONMATCHING: s3/s4/s5 register assignment, frame 184 vs 192, swc1 of sp5C scheduled before the 2nd rand_fBounded, li a3,0 vs mfc1 a3
typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 unk20[3];
    /* 0x26 */ s16 unk26[3];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
} Ds3Particle;

f32 rand_f(void);
void func_800EFE50(f32 *, f32 *, f32 *, f32);
extern f32 D_801256C0;
extern f32 D_801256C4;
extern f32 D_801256C8;
s32 ml_vec3s_is_equal(s16 *, s16 *);
s32 ml_normalizeAngle_i(s32);

void func_800B9B50(unkStruct800BA198 *arg0, s32 arg1)
{
    Ds3Particle *q;
    s32 i;
    f32 spB0[3];
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    f32 sp68[3];
    f32 sp60;
    f32 sp5C;
    s32 a;
    s32 b;
    s32 c;

    q = (Ds3Particle *)arg1;
    for (i = 0; i < 3; i++) {
        q->unk0[i] = rand_iBounded(arg0->unk34[i], arg0->unk3A[i]);
    }
    q->unk38 = (u16)arg0->unkA8;
    if (arg0->unk18 == 0.0f) {
        q->unkC = 1.0f;
    } else {
        q->unkC = 0;
    }
    q->unk2C = rand_fBounded((f32)arg0->unk84, (f32)arg0->unk86) * 256.0f;
    q->unk2E = rand_fBounded(arg0->unk78, arg0->unk7C) * 256.0f;
    switch (arg0->unk5) {
    case 0:
        if (arg0->unk0 & 0x40) {
            ml_vec3s_to_vec3f(spB0, &arg0->unk28);
            ml_vec3s_to_vec3f(spA4, &arg0->unk2E);
            func_800EFE50(sp98, spB0, spA4, rand_f());
            ml_vec3f_to_vec3s(q->unk6, sp98);
        } else {
            for (i = 0; i < 3; i++) {
                q->unk6[i] = arg0->unk12[i] + rand_iBounded((&arg0->unk28)[i], (&arg0->unk2E)[i]);
            }
        }
        break;
    case 1:
        ml_vec3s_to_vec3f(sp8C, arg0->unk12);
        sp5C = rand_fBounded(0.0f, D_801256C0);
        sp60 = rand_fBounded(0.0f, D_801256C4);
        ml_translateAngleDist_3D(sp8C, sp5C, sp60, (f32)rand_iBounded(arg0->unk28, arg0->unk2A));
        ml_vec3f_to_vec3s(q->unk6, sp8C);
        break;
    case 2:
        ml_vec3s_to_vec3f(sp80, arg0->unk12);
        sp60 = rand_fBounded(0.0f, D_801256C8);
        ml_translateAngleDist(sp80, sp60, (f32)rand_iBounded(arg0->unk28, arg0->unk2A));
        ml_vec3f_to_vec3s(q->unk6, sp80);
        q->unk6[1] += rand_iBounded(arg0->unk2E, arg0->unk2C);
        break;
    }
    q->unk30 = rand_iBounded(arg0->unk9A, arg0->unk9C);
    q->unk32 = q->unk30;
    if (arg0->unk9E == 0 && arg0->unkA0 == 0) {
        q->unk34 = 0;
    } else {
        q->unk34 = rand_iBounded(arg0->unk9E, arg0->unkA0) - q->unk32;
    }
    if (arg0->unk0 & 0x400) {
        for (i = 0; i < 3; i++) {
            q->unk10[i] = rand_fBounded(0.0f, 360.0f);
        }
    } else {
        ml_vec3f_assign_value(q->unk10, (f32)arg0->unk4C[0], (f32)arg0->unk4C[1], (f32)arg0->unk4C[2]);
    }
    for (i = 0; i < 3; i++) {
        q->unk20[i] = rand_iBounded(arg0->unk40[i], arg0->unk46[i]);
    }
    q->unk1C = 0.0f;
    q->unk36 = rand_iBounded(arg0->unkA2, arg0->unkA4) + 1;
    switch (arg0->unk4) {
    case 0:
        for (i = 0; i < 3; i++) {
            q->unk26[i] = rand_iBounded((&arg0->unkC4)[i], (&arg0->unkCA)[i]);
        }
        break;
    case 1:
        a = ml_normalizeAngle_i(arg0->unkCA - arg0->unkC8);
        a = ml_normalizeAngle_i(rand_iBounded(0, a) + arg0->unkC8);
        b = ml_normalizeAngle_i(arg0->unkC6 - arg0->unkC4);
        b = ml_normalizeAngle_i(rand_iBounded(0, b) + arg0->unkC4);
        c = rand_iBounded(arg0->unkCC, arg0->unkCE);
        func_800EF4E4(sp74, (f32)a, (f32)b, 0.0f, 0.0f, (f32)c);
        ml_vec3f_to_vec3s(q->unk26, sp74);
        break;
    case 2:
        if (!ml_vec3s_is_equal(q->unk6, &arg0->unkC8)) {
            if (arg0->unk0 & 0x8000) {
                sp68[0] = (f32)(arg0->unkC8 - q->unk6[0]);
                sp68[1] = (f32)(arg0->unkCA - q->unk6[1]);
                sp68[2] = (f32)(arg0->unkCC - q->unk6[2]);
            } else {
                sp68[0] = (f32)(q->unk6[0] - arg0->unkC8);
                sp68[1] = (f32)(q->unk6[1] - arg0->unkCA);
                sp68[2] = (f32)(q->unk6[2] - arg0->unkCC);
            }
            ml_vec3f_set_length(sp68, rand_fBounded((f32)arg0->unkC4, (f32)arg0->unkC6));
            ml_vec3f_to_vec3s(q->unk26, sp68);
        } else {
            q->unk26[2] = 0;
            q->unk26[0] = q->unk26[2];
            q->unk26[1] = rand_iBounded(arg0->unkC4, arg0->unkC6);
        }
        break;
    }
    q->unk39 |= 0x80;
    if (arg0->unk0 & 8) {
        arg0->unk52 = 0;
    }
    if (arg0->unk0 & 0x10) {
        arg0->unk53 = 0;
    }
}
#endif

s32 func_800BA198(unkStruct800BA198* arg0) {
    s32 temp_v1;
    if (arg0 != NULL) {
        temp_v1 = arg0->unk90;
        if (temp_v1 != 0) {
            return (s32) (temp_v1 - arg0->unk8C) / 60;
        }
    }
    return 0;
}

void func_800BA1D0(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    unkStruct800BA198 *p = (unkStruct800BA198 *)arg0;

    p->unk0 |= 0x40;
    ml_vec3f_to_vec3s(&p->unk28, arg1);
    ml_vec3f_to_vec3s(&p->unk2E, arg2);
    p->unk5 = 0;
    func_800BA22C(arg0, arg3);
}

void func_800BA22C(s32 arg0, s32 arg1) {
    unkStruct800BA198 *p = (unkStruct800BA198 *)arg0;
    s32 prev;

    while (arg1 > 0) {
        prev = p->unk90;
        if ((u32)prev < (u32)p->unk94) {
            p->unk90 = prev + 0x3C;
            func_800B9B50(p, prev);
        }
        arg1--;
    }
}

int func_800BA28C(unkStruct800BA198* arg0) {
    return (arg0->unk90 - arg0->unk8C) / 60 == 0 && arg0->unk7 == 2;
}

s32 func_800BA2C4(void) {
    heap_free();
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E93440/func_800BA2E8.s")
#else
// NONMATCHING: p->unk94 recomputes (p+len)+0xD4 (addu + addiu) instead of reusing v1=(p+0xD4); $t7 vs $t8
s32 func_800BA2E8(s32 arg0) {
    unkStruct800BA198 *p;
    s32 len;

    len = arg0 * 0x3C;
    p = heap_alloc(len + 0xD4);
    rare_memset(p, 0, len + 0xD4);
    p->unk7 = 2;
    p->unk83 = 0xFF;
    p->unk82 = 0xFF;
    p->unk81 = 0xFF;
    p->unk80 = 0xFF;
    p->unk1C = 1.0f;
    func_800BA4D0(p, -0x8000);
    func_800BA568(p, 0x7FFF);
    func_800BA894(p, 0.0f, 5.0f);
    func_800BA8F8(p, 0.0f, 5.0f);
    func_800BA4C4(p, 0.9f);
    func_800BA554(p, 1.0f, 1.0f);
    func_800BA7C4(p, 1.0f, 1.0f);
    p->unk8C = (s32)((u8 *)p + 0xD4);
    p->unk90 = (s32)((u8 *)p + 0xD4);
    p->unk94 = (s32)((u8 *)p + 0xD4) + len;
    p->unk52 = 1;
    p->unk53 = 1;
    return (s32)p;
}
#endif

void func_800BA3FC(s32 arg0, AssetId arg1) {
    unkStruct800BA198 *p = (unkStruct800BA198 *)arg0;

    if (arg1 != p->unk2) {
        p->unk2 = arg1;
        p->unkA = func_800D738C(arg1 & 0xFFFF);
        p->unkB = func_800AF5A0(asset_load(p->unk2));
    }
}

void func_800BA450(arg0, arg1, arg2, arg3, arg4, arg5, arg6)
    s32 arg0;
    s16 arg1;
    s16 arg2;
    s16 arg3;
    s16 arg4;
    s16 arg5;
    s16 arg6;
{
    ml_vec3s_assign_value(((unkStruct800BA198 *)arg0)->unk34, arg1, arg2, arg3);
    ml_vec3s_assign_value(((unkStruct800BA198 *)arg0)->unk3A, arg4, arg5, arg6);
}

void func_800BA4B0(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unk83 = arg1;
}

void func_800BA4B8(unkStruct800BA198* arg0, s32 arg1, s32 arg2) {
    arg0->unkAA = arg1;
    arg0->unkBC = arg2;
}

void func_800BA4C4(unkStruct800BA198* arg0, f32 arg1) {
    arg0->unkB0 = arg1;
}

void func_800BA4D0(arg0, arg1)
    unkStruct800BA198 *arg0;
    s16 arg1;
{
    s16 sp1E;

    if (func_800B5698(&sp1E)) {
        if (arg1 < sp1E) {
            arg1 = sp1E;
        }
        if (arg0->unkA8 == 0) {
            func_800BA54C(arg0, 2);
        }
    }
    arg0->unkAC = arg1;
}

void func_800BA544(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unkC0 = arg1;
}

void func_800BA54C(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unkA8 = arg1;
}

void func_800BA554(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unkB4 = arg1;
    arg0->unkB8 = arg2;
}

void func_800BA568(unkStruct800BA198* arg0, s16 arg1) {
    arg0->unkAE = arg1;
}

void func_800BA574(unkStruct800BA198 *arg0, s16 *arg1) {
    ml_vec3s_copy(arg0->unkC, arg1);
}

void func_800BA594(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk18 = arg1;
    arg0->unk1C = arg2;
}

void func_800BA5A8(s16* arg0, s32 arg1) {
    *arg0 = arg1;
}

void func_800BA5B0(unkStruct800BA198* arg0, s32 arg1, s32 arg2) {
    arg0->unk84 = arg1;
    arg0->unk86 = arg2;
}

void func_800BA5BC(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk78 = arg1;
    arg0->unk7C = arg2;
}

void func_800BA5D0(s32 arg0, s16 arg1) {
    Unk800BA5D0Elem *p;

    ((unkStruct800BA198 *)arg0)->unk12[1] = arg1;
    for (p = (Unk800BA5D0Elem *)((unkStruct800BA198 *)arg0)->unk8C; p < (Unk800BA5D0Elem *)((unkStruct800BA198 *)arg0)->unk90; p++) {
        p->unk8 = arg1;
    }
}

void func_800BA610(unkStruct800BA198 *arg0, s16 arg1, s16 arg2) {
    ml_vec3s_assign_value(arg0->unk34, 0, arg1, 0);
    ml_vec3s_assign_value(arg0->unk3A, 0, arg2, 0);
}

void func_800BA660(unkStruct800BA198* arg0, s32 arg1, s16 arg2) {
    arg0->unk88 = arg1;
    arg0->unk98 = arg2;
}

void func_800BA670(unkStruct800BA198* arg0, s32 arg1) {
    if (arg1 != arg0->unk2) {
        arg0->unk2 = arg1;
        arg0->unkA = func_800D738C(arg1 & 0xFFFF);
    }
}

void func_800BA6B0(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    ((unkStruct800BA198 *)arg0)->unk5 = 0;
    ml_vec3s_assign_value(&((unkStruct800BA198 *)arg0)->unk28, arg1, arg2, arg3);
    ml_vec3s_assign_value(&((unkStruct800BA198 *)arg0)->unk2E, arg4, arg5, arg6);
}

void func_800BA714(unkStruct800BA198* arg0, s16 arg1, s16 arg2) {
    arg0->unk5 = 1;
    arg0->unk28 = arg1;
    arg0->unk2A = arg2;
}

void func_800BA730(unkStruct800BA198* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk5 = 2;
    arg0->unk28 = arg1;
    arg0->unk2A = arg2;
    arg0->unk2C = arg3;
    arg0->unk2E = arg4;
}

void func_800BA75C(s32 arg0, f32 *arg1) {
    ml_vec3f_to_vec3s(((unkStruct800BA198 *)arg0)->unk12, arg1);
}

void func_800BA77C(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    ml_vec3s_assign_value(((unkStruct800BA198 *)arg0)->unk4C, arg1, arg2, arg3);
}

void func_800BA7C4(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk9A = (s16) (s32) (arg1 * 256.0f);
    arg0->unk9C = (s16) (s32) (arg2 * 256.0f);
}

void func_800BA7FC(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk9E = (s16) (s32) (arg1 * 256.0f);
    arg0->unkA0 = (s16) (s32) (arg2 * 256.0f);
}

void func_800BA834(unkStruct800BA198 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    ml_vec3s_assign_value(arg0->unk40, arg1, arg2, arg3);
    ml_vec3s_assign_value(arg0->unk46, arg4, arg5, arg6);
}

void func_800BA894(unkStruct800BA198 *arg0, f32 arg1, f32 arg2) {
    arg0->unk54 = arg1;
    arg0->unk58 = arg2;
    if ((arg0->unk20 == 0.0f) || (arg2 < arg0->unk20)) {
        arg0->unk20 = rand_fBounded(arg0->unk54, arg0->unk58);
    }
}

void func_800BA8F8(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unkA2 = (s16) (s32) (arg1 * 256.0f);
    arg0->unkA4 = (s16) (s32) (arg2 * 256.0f);
}

void func_800BA930(unkStruct800BA198 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    arg0->unk4 = 0;
    ml_vec3s_assign_value(&arg0->unkC4, arg1, arg2, arg3);
    ml_vec3s_assign_value(&arg0->unkCA, arg4, arg5, arg6);
}

void func_800BA994(unkStruct800BA198* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    arg0->unk4 = 1;
    arg0->unkC4 = ml_normalizeAngle_f((f32)arg2);
    arg0->unkC6 = ml_normalizeAngle_f((f32)arg5);
    arg0->unkC8 = ml_normalizeAngle_f((f32)arg1);
    arg0->unkCA = ml_normalizeAngle_f((f32)arg4);
    arg0->unkCC = arg3;
    arg0->unkCE = arg6;
}

void func_800BAA60(unkStruct800BA198* arg0, f32* arg1, s16 arg2, s16 arg3)
{
    arg0->unk4 = 2;
    arg0->unkC4 = arg2;
    arg0->unkC6 = arg3;
    ml_vec3f_to_vec3s(&arg0->unkC8, arg1);
}

void func_800BAA9C(unkStruct800BA198 *arg0, f32 arg1) {
    func_800BA7C4(arg0, arg1, arg1);
    func_800BA7FC(arg0, arg1, arg1);
}

void func_800BAAE4(unkStruct800BA198 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    ml_vec3f_assign_value(arg0->unk6C, arg1, arg2, arg3);
}

void func_800BAB1C(unkStruct800BA198 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    ml_vec3f_assign_value(arg0->unk60, arg1, arg2, arg3);
}

void func_800BAB54(unkStruct800BA198 *arg0, f32 arg1) {
    arg0->unk5C = arg1;
}

void func_800BAB60(s32 arg0) {
    func_800F2EA0(arg0 + 0x80);
}

void func_800BAB80(s32 arg0, s32* arg1) {
	func_800F2EBC(arg0 + 0x80, arg1);
}

void func_800BABA0(unkStruct800BA198* arg0, f32 arg1) {
    arg0->unk7 = 0;
    arg0->unk24 = arg1;
}

void func_800BABB0(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E93440/func_800BABB8.s")
#else
// NONMATCHING: core2 jump-table function kept as a block (see notes/coreJT.md). Register allocation, frame
// layout (0x188), instruction scheduling and branch-likely forms differ. Same call list in the same order,
// every store at the same offset/width, and all 52 switch cases in the original's table order.
s32 func_800BABB8(s32 arg0p, f32 arg1[3], f32 arg2[3], f32 arg3, s32 *arg4) {
    unkStruct800BA198 *p;
    s16 *s0;
    s32 v;
    s32 hi;
    s32 i;
    s32 pending;
    s32 r;
    f32 scale;
    f32 a, b, c, d, e, f, g;

    pending = 0;
    p = (unkStruct800BA198 *)arg0p;
    if (arg0p != 0) {
        if (arg1 != NULL) {
            ml_vec3f_to_vec3s(p->unk12, arg1);
        }
    }
    s0 = (s16 *)arg4;
    if (s0 == NULL) {
        return arg0p;
    }
    scale = 1.0f;
    v = *s0++;
    while (v != 0) {
        hi = (v & 0xFF00) >> 8;
        switch ((v & 0xFF) - 1) {
        case 0:
            for (i = 0; i < 3; i++) {
                p->unk34[i] = (s16)((f32)s0[i] * scale);
                p->unk3A[i] = (s16)((f32)s0[i + 3] * scale);
            }
            s0 += 6;
            break;
        case 1:
            p->unk83 = hi;
            break;
        case 2:
            p->unkAA = s0[0];
            p->unkBC = s0[1];
            s0 += 2;
            break;
        case 3:
            p->unkB0 = (f32)s0[0] * 0.00390625f;
            s0++;
            break;
        case 4:
            p->unkAC = s0[0];
            s0++;
            break;
        case 5:
            p->unkAC = (s16)((f32)s0[0] + arg1[1]);
            s0++;
            break;
        case 6:
            p->unkA8 = s0[0];
            s0++;
            break;
        case 7:
            p->unkB4 = (f32)s0[0] * 0.00390625f;
            p->unkB8 = (f32)s0[1] * 0.00390625f;
            s0 += 2;
            break;
        case 8:
            p->unkAE = s0[0];
            s0++;
            break;
        case 9:
            for (i = 0; i < 3; i++) {
                ((s16 *)&p->unk28)[i] = (s16)((f32)s0[i] * arg3);
                ((s16 *)&p->unk2E)[i] = (s16)((f32)s0[i + 3] * arg3);
            }
            s0 += 6;
            p->unk5 = 0;
            break;
        case 10:
            p->unk5 = 2;
            p->unk28 = (s16)((f32)s0[0] * arg3);
            p->unk2A = (s16)((f32)s0[1] * arg3);
            p->unk2C = (s16)((f32)s0[2] * arg3);
            p->unk2E = (s16)((f32)s0[3] * arg3);
            s0 += 4;
            break;
        case 11:
            p->unk5 = 0;
            a = (f32)s0[0] * arg3;
            s0++;
            ml_vec3s_assign_value(&p->unk28, (s16)-a, (s16)-a, (s16)-a);
            ml_vec3s_assign_value(&p->unk2E, (s16)a, (s16)a, (s16)a);
            break;
        case 12:
            v = (s16)((f32)s0[0] * arg3);
            s0++;
            p->unk5 = 0;
            ml_vec3s_assign_value(&p->unk28, (s16)-v, 0, (s16)-v);
            ml_vec3s_assign_value(&p->unk2E, (s16)v, (s16)v, (s16)v);
            break;
        case 13:
            p->unk5 = 1;
            p->unk28 = (s16)((f32)s0[0] * arg3);
            p->unk2A = (s16)((f32)s0[1] * arg3);
            s0 += 2;
            break;
        case 14:
            p->unk7 = 1;
            p->unk20 = rand_fBounded(p->unk54, p->unk58);
            break;
        case 15:
            p = (unkStruct800BA198 *)func_800B53A4(hi);
            if (arg1 != NULL) {
                ml_vec3f_to_vec3s(p->unk12, arg1);
            }
            break;
        case 16:
            pending = hi;
            p = (unkStruct800BA198 *)func_800B53A4(hi);
            if (arg1 != NULL) {
                ml_vec3f_to_vec3s(p->unk12, arg1);
            }
            break;
        case 17:
            ml_vec3s_assign_value(p->unkC, s0[0], s0[1], s0[2]);
            s0 += 3;
            s0 += 3;
            break;
        case 18:
            if (hi != 0) {
                scale = arg3;
            } else {
                scale = 1.0f;
            }
            break;
        case 19:
            p->unk0 = 0x586;
            p->unkA8 = 4;
            p->unkA2 = 0x300;
            p->unkA4 = 0x400;
            p->unkB0 = D_8012579C;
            p->unk18 = 0.0f;
            p->unk1C = D_801257A0;
            ml_vec3s_assign_value(&p->unk40, 0xC8, 0, 0xC8);
            ml_vec3s_assign_value(&p->unk46, 0x190, 0, 0x190);
            ml_vec3s_assign_value(&p->unk34, 0, -0x3E8, 0);
            ml_vec3s_assign_value(&p->unk3A, 0, -0x320, 0);
            break;
        case 20:
            p->unk18 = (f32)s0[0] * 0.00390625f;
            p->unk1C = (f32)s0[1] * 0.00390625f;
            s0 += 2;
            break;
        case 21:
            p->unk0 = s0[0];
            s0++;
            break;
        case 22:
            c = (f32)s0[0] * 0.00390625f;
            s0++;
            if (rand_percentChance(c)) {
                p->unk0 |= 0x800;
            }
            break;
        case 23:
            p->unk86 = s0[1];
            p->unk84 = s0[0];
            p->unk78 = (f32)s0[2] * 0.00390625f;
            p->unk7C = (f32)s0[3] * 0.00390625f;
            s0 += 4;
            break;
        case 24:
            p->unk86 = s0[1];
            p->unk84 = s0[0];
            s0 += 2;
            break;
        case 25:
            func_800BA22C((s32)p, hi);
            break;
        case 26:
            ml_vec3s_assign_value(&p->unk34, 0, (s16)((f32)s0[0] * scale), 0);
            ml_vec3s_assign_value(&p->unk3A, 0, (s16)((f32)s0[1] * scale), 0);
            s0 += 2;
            break;
        case 27:
            p = (unkStruct800BA198 *)func_800BA2E8(hi);
            if (arg1 != NULL) {
                ml_vec3f_to_vec3s(p->unk12, arg1);
            }
            break;
        case 28:
            v = s0[0];
            s0++;
            if (v != p->unk2) {
                p->unk2 = v;
                r = func_800D738C(v & 0xFFFF);
                p->unkA = r;
                if ((r & 0xFF) == 7) {
                    p->unkB = func_800AF5A0(asset_load(p->unk2));
                }
            }
            break;
        case 29:
            a = rand_fBounded((f32)s0[0], (f32)s0[1]);
            s0 += 2;
            p->unk12[1] = p->unk12[1] + (s32)(arg3 * a);
            break;
        case 30:
            func_800F31EC((u8 *)p + 0x80, (u8)(s0[0] >> 8), s0[0] & 0xFF, (u8)(s0[1] >> 8));
            s0 += 2;
            break;
        case 31:
            func_800F31FC((u8 *)p + 0x80, (u8)(s0[0] >> 8), s0[0] & 0xFF, (u8)(s0[1] >> 8), s0[1] & 0xFF);
            s0 += 2;
            break;
        case 32:
            ml_vec3s_assign_value(&p->unk4C, s0[0], s0[1], s0[2]);
            s0 += 3;
            break;
        case 33:
            a = (f32)s0[0] * 0.00390625f;
            b = (f32)s0[1] * 0.00390625f;
            c = (f32)s0[2] * 0.00390625f;
            d = (f32)s0[3] * 0.00390625f;
            s0 += 4;
            p->unk9A = (s16)(a * arg3 * 256.0f);
            p->unk9C = (s16)(b * arg3 * 256.0f);
            p->unk9E = (s16)(c * arg3 * 256.0f);
            p->unkA0 = (s16)(d * arg3 * 256.0f);
            break;
        case 34:
            v = (s16)((f32)s0[0] * 0.00390625f * arg3 * 256.0f);
            s0++;
            p->unk9A = v;
            p->unk9C = v;
            p->unk9E = v;
            p->unkA0 = v;
            break;
        case 35:
            p->unk9A = (s16)((f32)s0[0] * 0.00390625f * arg3 * 256.0f);
            p->unk9C = (s16)((f32)s0[1] * 0.00390625f * arg3 * 256.0f);
            s0 += 2;
            break;
        case 36:
            p->unk9E = (s16)((f32)s0[0] * 0.00390625f * arg3 * 256.0f);
            p->unkA0 = (s16)((f32)s0[1] * 0.00390625f * arg3 * 256.0f);
            s0 += 2;
            break;
        case 37:
            ml_vec3s_assign_value(&p->unk40, s0[0], s0[1], s0[2]);
            ml_vec3s_assign_value(&p->unk46, s0[3], s0[4], s0[5]);
            s0 += 6;
            break;
        case 38:
            ml_vec3s_assign_value(&p->unk40, s0[0], 0, s0[1]);
            ml_vec3s_assign_value(&p->unk46, s0[2], 0, s0[3]);
            s0 += 4;
            break;
        case 39:
            func_800BABA0(p, (f32)s0[0] * 0.00390625f);
            s0++;
            break;
        case 40:
            func_800B5534((s32)p);
            break;
        case 41:
            a = (f32)s0[0] * 0.00390625f;
            b = (f32)s0[1] * 0.00390625f;
            c = (f32)s0[2] * 0.00390625f;
            d = (f32)s0[3] * 0.00390625f;
            s0 += 4;
            p->unk54 = a;
            p->unk58 = b;
            if (p->unk20 == 0.0f || b < p->unk20) {
                p->unk20 = rand_fBounded(a, b);
            }
            p->unkA2 = (s16)(c * 256.0f);
            p->unkA4 = (s16)(d * 256.0f);
            break;
        case 42:
            p->unkA2 = (s16)((f32)s0[0] * 0.00390625f * 256.0f);
            p->unkA4 = (s16)((f32)s0[1] * 0.00390625f * 256.0f);
            s0 += 2;
            break;
        case 43:
            p->unk4 = 0;
            p->unkC4 = (s16)((f32)s0[0] * scale);
            p->unkC6 = (s16)((f32)s0[1] * scale);
            p->unkC8 = (s16)((f32)s0[2] * scale);
            p->unkCA = (s16)((f32)s0[3] * scale);
            p->unkCC = (s16)((f32)s0[4] * scale);
            p->unkCE = (s16)((f32)s0[5] * scale);
            s0 += 6;
            break;
        case 44:
            p->unk4 = 2;
            p->unkC4 = (s16)((f32)s0[0] * scale);
            p->unkC6 = (s16)((f32)s0[1] * scale);
            s0 += 2;
            ml_vec3f_to_vec3s(&p->unkC8, arg2);
            break;
        case 45:
            p->unk4 = 1;
            p->unkC8 = s0[0];
            p->unkC4 = s0[1];
            p->unkCC = (s16)((f32)s0[2] * scale);
            p->unkCA = s0[3];
            p->unkC6 = s0[4];
            p->unkCE = (s16)((f32)s0[5] * scale);
            s0 += 6;
            break;
        case 46:
            a = (f32)s0[0] * 0.00390625f;
            b = (f32)s0[1] * 0.00390625f;
            c = (f32)s0[2] * 0.00390625f;
            d = (f32)s0[3] * 0.00390625f;
            e = (f32)s0[4] * 0.00390625f;
            f = (f32)s0[5] * 0.00390625f;
            g = (f32)s0[6] * 0.00390625f;
            s0 += 7;
            ml_vec3f_assign_value(p->unk6C, a * arg3, b * arg3, c * arg3);
            ml_vec3f_assign_value(p->unk60, d * arg3, e * arg3, f * arg3);
            p->unk5C = g;
            break;
        case 47:
            *(f32 *)((u8 *)p + 0xD0) = (f32)s0[0] * 0.00390625f;
            s0++;
            break;
        case 48:
            r = rand_iBounded(s0[0], s0[1]);
            s0 += 2;
            p->unkCA = p->unkCA + (s32)(arg3 * (f32)r);
            break;
        case 49:
            p->unk52 = s0[0];
            s0++;
            break;
        case 50:
            p->unk53 = s0[0];
            s0++;
            break;
        case 51:
            p->unk81 = 0xFF;
            p->unk82 = 0xFF;
            p->unk83 = 0xFF;
            p->unk80 = 0xFF;
            func_800BA930(p, 0, 0, 0, 0, 0, 0);
            func_800BA450((s32)p, 0, 0, 0, 0, 0, 0);
            func_800BA834(p, 0, 0, 0, 0, 0, 0);
            break;
        }
        v = *s0++;
    }
    if (pending != 0) {
        func_800BA22C((s32)p, pending);
    }
    return (s32)p;
}
#endif

s32 func_800BBCB8(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s32* arg4)
{
    s32 temp_v0;

    temp_v0 = func_800B53A4(arg3);
    func_800BABB8(temp_v0, arg0, arg1, arg2, arg4);
    func_800BA22C(temp_v0, arg3);
    return temp_v0;
}

void func_800BBD18(s32 arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 *arg4) {
    if (arg0 != 0) {
        func_800BABB8(arg0, arg1, arg2, arg3, arg4);
        func_800B4790(arg0);
    }
}