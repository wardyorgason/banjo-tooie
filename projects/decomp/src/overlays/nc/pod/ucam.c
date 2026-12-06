#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C[3];
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u8 pad4A[2];
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ u8 pad5A[2];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 pad61[2];
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 unk65;
} NcPodUCam;

/* prototypes for the functions in this file (exact types; floats matter) */
f32 _glintrosyncDll_entrypoint_5(void);
f32 time_getDelta(void);
void *func_8001B798(s16);
f32 _susplinet_entrypoint_9(void *);
void _susplinet_entrypoint_11(void *, f32);
void _susplinet_entrypoint_16(void *, f32, f32);
void _suspline_entrypoint_16(void *);
void *func_80110024(s32);
void _ncpod_entrypoint_8(void *, f32 *, f32 *);
void _ncpod_entrypoint_9(void *, s32);
void _ncpod_entrypoint_11(void *, s32);
void func_808003A8_ncpoducam(NcPodUCam *, s32);
s32 _ncpod_entrypoint_5(s32, void *, s32, s16, s32);
u8 _suspline_entrypoint_7(void *);

void func_80800000_ncpoducam(NcPodUCam *arg0)
{
    ml_vec3f_clear(arg0->unk4);
    ml_vec3f_clear(arg0->unk10);
    ml_vec3f_clear(arg0->unk24);
    ml_vec3f_clear(arg0->unk30);
    arg0->unk63 = 0;
    arg0->unk50 = 40.0f;
    arg0->unk54 = 1.0f;
}

s16 func_8001B668(s32, s32);
void *ncpoducam_entrypoint_1(s16 arg0);
u8 func_800E6A00(void);

s16 ncpoducam_entrypoint_0(void)
{
    s16 h;
    NcPodUCam *p;

    h = func_8001B668(0, 0x68);
    p = ncpoducam_entrypoint_1(h);
    p->unk5C = 0;
    p->unk1C = 0;
    p->unk0 = 0;
    p->unk2 = 0;
    ml_vec3f_clear(p->unk3C);
    ml_vec3f_clear(p->unk4);
    ml_vec3f_clear(p->unk10);
    p->unk48 = 0;
    p->unk4C = 0;
    p->unk58 = -1;
    p->unk60 = 0xFF;
    p->pad61[1] = 0;
    p->unk65 = func_800E6A00();
    return h;
}

void* ncpoducam_entrypoint_1(s16 arg0)
{
    return func_8001B798(arg0);
}

void func_8080145C_ncpoducam(NcPodUCam *arg0, s32 arg1, s32 arg2);

void ncpoducam_entrypoint_2(NcPodUCam *arg0, s32 arg1, s32 arg2)
{
    arg0->unk58 = arg2;
    func_8080145C_ncpoducam(arg0, arg1, 1);
}

typedef struct {
    /* 0x00 */ u8 pad0[0x12];
    /* 0x12 */ u16 unk12;
} NcPodUCamUnk;

void ncpoducam_entrypoint_3(NcPodUCam *arg0, NcPodUCamUnk *arg1)
{
    arg0->unk1C = (s32)arg1;
    arg0->unk20 = (u32)arg1->unk12 >> 1;
}

void ncpoducam_entrypoint_4(NcPodUCam *arg0, s32 arg1)
{
    arg0->unk48 = arg1;
}

s16 ncpoducam_entrypoint_5(NcPodUCam *arg0)
{
    return arg0->unk48;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_80800160_ncpoducam.s")
#else
// NONMATCHING: only register allocation differs (a1/a2 vs v0/a1 for the first arg and the saved pointer)
void func_80800160_ncpoducam(NcPodUCam *arg0)
{
    s32 v;

    v = arg0->unk0;
    if (v) {
        func_8001B754((s16)v);
        arg0->unk0 = 0;
    }
    if (arg0->unk2) {
        func_8001B754(arg0->unk2);
        arg0->unk2 = 0;
    }
}
#endif

void ncpoducam_entrypoint_6(s16 arg0)
{
    func_80800160_ncpoducam(ncpoducam_entrypoint_1(arg0));
    func_8001B754(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_808001F0_ncpoducam.s")
#else
// NONMATCHING: branch-likely vs plain branch, a hoisted duplicate lhu and v1 vs v0 for the result
s32 func_808001F0_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    if (arg1 != -1) {
        return arg1 == ((u32)((NcPodUCamUnk *)arg0)->unk12 >> 1);
    }
    return 0;
}
#endif

void ml_vec3f_apply_scale(f32 *, f32);
s32 func_808001F0_ncpoducam(NcPodUCam *, s32);
void func_80103DFC(Actor *, f32 *);
Actor *func_80106790(Unk80132ED0 *);
void func_800F5BC4(s32, f32 *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);

s32 func_8080021C_ncpoducam(NcPodUCam *arg0)
{
    f32 sp54[3];
    f32 sp44[4];
    f32 sp38[3];
    f32 sp2C[3];

    if (arg0->unk48 & 1) {
        if (func_808001F0_ncpoducam((NcPodUCam *)arg0->unk1C, arg0->unk20)) {
            func_80103DFC(func_80106790((Unk80132ED0 *)arg0->unk1C), sp54);
            if ((arg0->unk48 & 0x400) && arg0->unk63) {
                ml_getdiff_vec3f(sp44, sp54, arg0->unk3C);
                ml_vec3f_apply_scale(sp44, 0.3f);
                ml_vec3f_add(arg0->unk3C, sp44);
            } else {
                ml_vec3f_copy(arg0->unk3C, sp54);
                arg0->unk63 = 1;
            }
        }
        return 1;
    }
    if (arg0->unk48 & 0x40) {
        func_800F5BC4(character_getActiveIndex(), sp38);
        character_getCoords(character_getActiveIndex(), sp54);
        ml_vec3f_add(sp54, sp38);
        if ((arg0->unk48 & 0x400) && arg0->unk63) {
            ml_getdiff_vec3f(sp2C, sp54, arg0->unk3C);
            ml_vec3f_apply_scale(sp2C, 0.3f);
            ml_vec3f_add(arg0->unk3C, sp2C);
        } else {
            arg0->unk63 = 1;
            ml_vec3f_copy(arg0->unk3C, sp54);
        }
        return 1;
    }
    if (arg0->unk48 & 0x80) {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_808003A8_ncpoducam.s")
#else
// NONMATCHING: .rodata vs R_ labels for the 0.1f constants, and f-register numbers in the last neg/store
f32 ml_normalizeAngle_f(f32);
void _cadbfunc_entrypoint_24(s32 *);
void func_800EF6A8(f32 *, f32 *, f32, f32, f32);
void func_800EF5A0(f32 *, f32 *, f32, f32, f32);
f32 func_800F1828(f32 *, f32 *);
f32 func_800F1DCC(f32, f32);
f32 func_800F1DF4(f32 *, f32 *);
Actor *_subaddiefind_entrypoint_12(s32);
s32 func_800A5800(s32);
void _suspline_entrypoint_3(void *, s32, f32 *);
f32 _suspline_entrypoint_4(void *, s32);
void _suspline_entrypoint_5(void *, f32 *);
s32 func_8080021C_ncpoducam(NcPodUCam *arg0);
void func_800F18FC(f32 *, f32 *, f32 *);

void func_808003A8_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    Actor *v1;
    void *spline;
    s32 sp3C;

    spline = func_8001B798(arg0->unk0);
    _suspline_entrypoint_3(spline, 0, sp60);
    _suspline_entrypoint_3(spline, 2, sp54);
    _suspline_entrypoint_3(spline, 1, sp48);
    if (arg0->unk48 & 8) {
        if (func_808001F0_ncpoducam((NcPodUCam *)arg0->unk1C, arg0->unk20) != 0) {
            v1 = func_80106790((Unk80132ED0 *)arg0->unk1C);
        } else {
            v1 = NULL;
        }
    } else {
        func_800A5800(arg0->unk58);
        _cadbfunc_entrypoint_24(&sp3C);
        v1 = _subaddiefind_entrypoint_12(sp3C);
    }
    if (v1 != NULL) {
        if (!(arg0->unk48 & 0x400) || (arg0->unk63 == 0)) {
            ml_vec3f_copy(arg0->unk30, v1->rotation);
            ml_vec3f_copy(arg0->unk24, v1->position);
            arg0->unk63 = 1;
        } else {
            arg0->unk30[0] += func_800F1DCC(v1->rotation[0], arg0->unk30[0]) * 0.1f;
            arg0->unk30[1] += func_800F1DCC(v1->rotation[1], arg0->unk30[1]) * 0.1f;
            arg0->unk30[2] += func_800F1DCC(v1->rotation[2], arg0->unk30[2]) * 0.1f;
            arg0->unk24[0] += (v1->position[0] - arg0->unk24[0]) * 0.1f;
            arg0->unk24[1] += (v1->position[1] - arg0->unk24[1]) * 0.1f;
            arg0->unk24[2] += (v1->position[2] - arg0->unk24[2]) * 0.1f;
        }
    }
    ml_vec3f_copy(arg0->unk4, sp54);
    func_800EF6A8(arg0->unk4, arg0->unk30, arg0->unk4[0], arg0->unk4[1], arg0->unk4[2]);
    ml_vec3f_add(arg0->unk4, arg0->unk24);
    if (!(arg0->unk48 & 1)) {
        ml_vec3f_copy(sp84, sp60);
        func_800EF6A8(sp84, arg0->unk30, sp84[0], sp84[1], sp84[2]);
        ml_vec3f_add(sp84, arg0->unk24);
        ml_vec3f_copy(sp78, sp60);
        func_800EF5A0(sp6C, sp48, 100.0f, 0.0f, 0.0f);
        ml_vec3f_add(sp78, sp6C);
        func_800EF6A8(sp78, arg0->unk30, sp78[0], sp78[1], sp78[2]);
        ml_vec3f_add(sp78, arg0->unk24);
        arg0->unk10[2] = ml_normalizeAngle_f(-func_800F1828(sp84, sp78));
        arg0->unk10[0] = -ml_normalizeAngle_f(func_800F1828(sp84, arg0->unk4));
        arg0->unk10[1] = ml_normalizeAngle_f(func_800F1DF4(sp84, arg0->unk4));
    }
    if (func_8080021C_ncpoducam(arg0) != 0) {
        func_800F18FC(arg0->unk3C, arg0->unk4, arg0->unk10);
        arg0->unk10[2] = 0.0f;
        arg0->unk10[0] = -arg0->unk10[0];
    }
    arg0->unk50 = _suspline_entrypoint_4(spline, 0);
    if (arg1 == 0) {
        _suspline_entrypoint_5(spline, sp54);
    }
}
#endif

void _suspline_entrypoint_3(void *, s32, f32 *);
f32 _suspline_entrypoint_4(void *, s32);
void _suspline_entrypoint_5(void *, f32 *);
s32 func_8080021C_ncpoducam(NcPodUCam *arg0);
void func_800F18FC(f32 *, f32 *, f32 *);

void func_80800704_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    void *s;

    s = func_8001B798(arg0->unk0);
    _suspline_entrypoint_3(s, 0, arg0->unk4);
    if (!func_8080021C_ncpoducam(arg0)) {
        _suspline_entrypoint_3(s, 1, arg0->unk10);
    } else {
        func_800F18FC(arg0->unk3C, arg0->unk4, arg0->unk10);
        arg0->unk10[0] = -arg0->unk10[0];
        arg0->unk10[2] = 0.0f;
    }
    arg0->unk50 = _suspline_entrypoint_4(s, 0);
    arg0->unk54 = _suspline_entrypoint_4(s, 1);
    if (!arg1) {
        _suspline_entrypoint_5(s, arg0->unk4);
    }
}

void _suspline_entrypoint_13(void *);
f32 _suspline_entrypoint_6(void *);
void _suspline_entrypoint_9(void *, f32);
void _suspline_entrypoint_14(void *);
void _suspline_entrypoint_17(void *);

void func_808007D0_ncpoducam(NcPodUCam *arg0)
{
    void *s;

    switch (arg0->unk60) {
        case 5:
        case 6:
            s = func_8001B798(arg0->unk0);
            _suspline_entrypoint_13(s);
            _suspline_entrypoint_9(s, _suspline_entrypoint_6(s));
            _suspline_entrypoint_14(s);
            _suspline_entrypoint_17(s);
            break;
        case 8:
            break;
    }
}

s32 func_80800854_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    s32 ret;
    s32 v;

    ret = 0;
    v = _ncpod_entrypoint_5(arg1, func_80110024(arg1), 0xE, arg0->unk58, 0);
    if (v == 4) {
        return v;
    }
    arg0->unk4C = v;
    switch (arg0->unk60) {
        case 5:
        case 6:
            ret = _suspline_entrypoint_7(func_8001B798(arg0->unk0));
            break;
        case 8:
            break;
    }
    if (ret != 0) {
        v = _ncpod_entrypoint_5(arg1, func_80110024(arg1), 0xC, arg0->unk58, 0);
        if (v == 4) {
            return v;
        }
        arg0->unk4C = v;
    }
    return v;
}

void func_80800944_ncpoducam(NcPodUCam *arg0)
{
    f32 delta;
    void *s;
    f32 unk;

    if (arg0->unk65) {
        delta = _glintrosyncDll_entrypoint_5();
    } else {
        delta = time_getDelta();
    }
    switch (arg0->unk60) {
        case 8:
            s = func_8001B798(arg0->unk2);
            unk = _susplinet_entrypoint_9(s);
            _susplinet_entrypoint_11(s, unk);
            _susplinet_entrypoint_16(s, unk, unk + 100.0f * delta);
            break;
        case 5:
        case 6:
            _suspline_entrypoint_16(func_8001B798(arg0->unk0));
            break;
    }
}

void _susplinet_entrypoint_17(void *);
void _susplinet_entrypoint_7(void *, s32, f32 *);
f32 _susplinet_entrypoint_8(void *, s32);

void func_80800A18_ncpoducam(NcPodUCam *arg0)
{
    void *s;

    s = func_8001B798(arg0->unk2);
    _susplinet_entrypoint_17(s);
    _susplinet_entrypoint_7(s, 0, arg0->unk4);
    _susplinet_entrypoint_7(s, 1, arg0->unk10);
    arg0->unk50 = _susplinet_entrypoint_8(s, 0);
    arg0->unk54 = _susplinet_entrypoint_8(s, 1);
}

void func_80800A94_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    void *p;

    switch (arg0->unk60) {
        case 8:
            func_80800A18_ncpoducam(arg0);
            break;
        case 5:
            func_80800704_ncpoducam(arg0, 0);
            break;
        case 6:
            func_808003A8_ncpoducam(arg0, 0);
            break;
    }
    p = func_80110024(arg1);
    _ncpod_entrypoint_8(p, arg0->unk4, arg0->unk10);
    _ncpod_entrypoint_9(p, *(s32 *)&arg0->unk50);
    if (arg0->unk50 == 40.0f) {
        switch (arg0->unk60) {
            case 5:
            case 8:
                _ncpod_entrypoint_11(p, *(s32 *)&arg0->unk54);
                break;
        }
    }
}

s32 _suspline_entrypoint_1(void *);
s32 _susplinet_entrypoint_2(void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_80800B74_ncpoducam.s")
#else
// NONMATCHING: ret in v1 vs a3, extra spill stores, beqzl inverted to bnezl + extra b
s32 func_80800B74_ncpoducam(NcPodUCam *arg0, s32 arg1)
{
    s32 ret;
    s32 v;

    ret = 3;
    v = 0;
    switch (arg0->unk60) {
        case 8:
            v = _susplinet_entrypoint_2(func_8001B798(arg0->unk2));
            break;
        case 5:
        case 6:
            v = _suspline_entrypoint_1(func_8001B798(arg0->unk0));
            break;
    }
    if (v == 0) {
        return ret;
    }
    if (arg0->unk48 & 0x20) {
        func_8080145C_ncpoducam(arg0, arg1, 2);
        ret = _ncpod_entrypoint_5(arg1, func_80110024(arg1), 0xB, arg0->unk58, 0);
        if (ret == 4) {
            return ret;
        }
        arg0->unk4C = ret;
    } else {
        ret = _ncpod_entrypoint_5(arg1, func_80110024(arg1), 0xB, arg0->unk58, 0);
        if (ret == 4) {
            return ret;
        }
        arg0->unk4C = ret;
        func_8080145C_ncpoducam(arg0, arg1, 3);
    }
    return ret;
}
#endif

s32 func_800A5800(s32);
void _cadbfunc_entrypoint_16(s16 *);

s32 func_80800CB8_ncpoducam(s16 arg0, s32 arg1)
{
    s32 count;

    count = 0;
    while (arg0 != -1) {
        func_800A5800(arg0);
        _cadbfunc_entrypoint_16(&arg0);
        count++;
    }
    return count;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_80800D28_ncpoducam.s")
#else
// NONMATCHING: stack slots of id/s48/s3C (24 bytes higher) and scheduling of the p12/p13 increments only
u32 _susplinet_entrypoint_18(s32, u32, u32);
void _susplinet_entrypoint_19(void *, s32, s32, s32);
void _susplinet_entrypoint_1(void *, s32, s32);
void *_susplinet_entrypoint_14(void *, s32);
void *_susplinet_entrypoint_15(void *, s32);
s16 *_susplinet_entrypoint_12(void *);
s16 *_susplinet_entrypoint_13(void *);
void _susplinet_entrypoint_0(void *, s32, s32, s32);
void _cadbfunc_entrypoint_0(s32 *);
void _cadbfunc_entrypoint_2(s32 *);
void _cadbfunc_entrypoint_12(s32 *);
void _cadbfunc_entrypoint_14(s32 *);
void _cadbfunc_entrypoint_24(s32 *);
void _cadbfunc_entrypoint_29(s32, s32 *);

void func_80800D28_ncpoducam(NcPodUCam *arg0)
{
    void *arrA[2];
    void *arrB[2];
    s16 id;
    s32 s48;
    s32 s3C;
    s32 count;
    void *spline;
    s16 i;
    s16 *p12;
    s16 *p13;

    count = func_80800CB8_ncpoducam(arg0->unk58, arg0->unk60);
    arg0->unk2 = func_8001B668(0, _susplinet_entrypoint_18(count, 2, 2));
    spline = func_8001B798(arg0->unk2);
    _susplinet_entrypoint_19(spline, count, 2, 2);
    _susplinet_entrypoint_1(spline, 1, 1);
    for (count = 0; count < 2; count++) {
        arrA[count] = _susplinet_entrypoint_14(spline, count);
    }
    for (count = 0; count != 2; count++) {
        arrB[count] = _susplinet_entrypoint_15(spline, count);
    }
    p12 = _susplinet_entrypoint_12(spline);
    p13 = _susplinet_entrypoint_13(spline);
    id = arg0->unk58;
    i = 0;
    while (id != -1) {
        func_800A5800(id);
        _cadbfunc_entrypoint_0(arrA[0]);
        _cadbfunc_entrypoint_2(arrA[1]);
        p13[0] = -1;
        _cadbfunc_entrypoint_12(arrB[0]);
        _cadbfunc_entrypoint_24(&s48);
        p12[0] = (s16)s48;
        _cadbfunc_entrypoint_14(arrB[1]);
        _cadbfunc_entrypoint_29(0x100, &s3C);
        _susplinet_entrypoint_0(spline, i, 2, s3C);
        _cadbfunc_entrypoint_29(0x200, &s3C);
        _susplinet_entrypoint_0(spline, i, 4, s3C);
        _cadbfunc_entrypoint_29(0x400, &s3C);
        _susplinet_entrypoint_0(spline, i, 1, s3C);
        arrA[0] = (void *)((u8 *)arrA[0] + 0xC);
        arrA[1] = (void *)((u8 *)arrA[1] + 0xC);
        arrB[0] = (void *)((u8 *)arrB[0] + 4);
        arrB[1] = (void *)((u8 *)arrB[1] + 4);
        p12 += 1;
        p13 += 1;
        i++;
        _cadbfunc_entrypoint_16(&id);
    }
}
#endif

s32 _suspline_entrypoint_18(s32, s32, s32);
void _suspline_entrypoint_19(s32, s32, s32, s32, s32, s32);
void *_suspline_entrypoint_10(void *, s32);
void *_suspline_entrypoint_11(void *, s32);
void _suspline_entrypoint_0(void *, s32, void *);
void _cadbfunc_entrypoint_0(s32 *);
void _cadbfunc_entrypoint_2(s32 *);
void _cadbfunc_entrypoint_10(s32 *);
void _cadbfunc_entrypoint_12(s32 *);
void _cadbfunc_entrypoint_14(s32 *);
void _cadbfunc_entrypoint_29(s32, s32 *);
void func_800F0EF0(s32, f32 *);
void _cadbfunc_entrypoint_18(s32 *);
void func_800EF4E4(f32 *, f32, f32, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_80800F64_ncpoducam.s")
#else
// NONMATCHING: stack slot offsets of locals (ptr, id) only
void func_80800F64_ncpoducam(NcPodUCam *arg0)
{
    void *arr3[3];
    void *arr4[4];
    s16 id;
    s32 ptr;
    s32 count;
    void *spline;
    s32 v;
    s16 i;
    f32 tmp;

    count = func_80800CB8_ncpoducam(arg0->unk58, arg0->unk60);
    v = _suspline_entrypoint_18(count, 3, 4);
    arg0->unk0 = func_8001B668(0, v);
    spline = func_8001B798(arg0->unk0);
    _suspline_entrypoint_19((s32)spline, count, 3, 4, 2, 2);
    for (i = 0; i < 3; i++) {
        arr3[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 4; i++) {
        arr4[i] = _suspline_entrypoint_11(spline, i);
    }
    id = arg0->unk58;
    i = 0;
    if (id != -1) {
        do {
            func_800A5800(id);
            _cadbfunc_entrypoint_0(arr3[0]);
            _cadbfunc_entrypoint_2(arr3[1]);
            _cadbfunc_entrypoint_10(arr4[2]);
            _cadbfunc_entrypoint_12(arr4[0]);
            *(f32 *)arr4[1] = 1.0f;
            _cadbfunc_entrypoint_18(arr4[3]);
            _cadbfunc_entrypoint_29(8, &ptr);
            _suspline_entrypoint_0(spline, i, (void *)ptr);
            arr3[0] = (void *)((u8 *)arr3[0] + 0xC);
            arr3[1] = (void *)((u8 *)arr3[1] + 0xC);
            arr4[2] = (void *)((u8 *)arr4[2] + 4);
            arr4[0] = (void *)((u8 *)arr4[0] + 4);
            arr4[1] = (void *)((u8 *)arr4[1] + 4);
            arr4[3] = (void *)((u8 *)arr4[3] + 4);
            i = (s16)(i + 1);
            _cadbfunc_entrypoint_16(&id);
        } while (id != -1);
        i = 0;
    }
    for (i = 0; i < 3; i++) {
        arr3[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 4; i++) {
        arr4[i] = _suspline_entrypoint_11(spline, i);
    }
    func_800F0EF0(count, (f32 *)arr3[1]);
    for (i = 0; i < count; i++) {
        tmp = *(f32 *)arr4[3];
        *(f32 *)arr4[3] = ((f32 *)arr3[1])[2];
        ml_vec3f_copy((f32 *)arr3[2], (f32 *)arr3[1]);
        func_800EF4E4((f32 *)arr3[2], ((f32 *)arr3[2])[0], ((f32 *)arr3[2])[1], 0.0f, 0.0f, -tmp);
        ml_vec3f_add((f32 *)arr3[2], (f32 *)arr3[0]);
        arr3[0] = (void *)((u8 *)arr3[0] + 0xC);
        arr3[1] = (void *)((u8 *)arr3[1] + 0xC);
        arr3[2] = (void *)((u8 *)arr3[2] + 0xC);
        arr4[3] = (void *)((u8 *)arr4[3] + 4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/func_80801274_ncpoducam.s")
#else
// NONMATCHING: frame size 104 vs 96, stack slot offsets and one scheduling move only
void func_80801274_ncpoducam(NcPodUCam *arg0)
{
    s32 count;
    void *spline;
    s32 v;
    s16 i;
    s16 id;
    s32 ptr;
    void *arr2[2];
    void *arr3[3];

    count = func_80800CB8_ncpoducam(arg0->unk58, arg0->unk60);
    v = _suspline_entrypoint_18(count, 2, 3);
    arg0->unk0 = func_8001B668(0, v);
    spline = func_8001B798(arg0->unk0);
    _suspline_entrypoint_19((s32)spline, count, 2, 3, 0, 2);
    for (i = 0; i < 2; i++) {
        arr2[i] = _suspline_entrypoint_10(spline, i);
    }
    for (i = 0; i < 3; i++) {
        arr3[i] = _suspline_entrypoint_11(spline, i);
    }
    id = arg0->unk58;
    while (id != -1) {
        func_800A5800(id);
        _cadbfunc_entrypoint_0(arr2[0]);
        _cadbfunc_entrypoint_2(arr2[1]);
        _cadbfunc_entrypoint_10(arr3[2]);
        _cadbfunc_entrypoint_12(arr3[0]);
        _cadbfunc_entrypoint_14(arr3[1]);
        _cadbfunc_entrypoint_29(8, &ptr);
        _suspline_entrypoint_0(spline, i, (void *)ptr);
        arr2[0] = (void *)((u8 *)arr2[0] + 0xC);
        arr2[1] = (void *)((u8 *)arr2[1] + 0xC);
        arr3[2] = (void *)((u8 *)arr3[2] + 4);
        arr3[0] = (void *)((u8 *)arr3[0] + 4);
        arr3[1] = (void *)((u8 *)arr3[1] + 4);
        i = (s16)(i + 1);
        _cadbfunc_entrypoint_16(&id);
    }
    v = (s32)_suspline_entrypoint_10(spline, 1);
    func_800F0EF0(count, (f32 *)v);
}
#endif

void func_80800D28_ncpoducam(NcPodUCam *arg0);
void func_80801274_ncpoducam(NcPodUCam *arg0);
void func_80800F64_ncpoducam(NcPodUCam *arg0);
s32 func_800A5854(s32);
void *func_80110024(s32);
void _ncpod_entrypoint_12(void *, s32);

void func_8080145C_ncpoducam(NcPodUCam *arg0, s32 arg1, s32 arg2)
{
    arg0->unk5C = arg2;
    switch (arg2) {
        case 1:
            func_80800160_ncpoducam(arg0);
            func_80800000_ncpoducam(arg0);
            arg0->unk60 = func_800A5854(arg0->unk58);
            switch (arg0->unk60) {
                case 8:
                    func_80800D28_ncpoducam(arg0);
                    break;
                case 5:
                    func_80801274_ncpoducam(arg0);
                    break;
                case 6:
                    func_80800F64_ncpoducam(arg0);
                    break;
            }
            break;
        case 3:
            _ncpod_entrypoint_12(func_80110024(arg1), 0);
            break;
    }
}

s32 func_80800B74_ncpoducam(NcPodUCam *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ucam/ncpoducam_entrypoint_7.s")
#else
// NONMATCHING: branch-likely (beql) vs plain bnez for the unk64 test; everything else identical
s32 ncpoducam_entrypoint_7(s16 arg0, s32 arg1)
{
    NcPodUCam *p;
    s32 ret;

    p = ncpoducam_entrypoint_1(arg0);
    ret = 3;
    switch (p->unk5C) {
        case 0:
            break;
        case 1:
            func_808007D0_ncpoducam(p);
            ret = func_80800854_ncpoducam(p, arg1);
            if (ret == 4) {
                return ret;
            }
            if (p->unk48 & 2) {
                if (p->unk64 == 0) {
                    p->unk64 = 1;
                } else {
                    func_80800944_ncpoducam(p);
                }
            }
            func_80800A94_ncpoducam(p, arg1);
            if (!(p->unk48 & 2)) {
                func_80800944_ncpoducam(p);
            }
            ret = func_80800B74_ncpoducam(p, arg1);
            break;
        case 2:
            ret = func_80800854_ncpoducam(p, arg1);
            if (ret == 4) {
                return ret;
            }
            func_80800A94_ncpoducam(p, arg1);
            break;
        case 3:
            break;
    }
    return ret;
}
#endif

s32 _susplinet_entrypoint_4(void *, s32);

s32 ncpoducam_entrypoint_8(NcPodUCam *arg0, s32 arg1)
{
    switch (arg0->unk60) {
        case 5:
        case 6:
            break;
        case 8:
            return _susplinet_entrypoint_4(func_8001B798((*(NcPodUCam **)&arg0)->unk2), arg1);
    }
    return 0;
}

s32 _susplinet_entrypoint_5(void *, f32);
s32 _suspline_entrypoint_2(void *, f32);

s32 ncpoducam_entrypoint_9(NcPodUCam *arg0, f32 arg1)
{
    switch (arg0->unk60) {
        case 8:
            return _susplinet_entrypoint_5(func_8001B798(arg0->unk2), arg1);
        case 5:
        case 6:
            return _suspline_entrypoint_2(func_8001B798(arg0->unk0), arg1);
    }
    return 0;
}

f32 _susplinet_entrypoint_9(void *);
f32 _suspline_entrypoint_6(void *);

f32 ncpoducam_entrypoint_10(NcPodUCam *arg0)
{
    switch (arg0->unk60) {
        case 8:
            return _susplinet_entrypoint_9(func_8001B798(arg0->unk2));
        case 5:
        case 6:
            return _suspline_entrypoint_6(func_8001B798(arg0->unk0));
    }
    return 0.0f;
}

void ncpoducam_entrypoint_11(NcPodUCam *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg0->unk3C, arg1);
}
