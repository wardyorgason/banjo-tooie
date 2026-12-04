#include "common.h"
#include "gl/cutDll.h"

void func_80800314_chfantasyathlete(void *arg0);
int func_800F00A4(f32 *, f32, f32, f32, f32 *);
f32 func_800F1CF0(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);

void func_80800000_chfantasyathlete(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        if (func_800DA9E4(0xA51, 1) == 0) {
            func_800C78CC(1);
        }
    } else {
        if (func_800DA9E4(0xA51, 0) != 0) {
            func_800C78CC(0);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80800060_chfantasyathlete.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80800314_chfantasyathlete.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_8080094C_chfantasyathlete.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801114_chfantasyathlete.s")
#else
// NONMATCHING: stack slot of the local vector (0x2C vs 0x28) and the flag/branch layout of the d >= 0 test differ
s32 func_80801114_chfantasyathlete(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6)
{
    f32 sp28[3];
    f32 d;
    s32 ret;

    if (func_800F00A4(arg2, arg4, 1000.0f, 0.0f, arg5) != 0)
    {
        ml_getdiff_vec3f(sp28, arg5, arg3);
        ml_vec3f_normalizeMagnitude(sp28);
        d = func_800F1CF0(arg1, sp28);
        ret = 0;
        if (0.0f <= d)
        {
            if (*arg6 <= 0.0f)
            {
                ret = 1;
            }
        }
        *arg6 = d;
        return ret;
    }
    *arg6 = 1.0f;
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_808011E4_chfantasyathlete.s")

void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);

void func_808015D8_chfantasyathlete(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    ml_getdiff_vec3f(arg3, arg0, arg1);
    ml_vec3f_normalizeMagnitude(arg3);
    ml_vec3f_sum(arg2, arg1, arg0);
    ml_vec3f_apply_scale(arg2, 0.5f);
    *arg4 = ml_vec3f_distance(arg1, arg0) * 0.5f;
}

s32 _gspropctrl_entrypoint_8(Prop *);
void _gspropctrl_entrypoint_11(Prop *, f32 *);
s32 _gspropctrl_entrypoint_12(Prop *);
s32 _glsplinefind_entrypoint_3(f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801654_chfantasyathlete.s")
#else
// NONMATCHING: frame 8 bytes short and saved-register/spill-slot picks differ
void func_80801654_chfantasyathlete(Actor *arg0, u8 *arg1) {
    Prop *props[10];
    f32 vec[4];
    Prop **end;
    Prop **p;
    u8 *e;
    s32 i;
    s32 n;

    n = _gccubesearch_entrypoint_9(0x479, props, 10);
    if (n <= 0) {
        return;
    }
    end = props + n;
    p = props;
    do {
        i = _gspropctrl_entrypoint_8(*p) - 0x32;
        _gspropctrl_entrypoint_11(*p, vec);
        e = arg1 + i * 4;
        *(f32 *)(e + 0x94) = (f32)_gspropctrl_entrypoint_12(*p);
        *(s32 *)(e + 0x78) = _glsplinefind_entrypoint_3(vec);
        p++;
    } while (p < end);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801718_chfantasyathlete.s")

void *func_800D7520(s32);
void func_801058C4(Actor *, s32, f32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_808018B8_chfantasyathlete.s")
#else
// NONMATCHING: frame 8 bytes too big (spill offsets) and temp register picks
void func_808018B8_chfantasyathlete(Actor *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 s;
    s32 flag;

    s = arg3 & 0xFF;
    flag = s & 2;
    if (flag != 0) {
        func_800C7A68(func_800D7520(*(s32 *)(arg1 + arg2 * 4 + 0x78)), 0.0f, (s32 *)((u8 *)arg0 + 4));
    }
    func_801058C4(arg0, *(s32 *)(arg1 + arg2 * 4 + 0x78), 0.0f, flag ? 0 : 1);
    if ((s & 8) != 0) {
        arg0->rotation[1] = *(f32 *)(arg1 + arg2 * 4 + 0x94);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801974_chfantasyathlete.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80802730_chfantasyathlete.s")

void func_80102BAC(Actor *, f32, f32, f32);
void func_80102CCC(Actor *);

void func_80802950_chfantasyathlete(Actor *arg0) {
    func_80102BAC(arg0, 0.2f, 0.1f, 10.0f);
    func_80102CCC(arg0);
}


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_8080298C_chfantasyathlete.s")

void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);

void func_80802C18_chfantasyathlete(Actor *arg0, Unk80132ED0 *arg1, s32 arg2, s32 arg3) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x2B, 0x10);
    case 1:
        arg0->actorData[0] = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        break;
    }
}

void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_6(Unk80132ED0 *);
void _gcdialogcamera_entrypoint_8(void);

void func_80802C94_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x2B, 0);
    case 2:
        _capod_entrypoint_8(1);
        arg0->actorData[0] = 1;
        arg1 = 2;
        arg2 = 1;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void _capod_entrypoint_3(u32, Actor *);

void func_80802D38_chfantasyathlete(Actor *arg0) {
    if (arg0->actorData[0] != 0) {
        _capod_entrypoint_3(0, arg0);
        arg0->actorData[0] = 0;
    }
}

void func_80802C94_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2);

void func_80802D74_chfantasyathlete(Actor *arg0) {
    if (arg0->actorData[0] != 1) {
        func_80802C94_chfantasyathlete(arg0, 2, 0);
    }
}

void func_80802DA8_chfantasyathlete(void *arg0) {
    if (_glcutDll_entrypoint_20() != 0) {
        func_80800314_chfantasyathlete(arg0);
    }
}

extern ActorData D_808031B4_chfantasyathlete;
ActorData* chfantasyathlete_entrypoint_0()
{
    return &D_808031B4_chfantasyathlete;
}
