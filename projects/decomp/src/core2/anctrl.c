#include "core2/anctrl.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u32 unk18_16 : 16;
    u32 unk18_8 : 8;
    u32 unk18_7 : 1;
    u32 unk18_6 : 1;
    u32 unk18_5 : 1;
    u32 unk18_3 : 2;
    u32 unk18_2 : 1;
    u32 unk18_0 : 2;
    f32 unk1C[3];
} AnCtrlW;

typedef struct {
    f32 unk0[6];
    u16 unk18;
    u8 unk1A;
    u8 unk1B_7 : 1;
    u8 unk1B_0 : 7;
    f32 unk1C[3];
} AnCtrlB;

typedef struct {
    f32 unk0[6];
    u16 unk18;
    u8 unk1A;
    u8 unk1B_7 : 1;
    u8 unk1B_6 : 1;
    u8 unk1B_5 : 1;
    u8 unk1B_3 : 2;
    u8 unk1B_2 : 1;
    u8 unk1B_0 : 2;
    f32 unk1C[3];
} AnCtrlB2;

extern f32 D_80124A90;
f32 time_getDelta(void);
f32 _glintrosyncDll_entrypoint_5(void);

typedef struct {
    f32 unk0[6];
    s16 unk18;
} AnCtrlH;

void func_8008C0AC(void *);
void func_8008C1B8(void *, s32);
void func_8008C1E4(void *, f32);
void func_8008C270(void *);
s32 func_800E6A00(void);

f32 func_8008C0D0(void *);
void func_8008C1F0(void *, s32);
f32 func_8008B2AC(AnimCtrl *);
void func_8008C1D4(void *, s32);
void func_8008C1DC(void *, s32);
s32 func_8008C0C0(void *);
f32 func_8008C0C8(void *);
void func_8008C038(void *);
s32 func_8008C27C(void *);
s32 func_8008C0B8(void);
void func_8008C1C0(void *, f32);
void func_8008C0D8(void *);
void *heap_alloc(s32 size);
void func_8008B518(AnimCtrl *, s32);
void func_8008B5E8();
f32 func_8008A990(AnimCtrl *arg0) {
    switch (((AnCtrlW *)arg0)->unk18_3) {
        case 0:
            return time_getDelta();
        case 1:
            return D_80124A90;
        case 2:
            return _glintrosyncDll_entrypoint_5();
        default:
            return time_getDelta();
    }
}

void func_8008AA0C(AnimCtrl *arg0) {
    void *sp1C;
    f32 t;

    if (((AnCtrlW *)arg0)->unk18_6) {
        sp1C = (void *)func_8008AEDC(arg0);
        t = func_8008C0D0(sp1C);
        if (t < 1.0f) {
            t += func_8008A990(arg0) / ((AnCtrlW *)arg0)->unk10;
            if (1.0f <= t) {
                func_8008C1F0(sp1C, 1);
                t = 1.0f;
            }
            func_8008C1E4(sp1C, t);
        }
    }
}

void func_8008AAC0(AnimCtrl *arg0) {
    void *sp2C;
    s32 pad[2];
    f32 sp20;
    f32 step;
    f32 t;

    sp2C = (void *)func_8008AEDC(arg0);
    func_8008AA0C(arg0);
    ((AnCtrlW *)arg0)->unk0 = func_8008C0C8(sp2C);
    sp20 = func_8008A990(arg0);
    step = sp20 / func_8008B2AC(arg0);
    if (!((AnCtrlB *)arg0)->unk1B_7) {
        step = -step;
    }
    t = ((AnCtrlW *)arg0)->unk0 + step;
    if (t < 0.0f) {
        t += 1.0f;
    }
    t -= (s32)t;
    func_8008C1C0(sp2C, t);
}

void func_8008AB84(AnimCtrl *arg0) {
    void *sp34;
    s32 pad[4];
    f32 sp20;
    f32 step;
    f32 t;
    f32 range;
    f32 frac;

    sp34 = (void *)func_8008AEDC(arg0);
    func_8008AA0C(arg0);
    ((AnCtrlW *)arg0)->unk0 = func_8008C0C8(sp34);
    sp20 = func_8008A990(arg0);
    step = sp20 / func_8008B2AC(arg0);
    if (!((AnCtrlB *)arg0)->unk1B_7) {
        step = -step;
    }
    t = ((AnCtrlW *)arg0)->unk0 + step;
    if (((AnCtrlW *)arg0)->unk8 <= t) {
        range = ((AnCtrlW *)arg0)->unk8 - ((AnCtrlW *)arg0)->unk4;
        frac = (t - ((AnCtrlW *)arg0)->unk4) / range;
        t = ((AnCtrlW *)arg0)->unk4 + (frac - (s32)frac) * range;
    }
    func_8008C1C0(sp34, t);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008AC4C.s")
#else
// NONMATCHING: f2/f12 swapped throughout (step vs lim register allocation)
extern f32 D_80124A94;
extern f32 D_80124A98;

void func_8008AC4C(AnimCtrl *arg0) {
    void *sp2C;
    f32 t;
    f32 lim;
    f32 sp20;
    f32 step;

    sp2C = (void *)func_8008AEDC(arg0);
    func_8008AA0C(arg0);
    ((AnCtrlW *)arg0)->unk0 = func_8008C0C8(sp2C);
    sp20 = func_8008A990(arg0);
    step = sp20 / func_8008B2AC(arg0);
    if (!((AnCtrlB *)arg0)->unk1B_7) {
        step = -step;
    }
    t = ((AnCtrlW *)arg0)->unk0 + step;
    lim = 0.0f;
    if (t < lim) {
        t = lim;
        anctrl_setPlaybackType(arg0, 3);
    } else if ((step = ((AnCtrlW *)arg0)->unk8) < t || (lim = D_80124A94, lim < t)) {
        lim = D_80124A98;
        if (step < t) {
            t = step;
        }
        if (lim < t) {
            t = lim;
        }
        anctrl_setPlaybackType(arg0, 3);
    } else {
        t -= (s32)t;
    }
    func_8008C1C0(sp2C, t);
}
#endif

AnimCtrl *func_8008AD80(s32 arg0) {
    AnimCtrl *ret;

    ret = heap_alloc(func_8008C0B8() + 0x1C);
    func_8008B518(ret, arg0);
    return ret;
}

void func_8008ADBC(s32 arg0)
{
    func_8008B5E8();
    heap_free(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/func_8008ADE4.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
void func_8008C1CC(void *, s32);

void func_8008ADE4(AnimCtrl *arg0)
{
    switch (((AnCtrlB *)arg0)->unk1A)
    {
    case 1:
        func_8008AC4C(arg0);
        func_8008C1CC(arg0->unk1C, ((AnCtrlW *)arg0)->unk18_2);
        break;
    case 2:
        func_8008AAC0(arg0);
        func_8008C1CC(arg0->unk1C, ((AnCtrlW *)arg0)->unk18_2);
        break;
    case 4:
        func_8008AB84(arg0);
        func_8008C1CC(arg0->unk1C, ((AnCtrlW *)arg0)->unk18_2);
        break;
    case 3:
        func_8008AA0C(arg0);
        func_8008C1CC(arg0->unk1C, ((AnCtrlW *)arg0)->unk18_2);
        break;
    case 0:
        break;
    }
}
#endif

AnimCtrl* func_8008AEB4(AnimCtrl* arg0)
{
    return defrag(arg0);
}
void anctrl_setIndex(AnimCtrl *arg0, AssetId arg1)
{
    ((AnCtrlW *)arg0)->unk18_16 = arg1;
}

s32 func_8008AEDC(AnimCtrl *arg0)
{
    return (s32)((AnCtrlW *)arg0)->unk1C;
}

void func_8008AEE4(AnimCtrl *arg0, s32 arg1)
{
    func_8008C1D4(((AnCtrlW *)arg0)->unk1C, arg1);
}

void func_8008AF04(AnimCtrl *arg0, s32 arg1)
{
    func_8008C1DC(((AnCtrlW *)arg0)->unk1C, arg1);
}

void anctrl_reset(AnimCtrl *arg0) {
    ((AnCtrlB2 *)arg0)->unk1A = 2;
    ((AnCtrlB2 *)arg0)->unk1B_5 = TRUE;
    ((AnCtrlW *)arg0)->unk0 = 0.0f;
    ((AnCtrlW *)arg0)->unk14 = 0.0f;
    anctrl_setSmoothTransition(arg0, TRUE);
    anctrl_setSubrange(arg0, 0.0f, 1.0f);
    anctrl_setDuration(arg0, 2.5678f);
    func_8008B1C8(arg0, 0.2f);
    func_8008B188(arg0, TRUE);
    func_8008B2E8(arg0, func_800E6A00() ? 2 : 0);
}

void func_8008AFCC(AnimCtrl *arg0) {
    if (((AnCtrlW *)arg0)->unk18_5) {
        if (((AnCtrlB *)arg0)->unk1B_7 == 1) {
            func_8008C1C0(arg0->unk1C, 0.0f);
        } else {
            func_8008C1C0(arg0->unk1C, 0.9999989867210388f);
        }
    } else {
        func_8008C1C0(arg0->unk1C, ((AnCtrlW *)arg0)->unk14);
    }
    ((AnCtrlW *)arg0)->unk0 = func_8008C0C8(arg0->unk1C);
}

void anctrl_start(AnimCtrl *arg0) {
    if (((AnCtrlW *)arg0)->unk18_6 && func_8008C0C0(arg0->unk1C)) {
        func_8008C0AC(arg0->unk1C);
        func_8008C1B8(arg0->unk1C, ((AnCtrlH *)arg0)->unk18);
        func_8008AFCC(arg0);
        func_8008C1E4(arg0->unk1C, 0.0f);
    } else {
        func_8008C270(arg0->unk1C);
        func_8008C1B8(arg0->unk1C, ((AnCtrlH *)arg0)->unk18);
        func_8008AFCC(arg0);
        func_8008C1E4(arg0->unk1C, 1.0f);
    }
}

void func_8008B10C(AnimCtrl *arg0, f32 arg1) {
    func_8008C1C0(arg0->unk1C, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/anctrl/anctrl_setPlaybackType.s")
#else
// NONMATCHING: temp registers one higher in the original (t7/t8, t0/t1)
void anctrl_setPlaybackType(AnimCtrl *arg0, s32 arg1) {
    ((AnCtrlW *)arg0)->unk18_8 = arg1;
    switch (arg1) {
        case 1:
        case 3:
            ((AnCtrlW *)arg0)->unk18_2 = 0;
            break;
        case 2:
        case 4:
            ((AnCtrlW *)arg0)->unk18_2 = 1;
            break;
    }
}
#endif

void func_8008B188(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_7 = arg1;
}

void anctrl_setSmoothTransition(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_6 = arg1;
}

void anctrl_setDuration(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unkC = arg1;
}

void func_8008B1C8(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk10 = arg1;
}

void anctrl_setSubrange(AnimCtrl *arg0, f32 arg1, f32 arg2) {
    ((AnCtrlW *)arg0)->unk4 = arg1 - (s32)arg1;
    if (arg2 != 1.0f) {
        ((AnCtrlW *)arg0)->unk8 = arg2 - (s32)arg2;
    } else {
        ((AnCtrlW *)arg0)->unk8 = arg2;
    }
}

void func_8008B238(AnimCtrl *arg0, f32 *arg1, f32 *arg2)
{
    *arg1 = ((AnCtrlW *)arg0)->unk4;
    *arg2 = ((AnCtrlW *)arg0)->unk8;
}

void anctrl_setStart(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_5 = 0;
    ((AnCtrlW *)arg0)->unk14 = arg1;
}

AssetId anctrl_getIndex(AnimCtrl *arg0) {
    return func_8008C0C0(arg0->unk1C);
}

s32 anctrl_getPlaybackType(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_8;
}

s32 func_8008B28C(AnimCtrl *arg0)
{
    return ((AnCtrlB *)arg0)->unk1B_7;
}

s32 func_8008B29C(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_6;
}

f32 func_8008B2AC(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unkC;
}

f32 anctrl_getAnimTimer(AnimCtrl *arg0) {
    return func_8008C0C8(arg0->unk1C);
}

f32 func_8008B2D4(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk0;
}

void func_8008B2DC(AnimCtrl *arg0, f32 arg1)
{
    ((AnCtrlW *)arg0)->unk0 = arg1;
}

void func_8008B2E8(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_3 = arg1;
}

void func_8008B304(AnimCtrl *arg0) {
    func_8008C038(arg0->unk1C);
}

s32 anctrl_isStopped(AnimCtrl *arg0) {
    return anctrl_getPlaybackType(arg0) == 3;
}

int anctrl_isAt(AnimCtrl *arg0, f32 arg1) {
    f32 cur;
    f32 prev;

    cur = func_8008C0C8(arg0->unk1C);
    prev = ((AnCtrlW *)arg0)->unk0;
    if (cur == prev) {
        return 0;
    }
    if (((AnCtrlB *)arg0)->unk1B_7 == 1) {
        if (prev < cur) {
            return (prev <= arg1) && (arg1 < cur);
        } else {
            return (prev <= arg1) || (arg1 < cur);
        }
    } else {
        if (cur < prev) {
            return (arg1 <= prev) && (cur < arg1);
        } else {
            return (arg1 <= prev) || (cur < arg1);
        }
    }
}

void func_8008B4A8(AnimCtrl *arg0, s32 arg1)
{
    ((AnCtrlW *)arg0)->unk18_2 = arg1;
}

s32 func_8008B4C4(AnimCtrl *arg0)
{
    return ((AnCtrlW *)arg0)->unk18_2;
}

s32 func_8008B4D4(AnimCtrl *arg0) {
    return func_8008C27C(arg0->unk1C);
}

s32 func_8008B4F4(void) {
    return func_8008C0B8() + 0x1C;
}

void func_8008C124(void *, s32);

void func_8008B518(AnimCtrl *arg0, s32 arg1) {
    func_8008C124(arg0->unk1C, 1);
    ((AnCtrlB2 *)arg0)->unk1A = 0;
    ((AnCtrlB2 *)arg0)->unk18 = 0;
    ((AnCtrlB2 *)arg0)->unk1B_5 = TRUE;
    ((AnCtrlW *)arg0)->unk0 = 0.0f;
    ((AnCtrlW *)arg0)->unk14 = 0.0f;
    if (func_800E6A00()) {
        ((AnCtrlB2 *)arg0)->unk1B_3 = 2;
    } else {
        ((AnCtrlB2 *)arg0)->unk1B_3 = 0;
    }
    ((AnCtrlB2 *)arg0)->unk1B_2 = TRUE;
    anctrl_setSubrange(arg0, 0.0f, 1.0f);
    anctrl_setDuration(arg0, 2.1234f);
    func_8008B1C8(arg0, 0.2f);
    anctrl_setSmoothTransition(arg0, TRUE);
    func_8008B188(arg0, TRUE);
}

void func_8008B5E8(AnimCtrl *arg0) {
    func_8008C0D8(arg0->unk1C);
}
