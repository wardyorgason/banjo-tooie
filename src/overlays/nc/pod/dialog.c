#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[2][3];
    /* 0x40 */ f32 unk40[2][3];
    /* 0x58 */ f32 unk58[3];
    /* 0x64 */ u8 pad64[0xC4 - 0x64];
    /* 0xC4 */ f32 unkC4[3];
    /* 0xD0 */ f32 unkD0[3];
    /* 0xDC */ u8 padDC[0x13C - 0xDC];
    /* 0x13C */ f32 unk13C;
    /* 0x140 */ f32 unk140;
    /* 0x144 */ u8 pad144[4];
    /* 0x148 */ f32 unk148[3];
    /* 0x154 */ f32 unk154;
    /* 0x158 */ f32 unk158[3];
    /* 0x164 */ f32 unk164[3];
    /* 0x170 */ f32 unk170[3];
    /* 0x17C */ f32 unk17C[3];
    /* 0x188 */ f32 unk188[3];
    /* 0x194 */ u8 pad194[0x200 - 0x194];
    /* 0x200 */ f32 unk200[3];
    /* 0x20C */ f32 unk20C;
    /* 0x210 */ u8 unk210;
    /* 0x211 */ s8 unk211;
    /* 0x212 */ u8 unk212;
    /* 0x213 */ u8 unk213;
    /* 0x214 */ u8 unk214;
    /* 0x215 */ u8 unk215;
    /* 0x216 */ u8 unk216;
    /* 0x217 */ u8 unk217;
    /* 0x218 */ u8 unk218;
} NcPodDialog;

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
    /* 0xC */ f32 unkC;
} NcPodDialogUnk0;

/* ---- prototypes for symbols this unit needs ---- */
void* func_8001B798(s16);
void func_8001B754(s16);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
int ml_vec3f_is_within_range(f32* arg0, f32* arg1, f32 arg2);
s32 func_800F690C();
s32 func_800F693C(s32);
s32 func_800F5EF8(s32);
void func_8010FFB0(s32, s32, s32);
s32 _plcamera_entrypoint_14(s32, f32*, f32*);
s32 func_80800338_ncpoddialog(NcPodDialog*, s32, s32);
s32 ncpoddialog_entrypoint_11(s32, s32, s32);
s32 ncpoddialog_entrypoint_8(NcPodDialog*, s32);
s32 func_80110024(s32);
s32 _ncpod_entrypoint_4(s32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
s32 func_80801058_ncpoddialog(NcPodDialog*, s32);
s32 func_808015CC_ncpoddialog(NcPodDialog*, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800EF9A8(f32*, f32*, f32);
void func_800EF8BC(f32*, f32*, f32);
void func_800EF934(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F1DCC(f32, f32);
f32 func_800F1DF4(f32[3], f32[3]);
void func_808023B4_ncpoddialog(NcPodDialog*, s32);
void func_80801F88_ncpoddialog(NcPodDialog*, f32);
void func_80801E78_ncpoddialog(NcPodDialog*, s32, s32);
void func_80801DB8_ncpoddialog(NcPodDialog*, s32, f32);
void func_8080230C_ncpoddialog(NcPodDialog*, f32*, f32*);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_0(f32*);
void _cadbfunc_entrypoint_2(f32*);
void ml_vec3f_set_length(f32[3], f32);
f32 ml_normalizeAngle_f(f32);
f32 func_800F1828(f32*, f32*);
void func_80802048_ncpoddialog(NcPodDialog*, f32*, f32*, f32*, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_scaled_sum(f32[3], f32[3], f32[3], f32);
void func_800EEC30(f32[3], f32, f32, f32);
void ml_getdiff_vec3f(f32*, f32*, f32*);
s32 func_800BF340(f32*, f32*, f32*, s32, f32);
void func_8009055C(s32, s32);
s32 _ncpod_entrypoint_5(NcPodDialog*, s32, s32, s32, s32);
s32 func_80800128_ncpoddialog(s32, f32*, s32, s32, s32);
s32 func_808006D4_ncpoddialog(NcPodDialog*);
s32 func_80800698_ncpoddialog(NcPodDialog*);
void func_80800710_ncpoddialog(NcPodDialog*, f32*, f32*, f32*, f32*, s32, s32);
f32 func_800139F8(f32);
void func_800D93A0(f32[4], f32[3]);
void func_800D9624(f32[4], f32[4]);
void func_800D965C(f32[4], f32[4]);
void func_800F23D0(void*, void*, void*);
f32 ml_vec3f_distance(f32[3], f32[3]);
f32 func_800EFB8C(f32*, f32*);
f32 func_800F2094(f32, f32);
s32 func_800F20BC(f32, f32, f32);
s32 func_800F05F8(f32*, f32*, f32*, f32, f32*);
void func_800F0EF0(s32, f32*);
void ml_vec3f_clear(f32[3]);
s16 func_8001B668(s32, s32);
f32 time_getDelta(void);
extern u8 _mlspline_entrypoint_8[];
f32 _mlspline_entrypoint_13(u8, s32*, f32, f32, f32, s32);
void _mlspline_entrypoint_4(f32, s32, f32*, f32*);
void _ncpod_entrypoint_8(s32, f32*, f32*);
void _ncpod_entrypoint_9(s32, f32);
/* ------------------------------------------------ */

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ f32 unk8;
} NcPodDialogAngles;

extern NcPodDialogAngles D_80802A40_ncpoddialog[];

void func_80800000_ncpoddialog(NcPodDialog *arg0, s32 arg1, f32 *arg2)
{
    NcPodDialogUnk0 *p;

    ml_vec3f_copy(arg2, arg0->unk28[arg1]);
    p = (NcPodDialogUnk0 *)((u8 *)arg0 + arg1 * 16);
    arg2[1] += p->unkC;
    arg2[1] += 0.5f * (p->unk0 - p->unkC);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_8080008C_ncpoddialog.s")
#else
// NONMATCHING: branch-likely (bc1tl) and delay-slot scheduling of the neg only
void func_8080008C_ncpoddialog(NcPodDialog *arg0)
{
    f32 v;

    v = func_800F1DCC(func_800F1DF4(arg0->unk28[0], arg0->unk28[1]), arg0->unk40[0][1]);
    if (v < -90.0f) {
        v = -v;
    } else if (v > 90.0f) {
        v = -v;
    }
    if (v > 0.0f) {
        arg0->unk214 = 1;
    } else {
        arg0->unk214 = 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80800128_ncpoddialog.s")
#else
// NONMATCHING: stack slot placement of the temporaries, FPR numbers, branch-likely vs plain branch
typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} NcPodDialogRect;

s32 func_80800128_ncpoddialog(s32 arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    f32 spD4[3];
    f32 spBC[4];
    f32 spAC[4];
    f32 sp6C[4][4];
    f32 scale;
    f32 sp28[4][4];
    f32 f0;
    f32 f2;

    scale = 1.0f / func_800139F8(20.0f);
    func_800D93A0(spBC, (f32 *)arg3);
    func_800D965C(spBC, sp6C);
    func_800D9624(spAC, spBC);
    func_800D965C(spAC, sp28);
    ml_getdiff_vec3f(spD4, (f32 *)arg0, (f32 *)arg2);
    func_800F23D0(sp28, spD4, spD4);
    f2 = 1.0f / spD4[2];
    f0 = (f32)(((NcPodDialogRect *)arg4)->unkC - ((NcPodDialogRect *)arg4)->unk4) * scale * 0.5f;
    arg1[0] = (f32)(((NcPodDialogRect *)arg4)->unk8 - ((NcPodDialogRect *)arg4)->unk0) * 0.5f
            - spD4[0] * f0 * f2;
    arg1[1] = spD4[1] * f0 * f2
            + (f32)(((NcPodDialogRect *)arg4)->unkC - ((NcPodDialogRect *)arg4)->unk4) * 0.5f;
    arg1[0] += (f32)((NcPodDialogRect *)arg4)->unk0;
    arg1[1] += (f32)((NcPodDialogRect *)arg4)->unk4;
    if (0.0f < spD4[2]) {
        return 0;
    }
    if (arg1[0] < (f32)((NcPodDialogRect *)arg4)->unk0) {
        return 0;
    }
    if ((f32)((NcPodDialogRect *)arg4)->unk0 < arg1[0]) {
        return 0;
    }
    if (arg1[1] < (f32)((NcPodDialogRect *)arg4)->unk4) {
        return 0;
    }
    if ((f32)((NcPodDialogRect *)arg4)->unkC < arg1[1]) {
        return 0;
    }
    return 1;
}
#endif

void func_808017F4_ncpoddialog(NcPodDialog *arg0, s32 arg1);
void func_80800D10_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2);
void func_80801B98_ncpoddialog(NcPodDialog *arg0);
s32 func_808013C0_ncpoddialog(NcPodDialog *arg0);
s32 func_80801504_ncpoddialog(NcPodDialog *arg0);
void func_8080008C_ncpoddialog(NcPodDialog *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80800338_ncpoddialog.s")
#else
// NONMATCHING: block layout/branch polarity of the tail (original inverts several branches, copy block placed last)
s32 func_80800338_ncpoddialog(NcPodDialog *arg0, s32 arg1, s32 arg2)
{
    s32 v;
    s32 r;

    arg0->unk210 = arg2;
    if ((arg2 & 0xFF) == 2) {
        if (arg0->unk215 == 0) {
            func_8080008C_ncpoddialog(arg0);
        }
        arg0->unk154 = 0.0f;
        if (arg0->unk213 == 0) {
            arg0->unk20C = 0.0f;
        } else if (arg0->unk213 == 1) {
            arg0->unk20C = 1.0f;
        } else if (arg0->unk213 == 2) {
            arg0->unk20C = 0.0f;
        }
        func_808017F4_ncpoddialog(arg0, arg1);
        if (arg0->unk211 != 0 && arg0->unk211 != 1) {
            func_80800D10_ncpoddialog(arg0, arg0->unkC4, &arg0->unk13C);
        }
        func_80801B98_ncpoddialog(arg0);
        v = func_808013C0_ncpoddialog(arg0);
        r = func_80801504_ncpoddialog(arg0);
        if (arg0->unk211 == 9) {
            return 3;
        }
        if (arg0->unk212 != 0 && arg0->unk211 == 8 && v == 0) {
            if (_ncpod_entrypoint_5((NcPodDialog *)arg1, func_80110024(arg1), 0xAC, arg0->unk211, (s32)arg0) == 5) {
                arg0->unk211 = 9;
                arg0->unk212 = 1;
                func_80800338_ncpoddialog(arg0, arg1, 2);
                return 3;
            }
            if (_ncpod_entrypoint_5((NcPodDialog *)arg1, func_80110024(arg1), 0x58, arg0->unk211, 0) == 4) {
                return 3;
            }
            arg0->unk212 = 0;
            func_80800338_ncpoddialog(arg0, arg1, 1);
            return 3;
        }
        switch (arg0->unk213) {
        case 0:
        case 2:
            if (r == 0) {
                arg0->unk213 = 1;
                func_80800338_ncpoddialog(arg0, arg1, 2);
                return 3;
            }
            break;
        case 1:
            break;
        default:
            return 3;
        }
        if (v != 0) {
            ml_vec3f_copy(arg0->unk200, (f32 *)((u8 *)arg0 + 0x1F4));
        } else {
            if (arg0->unk211 == 2 || arg0->unk211 == 6) {
                arg0->unk211 = 4;
            } else {
                arg0->unk211 = 8;
            }
            arg0->unk212 = 1;
            func_80800338_ncpoddialog(arg0, arg1, 2);
        }
    }
    return 3;
}
#endif

s32 func_80800584_ncpoddialog(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 arg7)
{
    f32 sp30[2];
    s32 ret;

    ret = 0;
    func_80800128_ncpoddialog(arg0, sp30, arg3, arg4, arg7);
    if (arg6[0] == 0) {
        arg1[0] = sp30[0];
        arg1[1] = sp30[1];
        arg2[0] = sp30[0];
        arg2[1] = sp30[1];
        arg6[0] = 1;
        ret = 2;
    } else {
        if (sp30[0] < arg1[0]) {
            arg1[0] = sp30[0];
            ret = 1;
        }
        if (arg2[0] < sp30[0]) {
            arg2[0] = sp30[0];
            ret = 1;
        }
        if (sp30[1] < arg1[1]) {
            arg1[1] = sp30[1];
            ret = 1;
        }
        if (arg2[1] < sp30[1]) {
            arg2[1] = sp30[1];
            ret = 1;
        }
    }
    return ret;
}

s32 func_80800698_ncpoddialog(NcPodDialog* arg0)
{
    switch (arg0->unk211)
    {
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
            return 1;
        case 3:
        case 7:
        default:
            return 0;
    }
}

s32 func_808006D4_ncpoddialog(NcPodDialog* arg0)
{
    switch (arg0->unk211)
    {
        case 2:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
            return 1;
        case 5:
        case 7:
        default:
            return 0;
    }
}

void func_800EF5A0(f32 *, f32 *, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80800710_ncpoddialog.s")
#else
// NONMATCHING: frame 8 bytes too big, stack slots, saved-register choice, scheduling of loop counter reloads
void func_80800710_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5, s32 arg6)
{
    f32 spBC[3];
    f32 spB0[3];
    s32 arr[4];
    f32 e1[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 e2[3];
    s32 k;
    f32 fi;
    f32 fj;
    NcPodDialogUnk0 *p;

    arr[0] = 0;
    if (func_808006D4_ncpoddialog(arg0)) {
        p = (NcPodDialogUnk0 *)arg0;
        e1[1] = (p->unk0 - p->unkC) * 0.5f;
        e1[0] = p->unk4 * 0.5f;
        spBC[0] = 0.0f;
        e1[2] = p->unk8 * 0.5f;
        spBC[2] = 0.0f;
        spBC[1] = e1[1] + p->unkC;
        func_800EF5A0(spBC, arg0->unk40[0], spBC[0], spBC[1], spBC[2]);
        ml_vec3f_add(spBC, arg0->unk28[0]);
        arr[3] = -1;
        do {
            fi = (f32)arr[3];
            arr[2] = -1;
            do {
                fj = (f32)arr[2];
                k = -1;
                do {
                    func_800EF5A0(spB0, arg0->unk40[0], e1[0] * fi, e1[1] * fj, e1[2] * (f32)k);
                    ml_vec3f_add(spB0, spBC);
                    func_80800584_ncpoddialog((s32)spB0, arg1, arg2, (s32)arg3, (s32)arg4, arg5, arr, arg6);
                    k += 2;
                } while (k != 3);
                arr[2] += 2;
            } while (arr[2] != 3);
            arr[3] += 2;
        } while (arr[3] != 3);
    }
    if (func_80800698_ncpoddialog(arg0)) {
        p = (NcPodDialogUnk0 *)arg0 + 1;
        e2[1] = (p->unk0 - p->unkC) * 0.5f;
        e2[0] = p->unk4 * 0.5f;
        spBC[0] = 0.0f;
        e2[2] = p->unk8 * 0.5f;
        spBC[2] = 0.0f;
        spBC[1] = e2[1] + p->unkC;
        ml_vec3f_copy(sp88, arg0->unk40[1]);
        sp88[0] = 0.0f;
        func_800EF5A0(spBC, sp88, spBC[0], spBC[1], spBC[2]);
        ml_vec3f_copy(sp7C, arg0->unk28[1]);
        ml_vec3f_add(spBC, sp7C);
        arr[3] = -1;
        do {
            fi = (f32)arr[3];
            arr[2] = -1;
            do {
                fj = (f32)arr[2];
                k = -1;
                do {
                    func_800EF5A0(spB0, sp88, e2[0] * fi, e2[1] * fj, e2[2] * (f32)k);
                    ml_vec3f_add(spB0, spBC);
                    func_80800584_ncpoddialog((s32)spB0, arg1, arg2, (s32)arg3, (s32)arg4, arg5, arr, arg6);
                    k += 2;
                } while (k != 3);
                arr[2] += 2;
            } while (arr[2] != 3);
            arr[3] += 2;
        } while (arr[3] != 3);
    }
}
#endif

void func_80800A98_ncpoddialog(f32 *arg0, NcPodDialogAngles *arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 sp24[3];

    ml_vec3f_assign_value(sp24, arg2, arg3, arg4);
    func_800EF9A8(sp24, sp24, arg1->unk8);
    func_800EF8BC(sp24, sp24, arg1->unk0);
    func_800EF934(sp24, sp24, arg1->unk4);
    ml_vec3f_add(arg0, sp24);
}

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} NcPodDialogBounds;

s32 func_80800B28_ncpoddialog(NcPodDialog *arg0, f32 *arg1, NcPodDialogAngles *arg2, NcPodDialogBounds *arg3, s32 arg4, f32 *arg5, f32 *arg6);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80800B28_ncpoddialog.s")
#else
// NONMATCHING: register choice in the extent maths and branch-likely vs plain branch in the bounds tests
s32 func_80800B28_ncpoddialog(NcPodDialog *arg0, f32 *arg1, NcPodDialogAngles *arg2, NcPodDialogBounds *arg3, s32 arg4, f32 *arg5, f32 *arg6)
{
    f32 sp48[2];
    f32 sp40[2];
    NcPodDialogAngles *p;
    s32 idx;

    idx = arg4;
    p = &D_80802A40_ncpoddialog[idx];
    func_80800A98_ncpoddialog(arg1, arg2, p->unk0, p->unk4, p->unk8);
    func_80800710_ncpoddialog(arg0, sp48, sp40, (s32)arg1, (s32)arg2, 0, (s32)arg3);
    arg6[0] = sp48[0] - sp40[0];
    arg6[1] = sp48[1] - sp40[1];
    arg5[0] = arg6[0] * 0.5f + sp40[0];
    arg5[1] = arg6[1] * 0.5f + sp40[1];
    if (idx != 5 && idx != 6) {
        return 1;
    }
    if (sp40[0] < (f32)(arg3->unk0 + 20) || (f32)(arg3->unk8 - 20) < sp40[0]) {
        return 0;
    }
    if (sp40[1] < (f32)(arg3->unk4 + 20) || (f32)(arg3->unkC - 20) < sp40[1]) {
        return 0;
    }
    if (sp48[0] < (f32)(arg3->unk0 + 20) || (f32)(arg3->unk8 - 20) < sp48[0]) {
        return 0;
    }
    if (sp48[1] < (f32)(arg3->unk4 + 20) || (f32)(arg3->unkC - 20) < sp48[1]) {
        return 0;
    }
    return 1;
}
#endif

void func_800A8A04(s32, s32 *, s32 *, s32 *, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80800D10_ncpoddialog.s")
#else
// NONMATCHING: frame 136 vs 128 and saved-register numbers, i++ scheduled after the call, 0x72 folded to a float constant (lui 0x42e4) where the original does li+mtc1+cvt.s.w
void func_80800D10_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2)
{
    f32 sp78[2];
    f32 sp70[2];
    NcPodDialogBounds bnd;
    f32 f20;
    s32 mid;
    s32 cy;
    s32 i;

    i = 0;
    func_800A8A04(0, &bnd.unk0, &bnd.unk4, &bnd.unk8, &bnd.unkC);
    bnd.unk4 = 0x1C;
    bnd.unkC = 0xC8;
    mid = (s32)((f32)bnd.unk8 * 0.5f + (f32)bnd.unk0);
    func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 0, sp70, sp78);
    if (arg0->unk211 != 8 && arg0->unk211 != 9) {
        f20 = (f32)mid;
        for (i = 0; f20 < sp70[0] && i != 10; i++) {
            func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 1, sp70, sp78);
        }
        for (i = 0; sp70[0] < f20 && i != 10; i++) {
            func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 2, sp70, sp78);
        }
        cy = 0x72;
        f20 = (f32)cy;
        for (i = 0; sp70[1] < f20 && i != 10; i++) {
            func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 3, sp70, sp78);
        }
        for (i = 0; f20 < sp70[1] && i != 10; i++) {
            func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 4, sp70, sp78);
        }
    }
    if (arg0->unk217 == 0) {
        for (i = 0; func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 5, sp70, sp78) && i < 10; i++) {
        }
    }
    for (; !func_80800B28_ncpoddialog(arg0, arg1, (NcPodDialogAngles *)arg2, &bnd, 6, sp70, sp78) && i < 10; i++) {
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801058_ncpoddialog.s")
#else
// NONMATCHING: only the epilogue delay slot differs (original reloads ra where ours loads the constant 3)
s32 func_80801058_ncpoddialog(NcPodDialog *arg0, s32 arg1)
{
    s32 ret = 3;

    if (arg0->unk212) {
        arg0->unk212 = 0;
        func_80800338_ncpoddialog(arg0, arg1, 2);
        return ret;
    }
    return ret;
}
#endif

void* ncpoddialog_entrypoint_0(s16 arg0)
{
    return func_8001B798(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/ncpoddialog_entrypoint_1.s")
#else
// NONMATCHING: register choice, scheduling of the a1 spill and one extra spill slot (v1 in 24(sp))
s32 ncpoddialog_entrypoint_1(s32 arg0, s32 arg1)
{
    NcPodDialog *p;
    s32 ret;
    s32 v;

    p = ncpoddialog_entrypoint_0(arg0);
    ret = func_80801058_ncpoddialog(p, arg1);
    if (ret == 4) {
        return ret;
    }
    if (p->unk210 != 1 && p->unk210 == 2) {
        v = func_808015CC_ncpoddialog(p, arg1);
        if (v == 4) {
            return v;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/ncpoddialog_entrypoint_2.s")
#else
// NONMATCHING: register choice (s0/s1 swapped), scheduling of the stores and clear calls, id spill slot 58 vs 62
s16 ncpoddialog_entrypoint_2(void)
{
    NcPodDialog *p;
    s16 id;
    s32 i;
    u8 *q;
    f32 *r;
    f32 (*a)[3];
    f32 (*b)[3];
    f32 (*c)[3];

    id = func_8001B668(0, 0x21C);
    p = ncpoddialog_entrypoint_0(id);
    p->unk210 = 1;
    a = (f32 (*)[3])((u8 *)p + 0x58);
    b = (f32 (*)[3])((u8 *)p + 0xD0);
    c = (f32 (*)[3])((u8 *)p + 0x188);
    for (i = 0; i != 10; i++) {
        ml_vec3f_clear(a[i]);
        ml_vec3f_clear(b[i]);
        ml_vec3f_clear(c[i]);
    }
    ml_vec3f_clear(p->unk148);
    *(f32 *)((u8 *)p + 0x20C) = 0.0f;
    *(f32 *)((u8 *)p + 0x154) = 0.0f;
    p->unk211 = -1;
    p->unk212 = 0;
    p->unk213 = 0;
    p->unk214 = 0;
    p->unk215 = 0;
    p->unk217 = 0;
    ml_vec3f_clear((f32 *)((u8 *)p + 0x170));
    ml_vec3f_clear((f32 *)((u8 *)p + 0x17C));
    ml_vec3f_clear(p->unk200);
    q = (u8 *)p;
    r = (f32 *)((u8 *)p + 0x1C);
    for (i = 0; i != 2; i++) {
        ml_vec3f_clear(p->unk28[i]);
        ml_vec3f_clear(p->unk40[i]);
        *(f32 *)(q + 4) = 0.0f;
        *(f32 *)(q + 8) = 0.0f;
        *(f32 *)(q + 0xC) = 0.0f;
        *(f32 *)q = 0.0f;
        *r = 0.0f;
        q += 0x10;
        r++;
    }
    return id;
}
#endif

void func_808012A0_ncpoddialog(s32 arg0, f32 *arg1, f32 *arg2)
{
    if (func_800F690C(arg0) != 0 || func_800F693C(arg0) != 0) {
        _plcamera_entrypoint_14(arg0, arg1, arg2);
    } else {
        func_8010FFB0(func_800F5EF8(arg0), (s32)arg1, (s32)arg2);
    }
}

void func_80801310_ncpoddialog(NcPodDialog *arg0, s32 arg1)
{
    f32 sp2C[3];
    s32 sp;

    sp = _ncpod_entrypoint_4(func_80110024(arg1));
    func_808012A0_ncpoddialog(sp, arg0->unk158, arg0->unk164);
    ml_vec3f_copy(arg0->unk200, arg0->unk158);
    ml_vec3f_copy(sp2C, arg0->unk164);
    ml_translateAngleDist_3D(arg0->unk200, -sp2C[0], sp2C[1], -500.0f);
}

void ncpoddialog_entrypoint_3(s16 arg0)
{
    func_8001B754(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_808013C0_ncpoddialog.s")
#else
// NONMATCHING: the saved unkC4 pointer lands at sp+40 instead of the original sp+44
s32 func_808013C0_ncpoddialog(NcPodDialog *arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 *p;
    s32 ret;

    ret = 1;
    if (func_808006D4_ncpoddialog(arg0)) {
        func_80800000_ncpoddialog(arg0, 0, sp40);
        ml_vec3f_copy(sp34, arg0->unkC4);
        if (func_800BF340(sp34, sp40, sp4C, 0x860020, 30.0f)) {
            ret = 0;
        } else if (func_800BF340(sp40, sp34, sp4C, 0x860020, 30.0f)) {
            ret = 0;
        }
    }
    if (func_80800698_ncpoddialog(arg0)) {
        p = arg0->unkC4;
        func_80800000_ncpoddialog(arg0, 1, sp40);
        ml_vec3f_copy(sp34, p);
        if (func_800BF340(sp34, sp40, sp4C, 0x860020, 30.0f)) {
            ret = 0;
        } else if (func_800BF340(sp40, sp34, sp4C, 0x860020, 30.0f)) {
            ret = 0;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801504_ncpoddialog.s")
#else
// NONMATCHING: both stack vector slots are 8 bytes lower than the original
s32 func_80801504_ncpoddialog(NcPodDialog *arg0)
{
    s32 i;
    s32 ret;
    f32 sp60[3];
    f32 sp6C[3];

    ret = 1;
    for (i = 0; i != 0x6C; i += 0xC) {
        ml_vec3f_copy(sp60, (f32 *)((u8 *)arg0 + 0x64 + i));
        if (func_800BF340((f32 *)((u8 *)arg0 + 0x58 + i), sp60, sp6C, 0x860020, 30.0f) != 0) {
            ret = 0;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_808015CC_ncpoddialog.s")
#else
// NONMATCHING: case-block order of the 0/1/2 bounds switch, f-register numbers, spill slots (44 vs 48), .rodata vs R_ labels
s32 func_808015CC_ncpoddialog(NcPodDialog *arg0, s32 arg1)
{
    f32 outMin;
    f32 outMax;
    s32 v;
    f32 *p;

    p = arg0->unk58;
    switch (arg0->unk213) {
    case 0:
        outMin = 125.0f;
        outMax = 500.0f;
        break;
    case 1:
        outMin = 5000.0f;
        outMax = 5000.0f;
        break;
    case 2:
        outMin = 10.0f;
        outMax = 20.0f;
        break;
    }
    if (arg0->unk20C < 0.15f) {
        arg0->unk154 = ml_map_f(arg0->unk20C, 0.0f, 0.15f, outMin, outMax);
    } else if (0.85f < arg0->unk20C) {
        arg0->unk154 = ml_map_f(arg0->unk20C, 0.85f, 1.0f, outMax, outMin);
    }
    if (arg0->unk20C < 1.0f) {
        if (arg0->unk213 == 1) {
            arg0->unk20C = 1.0f;
        } else {
            arg0->unk20C = _mlspline_entrypoint_13(10, (s32 *)arg0->unk58, arg0->unk20C,
                                                  time_getDelta() * arg0->unk154, 1.0f,
                                                  (s32)_mlspline_entrypoint_8);
        }
    } else {
        arg0->unk20C = 1.0f;
        v = func_80110024(arg1);
        if (_ncpod_entrypoint_5((NcPodDialog *)arg1, v, 0x58, arg0->unk211, 0) == 4) {
            return 4;
        }
        func_80800338_ncpoddialog(arg0, arg1, 1);
        p = arg0->unk58;
    }
    _mlspline_entrypoint_4(arg0->unk20C, 10, p, arg0->unk170);
    _mlspline_entrypoint_4(arg0->unk20C, 10, arg0->unkD0, arg0->unk17C);
    _ncpod_entrypoint_8(func_80110024(arg1), arg0->unk170, arg0->unk17C);
    _ncpod_entrypoint_9(func_80110024(arg1), 40.0f);
    return 0;
}
#endif

void func_808017F4_ncpoddialog(NcPodDialog *arg0, s32 arg1)
{
    s32 sp34;

    sp34 = _ncpod_entrypoint_4(func_80110024(arg1));
    func_808023B4_ncpoddialog(arg0, arg1);
    func_808012A0_ncpoddialog(sp34, arg0->unk58, arg0->unkD0);
    arg0->unkD0[0] = ml_normalizeAngle_f(arg0->unkD0[0]);
    arg0->unkD0[1] = ml_normalizeAngle_f(arg0->unkD0[1]);
    arg0->unk140 = ml_normalizeAngle_f(func_800F1DF4(arg0->unk148, arg0->unkC4));
    arg0->unk13C = ml_normalizeAngle_f(-func_800F1828(arg0->unk148, arg0->unkC4));
}

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4[8];
    /* 0x24 */ f32 unk24;
} NcPodDialogUnk;

void func_8080189C_ncpoddialog(NcPodDialogUnk *arg0)
{
    s32 i;

    if (arg0->unk24 + 178.0f <= arg0->unk0) {
        arg0->unk0 -= 360.0f;
    }
    if (arg0->unk0 + 178.0f <= arg0->unk24) {
        arg0->unk24 -= 360.0f;
    }
    for (i = 1; i != 9; i++) {
        arg0->unk4[i - 1] = arg0->unk24 * ((f32)i * 0.1111111119f)
                          + arg0->unk0 * ((f32)(9 - i) * 0.1111111119f);
    }
}

void func_80801A30_ncpoddialog(NcPodDialogUnk *arg0)
{
    s32 i;

    for (i = 1; i != 9; i++) {
        arg0->unk4[i - 1] = ml_map_f((f32)i, 0.0f, 9.0f, arg0->unk0, arg0->unk24);
    }
}

typedef struct {
    /* 0x0 */ u8 pad0[4];
    /* 0x4 */ f32 unk4;
    /* 0x8 */ u8 pad8[4];
    /* 0xC */ f32 unkC[8][3];
    /* 0x6C */ u8 pad6C[4];
    /* 0x70 */ f32 unk70;
} NcPodDialogUnk2;

void func_80801AC0_ncpoddialog(NcPodDialogUnk2 *arg0, f32 *arg1, f32 *arg2, f32 *arg3)
{
    s32 i;

    for (i = 1; i != 9; i++) {
        ml_vec3f_getVecFromYaw(arg0->unkC[i - 1], arg1[i], arg2[i]);
        ml_vec3f_add(arg0->unkC[i - 1], arg3);
        arg0->unkC[i - 1][1] = ml_map_f((f32)i, 0.0f, 9.0f, arg0->unk4, arg0->unk70);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801B98_ncpoddialog.s")
#else
// NONMATCHING: two extra saved registers (frame 336 vs 312, vec base CSE'd into s5), pointer base of the last loop
void func_80801B98_ncpoddialog(NcPodDialog *arg0)
{
    NcPodDialogUnk sp110;
    NcPodDialogUnk spE8;
    f32 vec[10][3];
    f32 dist;
    f32 *dst;
    f32 *src;
    f32 *vp;
    s32 i;
    s32 j;

    sp110.unk0 = ml_normalizeAngle_f(func_800F1DF4(arg0->unk148, arg0->unk58));
    sp110.unk24 = ml_normalizeAngle_f(func_800F1DF4(arg0->unk148, arg0->unkC4));
    func_8080189C_ncpoddialog(&sp110);
    spE8.unk0 = func_800EFB8C(arg0->unk58, arg0->unk148);
    spE8.unk24 = func_800EFB8C(arg0->unkC4, arg0->unk148);
    func_80801A30_ncpoddialog(&spE8);
    func_80801AC0_ncpoddialog((NcPodDialogUnk2 *)arg0->unk58, (f32 *)&sp110, (f32 *)&spE8, arg0->unk148);
    dist = ml_vec3f_distance(arg0->unkC4, arg0->unk148);
    ml_vec3f_copy(vec[0], arg0->unk200);
    ml_vec3f_copy(vec[9], arg0->unkC4);
    ml_translateAngleDist_3D(vec[9], -arg0->unk13C, arg0->unk140, -dist);
    for (i = 1; i < 9; i++) {
        for (j = 0; j < 3; j++) {
            vec[i][j] = ml_map_f((f32)i, 0.0f, 9.0f, vec[0][j], vec[9][j]);
        }
    }
    for (dst = (f32 *)((u8 *)arg0 + 0x188), vp = vec[0]; vp < vec[10]; dst += 3, vp += 3) {
        ml_vec3f_copy(dst, vp);
    }
    for (src = (f32 *)((u8 *)arg0 + 0x64), dst = (f32 *)((u8 *)arg0 + 0xDC), vp = vec[1]; vp != vec[9]; src += 3, dst += 3, vp += 3) {
        dst[1] = ml_normalizeAngle_f(func_800F1DF4(vp, src));
        dst[0] = ml_normalizeAngle_f(-func_800F1828(vp, src));
        dst[2] = 0.0f;
    }
    func_800F0EF0(10, arg0->unkD0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801DB8_ncpoddialog.s")
#else
// NONMATCHING: register choice (t7/t8/t9) and one stack slot 4 bytes off (36(sp) vs 40(sp)); frame size same
void func_80801DB8_ncpoddialog(NcPodDialog *arg0, s32 arg1, f32 arg2)
{
    NcPodDialogUnk0 *p;
    f32 v;

    func_80800000_ncpoddialog(arg0, arg1, arg0->unk148);
    p = (NcPodDialogUnk0 *)((u8 *)arg0 + arg1 * 16);
    arg2 += ((f32 *)((u8 *)arg0 + 0x44))[arg1 * 3];
    v = p->unk0 - p->unkC;
    if (v < p->unk4) {
        v = p->unk4;
    }
    if (v < p->unk8) {
        v = p->unk8;
    }
    ml_vec3f_getVecFromYaw(arg0->unkC4, arg2, v);
    ml_vec3f_add(arg0->unkC4, arg0->unk148);
    arg0->unkC4[1] = arg0->unk148[1];
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801E78_ncpoddialog.s")
#else
// NONMATCHING: load order (two y loads swapped) and negu/sll delay-slot scheduling
void func_80801E78_ncpoddialog(NcPodDialog *arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    f32 *p;
    f32 v;

    func_80800000_ncpoddialog(arg0, 1 - arg1, arg0->unkC4);
    p = arg0->unk148;
    func_80800000_ncpoddialog(arg0, arg1, p);
    arg0->unkC4[1] = arg0->unkC4[1] + arg0->unk148[1];
    arg0->unkC4[1] = 0.5f * arg0->unkC4[1];
    arg0->unk148[1] = arg0->unkC4[1];
    v = func_800F1DF4(p, arg0->unkC4);
    if (arg2) {
        v = v + 90.0f;
    } else {
        v = v - 90.0f;
    }
    ml_vec3f_getVecFromYaw(sp34, v, (&arg0->unk24)[-arg1]);
    ml_vec3f_add(arg0->unkC4, sp34);
    ml_getdiff_vec3f(sp34, arg0->unkC4, p);
    ml_vec3f_apply_scale(sp34, 0.5f);
    ml_vec3f_add(arg0->unkC4, sp34);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80801F88_ncpoddialog.s")
#else
// NONMATCHING: frame 8 bytes too small, stack slot offsets, swc1 scheduling
void func_80801F88_ncpoddialog(NcPodDialog *arg0, f32 arg1)
{
    f32 sp3C;
    f32 sp2C[3];
    f32 sp20[3];

    func_80800000_ncpoddialog(arg0, 1, sp2C);
    ml_vec3f_sum(sp20, arg0->unk28[0], sp2C);
    ml_vec3f_apply_scale(sp20, 0.5f);
    sp3C = func_800F1DF4(arg0->unk28[0], sp2C);
    func_800F1828(arg0->unk28[0], sp2C);
    func_800EEC30(arg0->unkC4, 0.0f, sp3C + arg1, 500.0f);
    ml_vec3f_scaled_sum(arg0->unk148, sp20, arg0->unkC4, -0.1f);
    ml_vec3f_add(arg0->unkC4, sp20);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/func_80802048_ncpoddialog.s")
#else
// NONMATCHING: frame 8 bytes too small, stack slots, regs, li v0,1 guard
void func_80802048_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4)
{
    f32 spB4;
    f32 spAC;
    f32 spA8;
    f32 sp90[3];
    f32 sp84[3];
    f32 sp6C;
    f32 sp5C[3];
    f32 f20;
    f32 f22;
    f32 f24;
    f32 f26;
    f32 f0;
    s32 i;
    s32 ret;

    f26 = arg4 * 0.75f;
    spB4 = arg2[1];
    if (f26 < 5.0f) {
        return;
    }
    {
        f24 = func_800EFB8C(arg1, arg2);
        if (f24 < func_800EFB8C(arg1, arg3) - f26) {
            return;
        }
        spAC = func_800EFB8C(arg1, arg3);
        spA8 = func_800F1DF4(arg1, arg3);
        f20 = func_800F1DF4(arg1, arg2);
        ml_vec3f_getVecFromYaw(sp84, spA8 + 90.0f, f26);
        ml_vec3f_copy(sp90, sp84);
        ml_vec3f_add(sp84, arg3);
        ml_getdiff_vec3f(sp90, arg3, sp90);
        f22 = func_800F2094(func_800F1DF4(arg1, sp84), spA8);
        if (func_800F20BC(f20, spA8, f22)) {
            f0 = f26 * 0.5f + spAC;
            if (f24 < f0) {
                f24 = f0;
            }
            if (func_800F20BC(f20, f22 * 0.5f + spA8, f22 * 0.5f)) {
                f20 = spA8 + f22;
            } else {
                f20 = spA8 - f22;
            }
            ml_vec3f_getVecFromYaw(arg2, f20, f24);
            ml_vec3f_add(arg2, arg1);
            ml_getdiff_vec3f(sp5C, arg2, arg1);
            i = 1;
            do {
                ret = func_800F05F8(arg1, sp5C, arg3, f26, &sp6C);
                if (ret && sp6C < 1.0f) {
                    f20 += (f22 < 0.0f) ? -5 : 5;
                    ml_vec3f_getVecFromYaw(sp5C, f20, f24);
                }
            } while (ret && i++ < 5);
            ml_vec3f_getVecFromYaw(arg2, f20, f24);
            ml_vec3f_add(arg2, arg1);
        }
        arg2[1] = spB4;
    }
}
#endif

void func_8080230C_ncpoddialog(NcPodDialog *arg0, f32 *arg1, f32 *arg2)
{
    if (arg0->unk211 == 4 || arg0->unk211 == 5 || arg0->unk211 == 6 || arg0->unk211 == 8) {
        func_80802048_ncpoddialog(arg0, arg1, arg2, arg0->unk28[0], arg0->unk20);
    }
    if (arg0->unk211 == 2 || arg0->unk211 == 3 || arg0->unk211 == 4 || arg0->unk211 == 8) {
        func_80802048_ncpoddialog(arg0, arg1, arg2, arg0->unk28[1], arg0->unk24);
    }
}

void func_808023B4_ncpoddialog(NcPodDialog* arg0, s32 arg1)
{
    s32 sel;
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];

    sel = 0;
    if (arg0->unk214 == 1)
    {
        sel = 1;
    }
    switch (*(u8*)&arg0->unk211)
    {
        case 0:
        case 1:
            ml_vec3f_copy(arg0->unkC4, arg0->unk158);
            func_800EEC30(arg0->unk148, -arg0->unk164[0], arg0->unk164[1], 500.0f);
            ml_vec3f_add(arg0->unk148, arg0->unk158);
            break;
        case 4:
            func_80801F88_ncpoddialog(arg0, (f32)(sel ? -90 : 90));
            break;
        case 2:
            func_80801E78_ncpoddialog(arg0, 0, 1 - sel);
            break;
        case 6:
            func_80801E78_ncpoddialog(arg0, 1, sel);
            break;
        case 5:
            func_80801DB8_ncpoddialog(arg0, 1, (f32)(sel ? 10 : -10));
            break;
        case 3:
            func_80801DB8_ncpoddialog(arg0, 0, (f32)(sel ? -10 : 10));
            break;
        case 8:
            ml_vec3f_copy(sp68, arg0->unk158);
            ml_vec3f_copy(sp5C, arg0->unk164);
            func_80800000_ncpoddialog(arg0, 0, sp50);
            func_80800000_ncpoddialog(arg0, 1, arg0->unk148);
            ml_vec3f_add(arg0->unk148, sp50);
            ml_vec3f_apply_scale(arg0->unk148, 0.5f);
            ml_getdiff_vec3f(arg0->unkC4, arg0->unk148, sp68);
            ml_vec3f_set_length(arg0->unkC4, 250.0f);
            ml_vec3f_add(arg0->unkC4, sp68);
            func_800EEC30(arg0->unk188, -arg0->unkD0[0], arg0->unkD0[1], -200.0f);
            ml_vec3f_add(arg0->unk188, arg0->unk58);
            ml_vec3f_copy(arg0->unk200, arg0->unk188);
            break;
        case 9:
            func_80800000_ncpoddialog(arg0, 0, sp44);
            func_80800000_ncpoddialog(arg0, 1, arg0->unk148);
            ml_vec3f_add(arg0->unk148, sp44);
            ml_vec3f_apply_scale(arg0->unk148, 0.5f);
            func_800A5800(arg0->unk218);
            _cadbfunc_entrypoint_0(arg0->unkC4);
            _cadbfunc_entrypoint_2(sp38);
            break;
        case 7:
        default:
            break;
    }
    func_8080230C_ncpoddialog(arg0, arg0->unk148, arg0->unkC4);
}

typedef struct {
    /* 0x0 */ f32 unk0[2][4];
    /* 0x20 */ f32 unk20[2];
    /* 0x28 */ u8 pad28[0x216 - 0x28];
    /* 0x216 */ u8 unk216;
} NcPodDialogUnk3;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/ncpoddialog_entrypoint_4.s")
#else
// NONMATCHING: ret and the loop counter swap $v0/$v1 (extra `move v0,v1` epilogue)
s32 ncpoddialog_entrypoint_4(NcPodDialogUnk3 *arg0, s32 arg1, f32 *arg2)
{
    s32 ret;
    s32 i;

    ret = 0;
    for (i = 0; i < 4; i += 2) {
        if (arg2[i] + 10.0f < arg0->unk0[arg1][i] || arg0->unk0[arg1][i] < arg2[i] - 10.0f) {
            arg0->unk0[arg1][i] = arg2[i];
            ret = 1;
        }
        if (arg2[i + 1] + 10.0f < arg0->unk0[arg1][i + 1] || arg0->unk0[arg1][i + 1] < arg2[i + 1] - 10.0f) {
            arg0->unk0[arg1][i + 1] = arg2[i + 1];
            ret = 1;
        }
    }
    if (ret) {
        if (arg0->unk0[arg1][2] < arg0->unk0[arg1][1]) {
            arg0->unk20[arg1] = arg0->unk0[arg1][1];
        } else {
            arg0->unk20[arg1] = arg0->unk0[arg1][2];
        }
        arg0->unk216 = 1;
    }
    return ret;
}
#endif

void ncpoddialog_entrypoint_5(NcPodDialog *arg0, s32 arg1, f32 *arg2)
{
    if (!ml_vec3f_is_within_range(arg0->unk28[arg1], arg2, 10.0f)) {
        ml_vec3f_copy(arg0->unk28[arg1], arg2);
        arg0->unk216 = 1;
    }
}

void ncpoddialog_entrypoint_6(NcPodDialog *arg0, s32 arg1, f32 *arg2)
{
    ml_vec3f_copy(arg0->unk40[arg1], arg2);
}

void ncpoddialog_entrypoint_7(NcPodDialog *arg0, s32 arg1)
{
    if (arg1 >= 0) {
        arg0->unk215 = 1;
        if (arg1 == 0) {
            arg0->unk214 = 0;
        } else {
            arg0->unk214 = 1;
        }
    } else {
        arg0->unk215 = 0;
    }
}

s32 ncpoddialog_entrypoint_8(NcPodDialog *arg0, s32 arg1)
{
    arg0->unk218 = arg1;
    return 5;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/ncpoddialog_entrypoint_9.s")
#else
// NONMATCHING: only the register holding arg0->unk211 differs (v1 vs v0)
void ncpoddialog_entrypoint_9(NcPodDialog *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 v1;
    s32 v;

    v1 = arg0->unk211;
    if (v1 == -1) {
        func_80801310_ncpoddialog(arg0, arg1);
        v1 = arg0->unk211;
    }
    if (arg2 == v1 && arg0->unk216 == 0) {
        return;
    }
    arg0->unk216 = 0;
    arg0->unk211 = arg2;
    arg0->unk213 = arg3;
    func_8009055C(0x64, (arg3 << 16) | arg2);
    if ((arg0->unk211 == 0 && arg0->unk213 == 1) || arg0->unk211 == 7) {
        v = func_80110024(arg1);
        if (_ncpod_entrypoint_5(arg1, v, 0x58, arg0->unk211, 0) != 4) {
            func_80800338_ncpoddialog(arg0, arg1, 1);
        }
    } else {
        arg0->unk212 = 1;
    }
}
#endif

s32 ncpoddialog_entrypoint_10(s32 arg0)
{
    return ncpoddialog_entrypoint_11(arg0 & 0xFFFF, (u32)(arg0 & 0xFFFF0000) >> 16, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/dialog/ncpoddialog_entrypoint_11.s")
#else
// NONMATCHING: return-0/return-1 tails laid out differently (bnel delay-slot fills vs separate blocks)
s32 ncpoddialog_entrypoint_11(s32 arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
    case 0:
        if (arg0 == 0 || arg0 == 7) {
            return 1;
        }
        return 0;
    case 1:
        if (arg1 == 1 && (arg0 == 0 || arg0 == 1)) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}
#endif
