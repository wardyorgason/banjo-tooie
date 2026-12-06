#include "nc/pod.h"

typedef struct {
    u8 pad0[0x12];
    u16 unk12_1 : 15;
    u16 unk12_0 : 1;
} NcPodUnk8;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ NcPodUnk8 *unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 unk3E;
    /* 0x3F */ u8 pad3F;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
    /* 0x43 */ u8 unk43;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
} NcPod;

NcPod *func_80110024();
s32 _ncpoddialog_entrypoint_0(s16);
void _ncpoddialog_entrypoint_7(s32, s32);
s32 _ncpoducam_entrypoint_1(s16);
void _ncpoducam_entrypoint_8(s32, s32);
void _ncpoducam_entrypoint_9(s32, s32);
void _ncpoducam_entrypoint_10(s32);
void func_808007D8_ncpod(NcPod *, s32);
s32 func_808002E8_ncpod(s32, s32);
s32 _ncpoddialog_entrypoint_4(s32, s32, s32);
s32 _ncpoddialog_entrypoint_5(s32, s32, s32);
s32 _ncpoddialog_entrypoint_6(s32, s32, s32);
s32 _ncpoddialog_entrypoint_9(s32, s32, s32, s32);
s32 _ncpoducam_entrypoint_11(s32, s32);

/* ds3 unit: prototypes for the functions below */
void *ncpod_entrypoint_2(s16);
void ncpod_entrypoint_12(NcPod *, s32);
void ncpod_entrypoint_15(NcPod *, s32, s32);
void func_800C5148(s32, f32);
void func_800C51A4(s32, f32);
s32 func_8010FD88(s32);
void func_8010FE14(s32, f32 *, f32 *);
void func_80110928(PlayerState *);
s32 _ncpoddialog_entrypoint_1(s16, s32);
s32 _ncpoddialog_entrypoint_2(void);
void _ncpoddialog_entrypoint_3(s16);
s32 _ncpoducam_entrypoint_0(void);
void _ncpoducam_entrypoint_6(s16);
s32 _ncpoducam_entrypoint_7(s16, s32);
s32 _ncpodfixpos_entrypoint_0(void);
void _ncpodfixpos_entrypoint_1(s16);
s32 _ncpodfixpos_entrypoint_6(s16, s32);

typedef struct {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[2];
} NcPodUnk8b;
s32 ncpod_entrypoint_16(s32, NcPodUnk8 *, s32, s32);
s32 _ncpoducam_entrypoint_2(void *, s32, s32);
void _ncpoducam_entrypoint_3(void *, s32);
void _ncpoducam_entrypoint_4(void *, s32);

void func_80800000_ncpod(NcPod *arg0)
{
    if (!arg0->unk42) {
        arg0->unk42 = 1;
        func_800F82D4(arg0->unk38, 2);
    }
}

void func_80800038_ncpod(NcPod *arg0)
{
    if (arg0->unk42) {
        arg0->unk42 = 0;
        func_800F82D4(arg0->unk38, 0);
    }
}

void func_8080006C_ncpod(NcPod *arg0)
{
    if (!(arg0->unk10 & 0x800)) {
        arg0->unk43 = 1;
        _glcutDll_entrypoint_6(map_getCurrent(), 0x79);
    }
}

void func_808000AC_ncpod(NcPod *arg0)
{
    if (arg0->unk43) {
        _glcutDll_entrypoint_17();
        arg0->unk43 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ncpod_entrypoint_0.s")
#else
// NONMATCHING: load of arg0 spill scheduled before the two zero stores
s16 func_8001B668(s32, s32);
void *ncpod_entrypoint_2(s16);
s32 func_800A940C(s32);
void ml_vec3f_clear(f32 *);
s32 func_80015184(void);
f32 func_800C517C(s32);
f32 func_800C5190(s32);

s16 ncpod_entrypoint_0(s32 arg0)
{
    s16 id;
    NcPod *pod;
    s32 unk14;

    id = func_8001B668(0, 0x4C);
    pod = (NcPod *)ncpod_entrypoint_2(id);
    unk14 = func_800A940C(arg0);
    pod->unk0 = 0;
    pod->unk2 = 0;
    pod->unk4 = 0;
    pod->unk8 = NULL;
    pod->unkC = -1;
    ml_vec3f_clear(pod->unk18);
    ml_vec3f_clear(pod->unk24);
    pod->unk34 = 1.0f;
    pod->unk30 = 40.0f;
    pod->unk14 = func_80015184();
    pod->unk3E = 0;
    pod->unk42 = 0;
    pod->unk40 = 0;
    pod->unk43 = 0;
    pod->unk3C = 0;
    pod->unk10 = 0;
    pod->unk41 = 0;
    pod->unk38 = arg0;
    pod->unk44 = func_800C517C(unk14);
    pod->unk48 = func_800C5190(unk14);
    return id;
}
#endif

void ncpod_entrypoint_1(s16 arg0)
{
    NcPod *pod;
    s32 unk14;

    pod = (NcPod *)ncpod_entrypoint_2(arg0);
    unk14 = func_800A940C(pod->unk38);
    ncpod_entrypoint_12(pod, 0);
    if (pod->unk3E) {
        ncpod_entrypoint_15(pod, 0, (pod->unk10 & 0x4000) ? 0 : 1);
    }
    if (!(pod->unk10 & 0x8000)) {
        func_800C5148(unk14, (pod->unk10 & 0x80000) ? 40.0f : pod->unk44);
        func_800C51A4(unk14, (pod->unk10 & 0x80000) ? 1.0f : pod->unk48);
    }
    func_80015178(pod->unk14);
    func_808000AC_ncpod(pod);
    func_8001B754(arg0);
}

void *ncpod_entrypoint_2(s16 arg0)
{
    return func_8001B798(arg0);
}

void ncpod_entrypoint_3(NcPod *arg0, s32 arg1)
{
    arg0->unk3C = arg1;
}

s32 ncpod_entrypoint_4(NcPod *arg0)
{
    return arg0->unk38;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/func_808002E8_ncpod.s")
#else
// NONMATCHING: result built in v1 + final move v0,v1 (registers only)
typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} NcPod12;

s32 func_808002E8_ncpod(s32 arg0, s32 arg1) {
    if (arg1 == -1) {
        return 0;
    }
    return arg1 == ((u32)((NcPod12 *)arg0)->unk12 >> 1);
}
#endif

s32 _ncpoducam_entrypoint_5(s32);
s32 ncpod_entrypoint_17(s32, s32);
s32 _gcdialogcamera_entrypoint_1(s32, s32, s32);

s32 func_80800314_ncpod(NcPod *arg0, NcPod *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 v;

    switch (arg1->unk3C) {
    case 0:
        break;
    case 1:
        v = _ncpoducam_entrypoint_5(_ncpoducam_entrypoint_1(arg1->unk2));
        if (arg2 == 0xB) {
            if (v & 0x100) {
                _glcutDll_entrypoint_17();
            }
            if (!(v & 0x20)) {
                return ncpod_entrypoint_17((s32)arg0, 0);
            }
            return 3;
        }
        break;
    case 6:
        return _gcdialogcamera_entrypoint_1(arg2, arg3, arg4);
    case 0xB:
        break;
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ncpod_entrypoint_5.s")
#else
// NONMATCHING: result default -1 lands in v1 not v0; branch-likely and delay-slot filling differ
s32 ncpod_entrypoint_5(NcPod *arg0, NcPod *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 ret;
    s32 v;

    if (func_808002E8_ncpod((s32)arg1->unk8, arg1->unkC)) {
        ret = -1;
        if (((NcPodUnk8b *)arg1->unk8)->unk18 & 1) {
            func_80101074(arg4);
            v = func_8010114C((Unk80132ED0 *)arg1->unk8, arg2, arg3);
            if (v == 4) {
                ret = 4;
            } else if (v == 5) {
                ret = v;
            } else {
                v = func_80800314_ncpod(arg0, arg1, arg2, arg3, arg4);
                if (v == 4) {
                    ret = 4;
                } else {
                    ret = v;
                }
            }
        }
    } else {
        ret = func_80800314_ncpod(arg0, arg1, arg2, arg3, arg4);
    }
    return ret;
}
#endif

s32 ncpod_entrypoint_6(s32 arg0, NcPod *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    if (func_808002E8_ncpod(arg1->unk8, arg1->unkC)) {
        if (((NcPodUnk8b *)arg1->unk8)->unk18 & 1) {
            func_80101074(arg4);
            return func_8010114C((Unk80132ED0 *)arg1->unk8, arg2, arg3);
        }
    }
    return -1;
}

void ncpod_entrypoint_7(NcPod *arg0, NcPodUnk8 *arg1)
{
    arg0->unk8 = arg1;
    arg0->unkC = arg1->unk12_1;
}

void ncpod_entrypoint_8(NcPod *arg0, f32 *arg1, f32 *arg2)
{
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), arg1);
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x24), arg2);
    *(u8 *)((u8 *)arg0 + 0x40) = 1;
}

void ncpod_entrypoint_9(NcPod *arg0, f32 arg1)
{
    arg0->unk30 = arg1;
}

f32 ncpod_entrypoint_10(NcPod *arg0)
{
    return arg0->unk30;
}

void ncpod_entrypoint_11(NcPod *arg0, f32 arg1)
{
    arg0->unk34 = arg1;
}

void ncpod_entrypoint_12(NcPod *arg0, s32 arg1)
{
    switch (arg0->unk41) {
    case 1:
        _ncpoddialog_entrypoint_3(arg0->unk0);
        arg0->unk0 = 0;
        break;
    case 2:
        _ncpoducam_entrypoint_6(arg0->unk2);
        arg0->unk2 = 0;
        break;
    case 3:
        _ncpodfixpos_entrypoint_1(arg0->unk4);
        arg0->unk4 = 0;
        break;
    }
    arg0->unk41 = arg1;
    switch (arg0->unk41) {
    case 1:
        arg0->unk0 = _ncpoddialog_entrypoint_2();
        break;
    case 2:
        arg0->unk2 = _ncpoducam_entrypoint_0();
        break;
    case 3:
        arg0->unk4 = _ncpodfixpos_entrypoint_0();
        break;
    }
}

u8 ncpod_entrypoint_13(NcPod *arg0)
{
    return arg0->unk41;
}

void ncpod_entrypoint_14(s16 arg0, s32 arg1)
{
    NcPod *pod;
    s32 ret;
    s32 unk14;

    pod = (NcPod *)ncpod_entrypoint_2(arg0);
    ret = 2;
    switch (pod->unk41) {
    case 0:
        break;
    case 1:
        ret = _ncpoddialog_entrypoint_1(pod->unk0, arg1);
        break;
    case 2:
        ret = _ncpoducam_entrypoint_7(pod->unk2, arg1);
        break;
    case 3:
        ret = _ncpodfixpos_entrypoint_6(pod->unk4, arg1);
        break;
    }
    if (ret == 4 || !pod->unk40) {
        return;
    }
    unk14 = func_800A940C(pod->unk38);
    func_8010FE14(arg1, pod->unk18, pod->unk24);
    func_800C5148(unk14, pod->unk30);
    if (pod->unk30 == 40.0f && pod->unk34 != 1.0f) {
        func_800C51A4(unk14, pod->unk34);
    } else {
        func_800C51A4(unk14, 1.0f);
    }
}

void func_808007D8_ncpod(NcPod *arg0, s32 arg1)
{
    s32 v;

    if (arg1 & 0x10) {
        func_80800000_ncpod(arg0);
    } else {
        func_80800038_ncpod(arg0);
    }
    if (arg1 & 0x60000) {
        if (arg1 & 0x40000) {
            v = 4;
        } else if (arg1 & 0x20000) {
            v = 3;
        } else {
            v = arg0->unk14;
        }
        func_80015178(v);
    }
    if (arg1 & 4) {
        ncpod_entrypoint_15(arg0, 0, (arg1 & 0x4000) ? 0 : 1);
    } else {
        ncpod_entrypoint_15(arg0, 1, (arg1 & 0x2000) ? 0 : 1);
    }
}

s32 func_800A940C(s32);
void func_800C52F4(s32, s32);
void func_800C53EC(s32, s32);

void ncpod_entrypoint_15(NcPod *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == arg0->unk3E) {
        return;
    }
    if (arg1 != 0) {
        func_800C52F4(func_800A940C(arg0->unk38), (arg2 != 0) ? 2 : 0);
    } else {
        func_800C53EC(func_800A940C(arg0->unk38), (arg2 != 0) ? 2 : 0);
    }
    arg0->unk3E = arg1;
}

s32 func_8010FAE4(s32);
void func_8010F9C0(s32, s32);
void ncpod_entrypoint_19(NcPod *, s32);

s32 ncpod_entrypoint_16(s32 arg0, NcPodUnk8 *arg1, s32 arg2, s32 arg3)
{
    NcPod *pod;

    if (func_8010FAE4(arg0) == 8) {
        return 0;
    }
    func_8010F9C0(arg0, 8);
    pod = func_80110024(arg0);
    ncpod_entrypoint_3(pod, arg2);
    if (arg1 != NULL) {
        ncpod_entrypoint_7(pod, arg1);
    }
    ncpod_entrypoint_19(pod, arg3);
    func_8080006C_ncpod(pod);
    return 1;
}

s32 ncpod_entrypoint_17(s32 arg0, s32 arg1)
{
    NcPod *pod;
    s32 unk14;
    s32 v;

    pod = func_80110024();
    unk14 = func_800A940C(pod->unk38);
    ncpod_entrypoint_12(pod, 0);
    if (!arg1) {
        if (!(pod->unk10 & 0x8000)) {
            ncpod_entrypoint_15(pod, 0, (pod->unk10 & 0x4000) ? 0 : 1);
            func_800C5148(unk14, (pod->unk10 & 0x80000) ? 40.0f : pod->unk44);
            func_800C51A4(unk14, (pod->unk10 & 0x80000) ? 1.0f : pod->unk48);
        }
    }
    if (pod->unk10 & 0x10) {
        func_80800038_ncpod(pod);
    }
    func_808000AC_ncpod(pod);
    if (arg1) {
        pod->unk10 |= 0x8000;
    }
    func_80015178(pod->unk14);
    if (pod->unk10 & 0x200) {
        v = 0x200;
    } else if (pod->unk10 & 0x10000) {
        v = 0x10000;
    } else {
        v = 0;
    }
    func_8010F9C0(arg0, 2);
    if (v == 0x200) {
        func_801108A0(func_80110014(arg0));
    } else if (v == 0x10000) {
        func_80110928(func_80110014(arg0));
    }
    if (!arg1) {
        func_8010FD88(arg0);
    }
    return 4;
}

s32 ncpod_entrypoint_18(void)
{
    NcPod *pod;

    pod = func_80110024();
    if (pod == NULL) {
        return -1;
    }
    return pod->unk3C;
}

void ncpod_entrypoint_19(NcPod *arg0, s32 arg1)
{
    func_808007D8_ncpod(arg0, arg1);
    arg0->unk10 = arg1;
}

void ncpod_entrypoint_12(NcPod *, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ncpod_entrypoint_20.s")
#else
// NONMATCHING: arg1 load uses t7 where the original uses a1
s32 _ncpoducam_entrypoint_2(void *, s32, s32);
void _ncpoducam_entrypoint_3(void *, s32);
void _ncpoducam_entrypoint_4(void *, s32);
s32 func_8010FD88(s32);

s32 ncpod_entrypoint_20(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    NcPod *pod;
    void *cam;

    pod = func_80110024();
    ncpod_entrypoint_12(pod, 2);
    cam = (void *)_ncpoducam_entrypoint_1(*(s16 *)((u8 *)pod + 2));
    _ncpoducam_entrypoint_4(cam, arg3);
    ncpod_entrypoint_19(pod, arg3);
    if (arg1 != 0) {
        _ncpoducam_entrypoint_3(cam, arg1);
    }
    _ncpoducam_entrypoint_2(cam, arg0, arg2);
    func_8010FD88(arg0);
    return 4;
}
#endif

void ncpod_entrypoint_21(NcPod *arg0, s32 arg1, s32 arg2)
{
    _ncpoddialog_entrypoint_9(_ncpoddialog_entrypoint_0(func_80110024()->unk0), arg0, arg1, arg2);
}

void ncpod_entrypoint_22(NcPod *arg0, s32 arg1, s32 arg2)
{
    _ncpoddialog_entrypoint_4(_ncpoddialog_entrypoint_0(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_23(NcPod *arg0, s32 arg1, s32 arg2)
{
    _ncpoddialog_entrypoint_5(_ncpoddialog_entrypoint_0(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_24(NcPod *arg0, s32 arg1, s32 arg2)
{
    _ncpoddialog_entrypoint_6(_ncpoddialog_entrypoint_0(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_25(NcPod *arg0, s32 arg1)
{
    _ncpoddialog_entrypoint_7(_ncpoddialog_entrypoint_0(arg0->unk0), arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/pod/ncpod_entrypoint_26.s")
#else
// NONMATCHING: arg1 reload after the beqz uses t8 where the original uses a1
s32 ncpod_entrypoint_26(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    NcPod *pod;
    void *cam;

    if (!ncpod_entrypoint_16(arg0, NULL, 1, arg4)) {
        return 0;
    }
    pod = func_80110024(arg0);
    ncpod_entrypoint_12(pod, 2);
    if (arg2 != 0) {
        ncpod_entrypoint_7(pod, (NcPodUnk8 *)arg2);
    } else if (arg1 != 0) {
        ncpod_entrypoint_7(pod, (NcPodUnk8 *)arg1);
    }
    cam = (void *)_ncpoducam_entrypoint_1(pod->unk2);
    if (arg1 != 0) {
        _ncpoducam_entrypoint_3(cam, arg1);
    }
    _ncpoducam_entrypoint_4(cam, arg4);
    _ncpoducam_entrypoint_2(cam, arg0, arg3);
    func_8010FD88(arg0);
    return 1;
}
#endif

s32 ncpod_entrypoint_17(s32, s32);
void func_8010F9C0(s32, s32);

s32 ncpod_entrypoint_27(s32 arg0, s32 arg1)
{
    s32 pad;
    s32 ret;

    func_80110024();
    ret = ncpod_entrypoint_17(arg0, arg1);
    func_8010F9C0(arg0, 2);
    return ret;
}

void ncpod_entrypoint_28(s32 arg0, s32 arg1)
{
    _ncpoducam_entrypoint_8(_ncpoducam_entrypoint_1(func_80110024(arg0)->unk2), arg1);
}

void ncpod_entrypoint_29(s32 arg0, s32 arg1)
{
    _ncpoducam_entrypoint_9(_ncpoducam_entrypoint_1(func_80110024(arg0)->unk2), arg1);
}

void ncpod_entrypoint_30(void)
{
    _ncpoducam_entrypoint_10(_ncpoducam_entrypoint_1(func_80110024()->unk2));
}

void ncpod_entrypoint_31(s32 arg0, s32 arg1)
{
    _ncpoducam_entrypoint_11(_ncpoducam_entrypoint_1(func_80110024(arg0)->unk2), arg1);
}

void ncpod_entrypoint_12(NcPod *, s32);
void *_ncpodfixpos_entrypoint_2(s16);
void _ncpodfixpos_entrypoint_3(void *, s32, s32);
void _ncpodfixpos_entrypoint_4(void *, s32);
void _ncpodfixpos_entrypoint_5(void *, s32);

s32 ncpod_entrypoint_32(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    NcPod *pod;
    void *fix;

    pod = func_80110024();
    ncpod_entrypoint_12(pod, 3);
    fix = _ncpodfixpos_entrypoint_2(*(s16 *)((u8 *)pod + 4));
    _ncpodfixpos_entrypoint_5(fix, arg3);
    if (arg1 != 0) {
        _ncpodfixpos_entrypoint_4(fix, arg1);
    }
    _ncpodfixpos_entrypoint_3(fix, arg0, arg2);
    return 4;
}

s32 ncpod_entrypoint_16(s32, NcPodUnk8 *, s32, s32);
void ncpod_entrypoint_7(NcPod *, NcPodUnk8 *);
s32 func_8010FD88(s32);

s32 ncpod_entrypoint_33(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    NcPod *pod;
    void *fix;

    if (!ncpod_entrypoint_16(arg0, NULL, 0xB, arg4)) {
        return 0;
    }
    pod = func_80110024(arg0);
    ncpod_entrypoint_12(pod, 3);
    if (arg2 != 0) {
        ncpod_entrypoint_7(pod, (NcPodUnk8 *)arg2);
    } else if (arg1 != 0) {
        ncpod_entrypoint_7(pod, (NcPodUnk8 *)arg1);
    }
    fix = _ncpodfixpos_entrypoint_2(*(s16 *)((u8 *)pod + 4));
    _ncpodfixpos_entrypoint_5(fix, arg4);
    if (arg1 != 0) {
        _ncpodfixpos_entrypoint_4(fix, arg1);
    }
    _ncpodfixpos_entrypoint_3(fix, arg0, arg3);
    func_8010FD88(arg0);
    return 1;
}
