#include "common.h"
#include "core2/1E93440.h"

extern f32 ml_normalizeAngle_f(f32);
extern u32 character_getActiveIndex(void);
extern f32 time_getDelta(void);
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern void func_80102BF8(Actor*, f32, f32, f32);
extern void func_8010D09C(s32, f32*, f32);
extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
extern f32 func_80102D78(Actor*, f32*);
extern f32 func_800F1FF0(f32, f32, f32, f32, f32);
extern f32 func_800F1DCC(f32, f32);
extern f32 func_80101F24(Actor*);
extern f32 func_800F3780(f32, s32[], s32);
extern s32 D_808011FC_chonearmbandit[];
extern void func_80800740_chonearmbandit(Actor*, f32);
extern s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern void func_80102FDC(Actor*, f32);
extern void func_80108944(Actor*, Actor*);
extern f32 func_800F1DF4(f32[3], f32[3]);
extern s32 func_800F20BC(f32, f32, f32);
extern f32 func_800F1828(f32*, f32*);
extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0*);
extern void _chexploder_entrypoint_9(Actor*, s32, s32);
extern void _chexploder_entrypoint_6(Actor*, f32, f32);
extern void _subaddiefade_entrypoint_9(Actor*, s32*);
extern void _subaddiefade_entrypoint_11(Actor*, s32*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 _subaddiejoy_entrypoint_10(Actor*, f32, f32);
extern s32 func_8010A430(Actor*);
extern void func_80103DFC(Actor*, f32*);
extern s32 _chbaddiesetup_entrypoint_10[];
extern void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
extern s32 func_80107070(Actor*, s32);
extern void actor_mark_delete(Actor*);
extern s32 func_80800E78_chonearmbandit(Actor*);
extern s32 rand_percentChance(f32);
extern f32 rand_fBounded(f32, f32);
extern s32 D_8080139C_chonearmbandit;

extern ActorData D_808012BC_chonearmbandit;
ActorData* chonearmbandit_entrypoint_0()
{
    return &D_808012BC_chonearmbandit;
}
extern ActorData D_80801304_chonearmbandit;
ActorData* chonearmbandit_entrypoint_1()
{
    return &D_80801304_chonearmbandit;
}
extern void func_80800040_chonearmbandit(Actor*);

void func_80800018_chonearmbandit(Actor* arg0) {
    *(f32 *)((u8 *)arg0 + 0x24) = 400.0f;
    func_80800040_chonearmbandit(arg0);
}

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
extern void _subaddierouteDll_entrypoint_1(Actor*);

void func_80800040_chonearmbandit(Actor* arg0) {
    void* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    _subaddierouteDll_entrypoint_1(arg0);
}

typedef struct {
    u8 pad0[0x78];
    u32 pad78 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} OnearmbanditActor;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_8080007C_chonearmbandit.s")
#else
// NONMATCHING: frame 56 vs 48 (pos spill slot sp+0x24 vs sp+0x20), jump table label, int 0 arg as move vs li
extern u32 D_808011F0_chonearmbandit;
extern u32 D_8080134C_chonearmbandit;
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 _subaddiejoy_entrypoint_6(Actor*, s32);
extern s32 func_8010C9B0(f32*, u32);
extern s32 func_8010D278(void);
extern s32 func_80102CF4(Actor*, f32);
extern s32 func_80101E14(Actor*, f32);
extern s32 func_80101DDC(Actor*);
extern void func_80108B04(Actor*, s32);
extern void func_80800680_chonearmbandit(Actor*, s32);
extern void func_80800A14_chonearmbandit(Actor*, f32);
extern s32 func_808008E0_chonearmbandit(Actor*, s32);

void func_8080007C_chonearmbandit(Actor* arg0) {
    if (((OnearmbanditActor*)arg0)->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk64_29) {
            func_80800680_chonearmbandit(arg0, 2);
        } else if (func_8010C9B0(arg0->position, 0x5DC)) {
            func_80800680_chonearmbandit(arg0, 4);
        }
        break;
    case 2:
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808011F0_chonearmbandit, 0.75f)) {
            _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
        }
        func_808008E0_chonearmbandit(arg0, 0);
        if (_subaddiejoy_entrypoint_6(arg0, 1)) {
            func_80800680_chonearmbandit(arg0, 3);
        } else if (_subaddiejoy_entrypoint_6(arg0, 0)) {
            func_80800680_chonearmbandit(arg0, 5);
        }
        if (!arg0->unk64_29) {
            func_80800680_chonearmbandit(arg0, 3);
        }
        break;
    case 3:
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808011F0_chonearmbandit, 0.75f)) {
            _subaddiejoy_entrypoint_10(arg0, 0.8f, 0.2f);
        }
        func_80800A14_chonearmbandit(arg0, 0.7f);
        func_808008E0_chonearmbandit(arg0, 0);
        if (func_80101E14(arg0, 0.999f)) {
            if (arg0->unk64_29) {
                if (!_subaddiejoy_entrypoint_6(arg0, 1)) {
                    func_80800680_chonearmbandit(arg0, 2);
                }
            } else if (!func_8010C9B0(arg0->position, 0x320)) {
                func_80800680_chonearmbandit(arg0, 4);
            }
        }
        break;
    case 4:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808011F0_chonearmbandit, 0.75f);
        if (func_80101E14(arg0, 0.999f)) {
            if (arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 2);
            } else if (!func_8010C9B0(arg0->position, 0x5DC)) {
                func_80800680_chonearmbandit(arg0, 1);
            } else if (func_8010C9B0(arg0->position, 0x320)) {
                func_80800680_chonearmbandit(arg0, func_8010D278() == 0x10 ? 6 : 2);
            }
        } else {
            func_80800740_chonearmbandit(arg0, 0.0f);
            if (func_8010C9B0(arg0->position, 0x5DC)) {
                if (func_80102CF4(arg0, 8.0f)) {
                    func_80800680_chonearmbandit(arg0, 5);
                }
            } else {
                func_80800680_chonearmbandit(arg0, 1);
            }
        }
        break;
    case 5:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_8080134C_chonearmbandit, 0.1f);
        if (func_80101E14(arg0, 0.25f)) {
            func_80108B04(arg0, 0);
        }
        if (func_80101DDC(arg0)) {
            arg0->unk58 -= time_getDelta();
            if (arg0->unk58 < 0.0f) {
                if (arg0->unk64_29) {
                    func_80800680_chonearmbandit(arg0, 2);
                } else {
                    func_80800680_chonearmbandit(arg0, func_8010C9B0(arg0->position, 0x320) ? (func_8010D278() == 0x10 ? 6 : 2) : 4);
                }
            }
        }
        break;
    case 7:
        if (func_80101DDC(arg0)) {
            func_80800680_chonearmbandit(arg0, 1);
        }
        break;
    case 6:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808011F0_chonearmbandit, 0.75f);
        if (func_80101E14(arg0, 0.999f)) {
            if (arg0->unk64_29) {
                func_80800680_chonearmbandit(arg0, 2);
            } else if (!func_8010C9B0(arg0->position, 0x320)) {
                func_80800680_chonearmbandit(arg0, 4);
            }
        }
        func_808008E0_chonearmbandit(arg0, 0x43340000);
        break;
    }
}
#endif

void func_808006F8_chonearmbandit(Actor*, s32);
void func_80800AB8_chonearmbandit(Actor*);
void func_80800D00_chonearmbandit(Actor*);
s32 func_801072A8(Actor*);
s32 func_80107070(Actor*, s32);
s32 _subaddieDll_entrypoint_3(Actor*);
void func_80101074(void*);
s32 _chexploder_entrypoint_4(Actor*, s32*, s32);
extern s32 D_80801280_chonearmbandit;

s32 func_80800520_chonearmbandit(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x3F:
        func_808006F8_chonearmbandit(arg0, *(s32 *)&arg2);
        break;
    case 0x40:
        _chexploder_entrypoint_4(arg0, (s32 *)(**(s32 **)&arg2 + 4), 4);
        break;
    case 0x3D:
        if (!func_801072A8(arg0)) {
            func_80800AB8_chonearmbandit(arg0);
        }
        break;
    case 0x90:
        func_80800D00_chonearmbandit(arg0);
        break;
    case 2:
        if ((s32)arg0->unk70_10 > 0) {
            if (!_subaddieDll_entrypoint_3(arg0)) {
                func_80107070(arg0, 1);
            }
        }
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        break;
    case 0x38:
        func_80101074(&D_80801280_chonearmbandit);
        return 5;
    default:
        return 0;
    }
    return 1;
}

extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_8080063C_chonearmbandit(Actor* arg0, void* arg1) {
    func_800DF744(3, 1);
    func_800DF744(4, 0);
    func_80101870(arg0, arg1);
}

extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80801354_chonearmbandit;

void func_80800680_chonearmbandit(Actor* arg0, s32 arg1) {
    func_80102424(arg0, arg1);
    if (arg1 == 5) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801354_chonearmbandit);
        if (arg0->unk64_29) {
            arg0->unk58 = 0.36f;
        } else {
            arg0->unk58 = 1.2f;
        }
    }
}

void func_808006F8_chonearmbandit(Actor* arg0, s32 arg1) {
    if (!((OnearmbanditActor*)arg0)->unk78_2 && arg0->unk70_10 != 7) {
        func_80800680_chonearmbandit(arg0, 7);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800740_chonearmbandit.s")
#else
// NONMATCHING: frame is 8 bytes smaller (sp44 at sp+0x3C not sp+0x44) and mul.s operands swapped
void func_80800740_chonearmbandit(Actor* arg0, f32 arg1) {
    f32 sp44[3];
    f32 dt;
    f32 f;
    s32 state;

    if ((s32)arg0->unk64_29) {
        _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
        func_80102BF8(arg0, 0.2f, 6.0f, 220.0f);
        return;
    }
    dt = time_getDelta();
    func_8010D09C(character_getActiveIndex(), sp44, 0.8f);
    state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    if (state == 2 || state == 3 || state == 6) {
        if (_subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, sp44) + arg1);
            _subaddierouteDll_entrypoint_7(arg0, actor_getAdditionalMem(arg0, 1), arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
        }
    } else {
        arg0->unk54 = ml_normalizeAngle_f(func_80102D78(arg0, sp44) + arg1);
    }
    func_800F1DCC(func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.15f, dt * 4.0f, dt * 120.0f), arg0->rotation[1]);
    f = func_80101F24(arg0);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]
        + f * func_800F3780(f, D_808011FC_chonearmbandit, 3));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_808008E0_chonearmbandit.s")
#else
// NONMATCHING: two mul.s have their operands swapped (f * (scale*400) vs (scale*400) * f)
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern f32 func_80101F24(Actor*);
extern f32 func_800F3780(f32, s32[], s32);
extern s32 func_8010B990(Actor*, s32);
extern s32 D_808011FC_chonearmbandit[];

s32 func_808008E0_chonearmbandit(Actor* arg0, s32 arg1) {
    s32 pad[2];
    f32 sp2C;
    f32 sp24;
    f32 f;
    s32 r;

    sp2C = ((f32 *)arg0->actorData)[3];
    if (arg0->unk64_29) {
        sp24 = _subaddiejoy_entrypoint_9(arg0, NULL, 0);
        f = func_80101F24(arg0);
        f = func_800F3780(f, D_808011FC_chonearmbandit, 3);
        ((f32 *)arg0->actorData)[3] = f * (arg0->scale * (sp24 * 400.0f));
    } else {
        f = func_80101F24(arg0);
        f = func_800F3780(f, D_808011FC_chonearmbandit, 3);
        ((f32 *)arg0->actorData)[3] = f * (arg0->scale * 400.0f);
    }
    func_80800740_chonearmbandit(arg0, *(f32 *)&arg1);
    if (arg0->unk64_29) {
        func_8010B990(arg0, 0x205025);
    } else {
        func_8010B990(arg0, 0x5425);
    }
    r = 0;
    if (((f32 *)arg0->actorData)[3] > 0.0f) {
        r = 1;
    }
    ((f32 *)arg0->actorData)[3] = sp2C;
    return r;
}
#endif

extern u32 D_808011F0_chonearmbandit;
extern s32 D_80801364_chonearmbandit;
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 _subaddiejoy_entrypoint_10(Actor*, f32, f32);
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);

void func_80800A14_chonearmbandit(Actor* arg0, f32 arg1) {
    f32 sp2C[3];

    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808011F0_chonearmbandit, arg1)) {
        if (_subaddieskeleton_entrypoint_2(arg0->unk0, 5, sp2C)) {
            if (arg0->position[1] < sp2C[1]) {
                sp2C[1] = arg0->position[1];
            }
            func_800BBCB8(sp2C, sp2C, 0.7f, 6, &D_80801364_chonearmbandit);
        }
        _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800AB8_chonearmbandit.s")
#else
// NONMATCHING: frame 8 bytes too big (sp38 at sp+0x40 not sp+0x38, sp44 at sp+0x4C not sp+0x44)
void func_80800AB8_chonearmbandit(Actor* arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 angle;
    f32 diff;
    Actor* spawn;
    f32* pos;

    if (!_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp38)) {
        ml_vec3f_copy(sp38, arg0->position);
        sp38[1] += arg0->scale * 60.0f;
    }
    spawn = func_80108528(0x35B, sp38, (s32)arg0->rotation[1], &arg0);
    func_80102FDC(spawn, arg0->scale);
    func_8010D09C(character_getActiveIndex(), sp44, 0.8f);
    sp44[1] += 60.0f;
    pos = spawn->position;
    if ((s32)arg0->unk64_29) {
        angle = ml_normalizeAngle_f(func_800F1DF4(pos, sp44));
        if (func_800F20BC(angle, arg0->rotation[1], 8.0f)) {
            spawn->rotation[1] = angle;
        } else {
            spawn->rotation[1] = arg0->rotation[1];
        }
    } else {
        spawn->rotation[1] = ml_normalizeAngle_f(func_800F1DF4(pos, sp44));
        diff = func_800F1DCC(spawn->rotation[1], arg0->rotation[1]);
        if (diff < -60.0f) {
            spawn->rotation[1] = arg0->rotation[1] - 60.0f;
        } else if (diff > 60.0f) {
            spawn->rotation[1] = arg0->rotation[1] + 60.0f;
        }
    }
    spawn->rotation[0] = ml_normalizeAngle_f(func_800F1828(pos, sp44));
    if (spawn->rotation[0] > 180.0f) {
        if (spawn->rotation[0] < 350.0f) {
            spawn->rotation[0] = 350.0f;
        }
    } else if (spawn->rotation[0] > 10.0f) {
        spawn->rotation[0] = 10.0f;
    }
    func_80108944(spawn, arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/onearmbandit/func_80800D00_chonearmbandit.s")
#else
// NONMATCHING: frame 8 bytes too small; 359.0f lands in .rodata not R_808011E4 (earlier float fns still pragmas)
void func_80800D00_chonearmbandit(Actor* arg0) {
    s32 sp4C;
    Actor* obj;
    f32 sp38[3];
    f32 sp34;
    s32 sp30;
    f32* pos;

    obj = func_80106790(func_80101080());
    _chexploder_entrypoint_9(obj, 3, 0);
    _chexploder_entrypoint_9(obj, 4, 1);
    _chexploder_entrypoint_6(obj, 1000.0f, 1200.0f);
    _subaddiefade_entrypoint_9(arg0, &sp4C);
    _subaddiefade_entrypoint_11(obj, &sp4C);
    pos = arg0->position;
    _subaddieaudioquick_entrypoint_2(arg0, pos, &D_8080139C_chonearmbandit);
    _subaddiejoy_entrypoint_10(arg0, 1.4f, 0.3f);
    *(u8 *)((u8 *)arg0 + 0x64) &= 0xFFFE;
    if ((sp30 = func_80800E78_chonearmbandit(arg0))) {
        collectable_spawnItem(sp30, 8, pos, 1, NULL);
    } else if (func_8010A430(arg0)) {
        sp34 = rand_fBounded(0.0f, 359.0f);
        sp30 = rand_percentChance(0.5f) ? 0x18 : 0x19;
        func_80103DFC(arg0, sp38);
        _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, sp30, *(s32 *)&sp38[0], *(s32 *)&sp38[1], *(s32 *)&sp38[2], *(s32 *)&sp34);
    }
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}
#endif

extern s32 collectable_isSpawned(s32, s32);

s32 func_80800E78_chonearmbandit(Actor* arg0) {
    s32 temp = arg0->unk74_7 - 0x31;

    if (collectable_isSpawned(temp, 8)) {
        return 0;
    }
    return temp;
}

extern f32 time_getDelta(void);
extern s32 timer_reachedZero_dupe(f32*);
extern void _subaddiefade_entrypoint_3(Actor*);
extern s32 func_8001210C(s32);
extern s32 actor_disableCollision(Actor*);
void func_80801114_chonearmbandit(Actor* arg0);
s32 func_80801154_chonearmbandit(Actor* arg0);

void func_80800EBC_chonearmbandit(Actor* arg0) {
    f32 dt;

    dt = time_getDelta();
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        if (!arg0->unk7C_12 && !arg0->unk64_20) {
            actor_disableCollision(arg0);
            _subaddiefade_entrypoint_3(arg0);
            arg0->unk64_20 = 1;
        }
    }
    arg0->unk54 += dt * ((f32 *)arg0->actorData)[4];
    if (func_8001210C(1)) {
        func_80801114_chonearmbandit(arg0);
    }
    if (arg0->unk70_10 == 1) {
        func_80801154_chonearmbandit(arg0);
    }
}

void func_80800F80_chonearmbandit(Actor* arg0) {
    f32 s;
    f32 f;

    if (rand_percentChance(0.5f)) {
        s = -1.0f;
    } else {
        s = 1.0f;
    }
    ((f32 *)arg0->actorData)[4] = rand_fBounded(600.0f, 800.0f) * s;
    arg0->unk58 = 4.0f;
    ((f32 *)arg0->actorData)[3] = 1000.0f;
}

void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1);

s32 func_80801008_chonearmbandit(Actor* arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        func_808010AC_chonearmbandit(arg0, *(s32 *)&arg2);
        return 1;
    }
    return 0;
}

extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);
extern s32 func_801015D0(Actor*);
extern void func_800DF47C(s32 (*)(Actor*), Actor*);
extern s32 func_8010347C(Unk80132ED0*);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);

void func_80801040_chonearmbandit(Actor* arg0, s32 arg1) {
    f32 sp2C[3];

    ml_vec3f_assign_value(sp2C, arg0->unk50, arg0->unk54, 0.0f);
    func_800DF47C(func_801015D0, arg0);
    func_800DE448(arg0->position, sp2C, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

extern s32 D_808013A4_chonearmbandit;
extern s32 D_808013DC_chonearmbandit;
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern void func_800C4AF0(f32*, void*);

void func_808010AC_chonearmbandit(Actor* arg0, s32 arg1) {
    func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, &D_808013A4_chonearmbandit);
    func_800C4AF0(arg0->position, &D_808013DC_chonearmbandit);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

extern s32 D_808013E8_chonearmbandit;

void func_80801114_chonearmbandit(Actor* arg0) {
    func_800BBCB8((f32 *)((u8 *)arg0 + 4), NULL, arg0->scale, 1, &D_808013E8_chonearmbandit);
}

extern s32 func_8010B990(Actor*, s32);
extern void func_801096C8(Actor*, s32);

s32 func_80801154_chonearmbandit(Actor* arg0) {
    s32 a1;

    a1 = 6;
    if (!arg0->unk64_20) {
        a1 = 0x100006;
    }
    if (func_8010B990(arg0, a1) & 0x30) {
        func_801096C8(arg0, 0);
        func_808010AC_chonearmbandit(arg0, 0);
        return 1;
    }
    return 0;
}
