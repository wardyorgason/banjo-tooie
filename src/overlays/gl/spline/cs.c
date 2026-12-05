#include "common.h"
#include "core2/1EA9160.h"
#include "core2/anctrl.h"
#include "core2/1EDB4D0.h"

s32 glsplinecs_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    func_800D035C(1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/func_8080002C_glsplinecs.s")
#else
// NONMATCHING: scheduling only: IDO hoists `arg2 >> 16` / `arg2 << 4` above the float->u32 conversions and adds a `move t8,t7` before the first xor-insert
void *func_80105494(Actor *);

typedef struct {
    u8 pad0[0x40];
    u32 unk40_23 : 9;
    u32 unk40_14 : 9;
    u32 unk40_5 : 9;
    u32 pad40_0 : 5;
    u32 pad44_29 : 3;
    u32 unk44_20 : 9;
    u32 pad44_0 : 20;
} Unk8080002C;

void func_8080002C_glsplinecs(s32 arg0, Actor *arg1, s32 arg2) {
    Unk8080002C *p;

    p = func_80105494(arg1);
    p->unk40_14 = arg1->rotation[1];
    p->unk40_23 = arg2 >> 16;
    p->unk40_5 = arg1->rotation[0];
    p->unk44_20 = arg2;
    arg1->unk54 = p->unk40_14;
    arg1->unk50 = p->unk40_5;
}
#endif

void *func_80105494(Actor *);

typedef struct {
    u32 pad0_24 : 8;
    u32 unk0_11 : 13;
    u32 pad0_0 : 11;
    u8 pad4[0x8];
    f32 unkC;
    u8 pad10[0x28];
    f32 unk38;
    f32 unk3C;
    u8 pad40[4];
    u8 unk44_7 : 1;
    u32 unk44_5 : 2;
} Unk80800228;

void func_80800228_glsplinecs(u8 *arg0, Actor *arg1, s32 arg2, s32 arg3, s32 *arg4) {
    Unk80800228 *p;

    p = func_80105494(arg1);
    p->unk44_5 = arg3;
    if (*arg4 == 0x10006) {
        p->unk38 = p->unkC;
        p->unk3C = (f32)arg2 / 4000000.0f;
        p->unk44_7 = 0;
    } else if (*arg4 == 0x10005) {
        p->unk38 = *(f32 *)(arg0 + 0x190);
        p->unk3C = *(f32 *)(arg0 + 0x190) + (f32)arg4[p->unk0_11];
        p->unk44_7 = 1;
    }
}

extern AnimCtrl *func_801042B8(Actor *);

typedef struct {
    s32 pad0_11 : 21;
    s32 unk0_1 : 10;
    s32 unk0_0 : 1;
    u8 pad4[0x10];
    f32 unk14;
    u8 pad18[0x18];
    f32 unk30;
    f32 unk34;
} Unk80800310;

void *func_80105494(Actor *);
void *func_800D7520(s32);
f32 func_800C7AE4(void *, f32, f32);

void func_80800310_glsplinecs(Actor *arg0, Actor *arg1, s32 arg2, s32 arg3) {
    Unk80800310 *p;

    p = func_80105494(arg1);
    p->unk30 = p->unk14;
    p->unk34 = func_800C7AE4(func_800D7520(p->unk0_1), (f32)arg2 / 4000000.0f, 1.0f) / ((f32)arg3 * 0.25f);
}

s32 func_808003A8_glsplinecs(Actor *arg0) {
    AnimCtrl *p;

    p = func_80104248(arg0);
    if (p == NULL) {
        p = func_801042B8(arg0);
        anctrl_reset(p);
    }
    return (s32)p;
}

typedef struct {
    u32 scriptIdx : 8;
    u32 pc : 13;
    s32 sel : 10;
    u32 b0 : 1;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 pad10[4];
    f32 f14;
    u8 pad18[4];
    f32 f1C;
    f32 f20;
    u32 f24_17 : 15;
    u32 f24_16 : 1;
    u32 f24_15 : 1;
    u32 f24_14 : 1;
    u32 f24_13 : 1;
    u32 f24_9 : 4;
    u32 f24_6 : 3;
    u32 f24_0 : 6;
    u32 f28_29 : 3;
    u32 f28_26 : 3;
    u32 f28_18 : 8;
    u32 f28_16 : 2;
    u32 f28_7 : 9;
    u32 f28_6 : 1;
    u32 f28_0 : 6;
    f32 f2C;
} CsState;

void func_8080002C_glsplinecs(s32, Actor *, s32);
s32 func_8008FFE8(void);
void func_8010FD38(void *, f32);
void func_800A50B0(s32);
void func_8009086C(s32);
s32 func_800C04C8(s32, s32, s32, s32, s32);
void func_800C84A4(void *, s32);
f32 func_800D7708(s32, f32, s32);
s32 func_800D7754(Actor *, s32);
s32 _seqdefine_entrypoint_0(s32);
s32 _seqdat_entrypoint_0(s32, s32);
void func_80105BE0(Actor *, s32);
void _chbaddiesetup_entrypoint_3(void *, s32, s32, s32);
void *_gccubesearch_entrypoint_17(s32, s16 **);
void _gspropctrl_entrypoint_10(void *, void *);
void _glsplinefuncs_entrypoint_0(s32, s32 *, f32 *, f32 *, s32, f32 *, f32 *);
void _glsplinefuncs_entrypoint_1(void);
void _glsplinecs_entrypoint_0(void);
Actor *func_80106790(Unk80132ED0 *);
void func_800FFA88(Unk80132ED0 *);
void *func_800D7520(s32);
Actor *_subaddiefind_entrypoint_12(s32);
void _subaddiefade_entrypoint_1(Actor *, s32);
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
void func_80090708(s32);
void func_8008B188(AnimCtrl *, s32);
void func_8008B10C(AnimCtrl *, f32);
void func_8008B1C8(AnimCtrl *, f32);
void *asset_load(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/cs/glsplinecs_entrypoint_1.s")
#else
// NONMATCHING: register allocation (0.0f kept in $f20), scheduling, stack layout and ternary/branch shapes of a large state-machine loop; .rodata vs jtbl_/R_ labels
#define cmd (s1[1])
void glsplinecs_entrypoint_1(u8 *arg0, Actor *arg1)
{
    CsState *s2;
    s32 *s5;
    s32 *s1;
    f32 spC0;
    f32 spC4;
    f32 vec[3];
    f32 spD4;
    s32 spD8;
    f32 fl;

    s2 = func_80105494(arg1);
    s5 = (s32 *)((u32)asset_load(*(s32 *)(arg0 + 0x198)) + ((u32 *)*(u32 *)(arg0 + 0x19C))[s2->scriptIdx - 1]);
    if (s2->pc == 0) {
        s2->pc = 1;
    }
    if (s2->f20 == 0.0f && s2->f24_9 == 0 && s2->f28_7 == 0 && s2->f28_18 == 0 && !(0.0f < s2->f2C)) {
        if (s2->f8 != 0.0f) {
            if (s5[0] == 0x10005) {
                s2->f4 = *(f32 *)(arg0 + 0x190) - s2->f8;
            }
            s2->f8 = 0.0f;
        }
        s1 = s5 + s2->pc;
        while (cmd != 2
               && ((s5[0] == 0x10005 && (f32)s1[0] <= (*(f32 *)(arg0 + 0x190) - s2->f4))
                   || (s5[0] == 0x10006 && ((f32)s1[0] / 4000000.0f) <= s2->fC))
               && s2->f20 == 0.0f && s2->f24_9 == 0 && s2->f28_7 == 0 && s2->f28_18 == 0 && !(0.0f < s2->f2C)) {
            switch (cmd >> 16) {
                case 9:
                    func_800D7754(arg1, (u16)cmd);
                    break;
                case 7:
                    if (!s2->f24_13 && s2->f28_0 == 0 && s2->f24_6 == 0 && s2->f24_15) {
                        arg1->unk54 = (f32)(cmd & 0xFFFF);
                    }
                    break;
                case 8:
                    if (!s2->f24_13 && s2->f28_0 == 0 && s2->f24_6 == 0 && s2->f24_14) {
                        arg1->unk50 = (f32)(cmd & 0xFFFF);
                    }
                    break;
                case 14: {
                    AnimCtrl *ac;
                    ac = (AnimCtrl *)func_808003A8_glsplinecs(arg1);
                    s2->f1C = (f32)s5[s2->pc + 2] / 4000000.0f;
                    s2->f24_17 = _seqdat_entrypoint_0((u16)s5[s2->pc + 1], 0);
                    anctrl_setIndex(ac, s2->f24_17);
                    anctrl_setDuration(ac, s2->f1C);
                    func_8008B188(ac, 1);
                    anctrl_start(ac);
                    func_8008B10C(ac, 1.0e-5f);
                    s2->pc = s2->pc + 1;
                    break;
                }
                case 15:
                    func_8008B1C8((AnimCtrl *)func_808003A8_glsplinecs(arg1), (f32)s5[s2->pc + 2] / 4000000.0f);
                    s2->pc = s2->pc + 1;
                    break;
                case 16:
                    anctrl_setPlaybackType((AnimCtrl *)func_808003A8_glsplinecs(arg1), 1);
                    break;
                case 17:
                    anctrl_setPlaybackType((AnimCtrl *)func_808003A8_glsplinecs(arg1), 2);
                    break;
                case 48:
                    arg1->unk64_19 = cmd;
                    break;
                case 56:
                    func_80105BE0(arg1, (u16)cmd);
                    break;
                case 54:
                    arg1->unk7A_9 = cmd;
                    break;
                case 55:
                    arg1->unk74_0 = cmd;
                    break;
                case 53:
                    fl = 0.0f;
                    if ((u16)cmd != 0) {
                        fl = 5.0f;
                    }
                    func_8010FD38((void *)func_8008FFE8(), fl);
                    break;
                case 52:
                    flag_setValueTrue(0);
                    break;
                case 18:
                    s2->f14 = func_800D7708(s2->sel, s2->fC, (u16)cmd);
                    break;
                case 21:
                    _glsplinefuncs_entrypoint_0((u16)cmd, &spD8, &spD4, vec, s2->sel, &spC4, &spC0);
                    s2->sel = spD8;
                    s2->fC = spD4;
                    arg1->position[0] = vec[0];
                    arg1->position[1] = vec[1];
                    arg1->position[2] = vec[2];
                    break;
                case 40: {
                    s32 v;
                    s32 a;
                    v = (s16)(u16)cmd;
                    if (v < 0) {
                        a = -v;
                    } else {
                        a = v;
                    }
                    if (v < 0) {
                        arg1->unk79_0 = 2;
                    } else {
                        arg1->unk79_0 = (v > 0) ? 1 : 0;
                    }
                    if (a != 0) {
                        ((f32 *)arg1->actorData)[0] = (f32)a * 0.25f;
                    } else {
                        ((f32 *)arg1->actorData)[0] = 0.0f;
                    }
                    ((f32 *)arg1->actorData)[1] = 0.0f;
                    break;
                }
                case 49:
                    _subaddiefade_entrypoint_1(arg1, (u16)cmd);
                    break;
                case 41:
                    func_800C04C8((u16)cmd, (s1[2] >> 24) & 0x3F, (u16)s1[2], (s1[2] >> 16) & 0xF, (s32)_glsplinecs_entrypoint_0);
                    s2->pc = s2->pc + 1;
                    break;
                case 27:
                    flag_setValue(_seqdefine_entrypoint_0(cmd & 0x3FFF), (s5[s2->pc + 1] & 0x4000) != 0);
                    break;
                case 34: {
                    s32 v;
                    v = (u16)cmd;
                    func_800FFA88(v != 0 ? (Unk80132ED0 *)((s32 *)arg0)[0x40 + v] : arg1->unk0);
                    break;
                }
                case 35: {
                    s32 v;
                    v = (u16)cmd;
                    func_800FFA88(v != 0 ? (Unk80132ED0 *)((s32 *)arg0)[0x40 + v] : arg1->unk0);
                    func_800A50B0(2);
                    break;
                }
                case 36:
                    _chbaddiesetup_entrypoint_3((void *)_glsplinefuncs_entrypoint_1, (u16)cmd, s1[2], s2->sel);
                    s2->pc = s2->pc + 1;
                    break;
                case 19:
                    s2->f20 = (f32)(cmd & 0xFFFF) * 0.25f;
                    if (s5[0] == 0x10005) {
                        s2->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                case 20:
                    s2->f24_9 = cmd - 0x69;
                    if (s5[0] == 0x10005) {
                        s2->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                case 31:
                    s2->f2C = (f32)(cmd & 0xFFFF);
                    break;
                case 28:
                    s2->f28_7 = cmd + 1;
                    s2->f28_6 = 0;
                    if (s5[0] == 0x10005) {
                        s2->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                case 29:
                    s2->f28_7 = cmd + 1;
                    s2->f28_6 = 1;
                    if (s5[0] == 0x10005) {
                        s2->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                case 30:
                    flag_setValueTrue(0x644);
                    break;
                case 42: {
                    s32 v;
                    s32 idx;
                    s32 val;
                    CsState *r;
                    v = (u16)cmd;
                    idx = (v >> 12) & 0x3F;
                    val = v & 0xFFF;
                    r = func_80105494(idx != 0 ? func_80106790((Unk80132ED0 *)((s32 *)arg0)[0x40 + idx]) : arg1);
                    r->scriptIdx = val;
                    r->pc = 0;
                    r->f4 = *(f32 *)(arg0 + 0x190);
                    r->f8 = 0.0f;
                    break;
                }
                case 37:
                    ((s32 *)arg0)[0x40 + (u16)cmd] = *(s32 *)arg1;
                    break;
                case 43: {
                    s32 v;
                    CsState *r;
                    v = (u16)cmd;
                    r = func_80105494(v != 0 ? func_80106790((Unk80132ED0 *)((s32 *)arg0)[0x40 + v]) : arg1);
                    r->f20 = 1700000.0f;
                    if (s5[0] == 0x10005) {
                        r->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                }
                case 44: {
                    s32 v;
                    CsState *r;
                    v = (u16)cmd;
                    r = func_80105494(v != 0 ? func_80106790((Unk80132ED0 *)((s32 *)arg0)[0x40 + v]) : arg1);
                    r->f20 = 0.0f;
                    break;
                }
                case 10: {
                    s32 idx;
                    s32 val;
                    CsState *r;
                    val = (cmd >> 6) & 0x3F;
                    idx = cmd & 0x3F;
                    r = func_80105494(idx != 0 ? func_80106790((Unk80132ED0 *)((s32 *)arg0)[0x40 + idx]) : arg1);
                    r->f24_6 = 0;
                    r->f28_0 = val;
                    r->f24_13 = 0;
                    r->f24_15 = 0;
                    r->f24_14 = 0;
                    break;
                }
                case 47:
                    func_80090708((u16)cmd == 0 ? 2 : 0);
                    break;
                case 11:
                    if ((u16)cmd != 0) {
                        s32 i;
                        Actor *found;
                        void *cube;
                        u8 *e;
                        cube = NULL;
                        found = _subaddiefind_entrypoint_12((u16)cmd);
                        if (found == NULL) {
                            cube = _gccubesearch_entrypoint_17((u16)cmd, 0);
                        }
                        s2->f24_13 = 0;
                        s2->f24_15 = 0;
                        s2->f28_0 = 0;
                        s2->f24_14 = 0;
                        for (i = 0; i < 7; i++) {
                            e = *(u8 **)(arg0 + 0x1A4) + i * 12;
                            if (*(s32 *)e >= 0) {
                                s2->f24_6 = i + 1;
                                if (found != NULL) {
                                    *(s8 *)e |= 0x80;
                                    *(s8 *)e &= 0xBF;
                                    ((s32 *)e)[2] = *(s32 *)found;
                                } else if (cube != NULL) {
                                    *(s8 *)e |= 0x80;
                                    *(s8 *)e |= 0x40;
                                    _gspropctrl_entrypoint_10(cube, e + 2);
                                }
                                i = 7;
                            }
                        }
                    } else {
                        u8 *e;
                        e = *(u8 **)(arg0 + 0x1A4) + (s2->f24_6 * 12);
                        e -= 12;
                        *(s8 *)e &= 0x7F;
                        s2->f24_6 = 0;
                    }
                    break;
                case 13:
                    if ((u16)cmd != 0) {
                        arg1->unk64_18 = 1;
                    } else {
                        arg1->unk64_18 = 0;
                    }
                    break;
                case 32: {
                    s32 v;
                    v = (u16)cmd;
                    if (arg0[v] != 0) {
                        arg0[v] = arg0[v] - 1;
                        v = (u16)s5[s2->pc + 1];
                    }
                    s2->f28_18 = v + 1;
                    if (s5[0] == 0x10005) {
                        s2->f8 = *(f32 *)(arg0 + 0x190) - s2->f4;
                    }
                    break;
                }
                case 33:
                    arg0[(u16)cmd] = arg0[(u16)cmd + 0x80];
                    break;
                case 12:
                    s2->f28_29 = cmd;
                    break;
                case 45:
                    func_800C84A4(func_800D7520(s2->sel), (u16)s5[s2->pc + 1] != 0);
                    break;
                case 46:
                    func_8009086C((u16)cmd);
                    break;
                case 38:
                    func_80800228_glsplinecs(arg0, arg1, s1[3], 1, s5);
                    func_8080002C_glsplinecs((s32)arg0, arg1, s5[s2->pc + 2]);
                    s2->pc = s2->pc + 2;
                    break;
                case 39:
                    func_80800228_glsplinecs(arg0, arg1, s1[3], 2, s5);
                    s1 = s5 + s2->pc;
                    func_80800310_glsplinecs((Actor *)arg0, arg1, s1[3], s1[2]);
                    s2->pc = s2->pc + 2;
                    break;
                case 51:
                    _chintrotext_entrypoint_1(0x18BC, (u16)cmd, 2, 2);
                    break;
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 50:
                    break;
            }
            s2->pc = s2->pc + 2;
            s1 = s5 + s2->pc;
        }
        if (cmd == 2) {
            s2->scriptIdx = 0;
            s2->pc = 0;
            s2->f4 = 0.0f;
            s2->f8 = 0.0f;
        }
    }
}
#undef cmd
#endif
