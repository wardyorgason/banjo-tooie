#include "common.h"

/* prototypes for this unit */
s32 func_8010BA80(Actor*, s32, s32);
s32 func_800CC338(f32*, s32, s32);
void* func_800CC63C(s32, s32);
s32 func_8001210C(s32);
f32 _subaddiejoy_entrypoint_3(Actor*);
void _subaddiefade_entrypoint_1(Actor*, s32);
void _subaddiefade_entrypoint_3(Actor*);
s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
void func_80102BAC(Actor*, f32, f32, f32);
f32 ml_absNormalizeAngle_f(f32);
f32 mlAbsF(f32);
f32 ml_vec3f_distance_sq(f32*, f32*);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
void* actor_getAdditionalMem(Actor*, u32);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800BEF00(f32*, f32*, f32*, s32);
void func_800EFE50(f32*, f32*, f32*, f32);
void func_800F5A2C(s32, s32, f32*);
f32 func_800F5F24(u32);
void func_80102424(Actor*, s32);
s32 func_80107070(Actor*, s32);
void func_80101010(f32*);
void func_80101074(void*);
void func_800CF494(void);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32*);
s32 character_getTransform(s32);
s32 character_includedInTransformMask(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad[0x04];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[0x06];
    /* 0x0E */ s16 unkE;
} ToxicCloudGround;

typedef struct {
    /* 0x00 */ u8 pad[0x78];
    /* 0x78 */ u32 pad78_31_6 : 26;
    /* 0x78 */ u32 unk78_5 : 1;
    /* 0x78 */ u32 unk78_4 : 1;
    /* 0x78 */ u32 unk78_3 : 1;
    /* 0x78 */ u32 unk78_2 : 1;
    /* 0x78 */ u32 unk78_1 : 1;
    /* 0x78 */ u32 unk78_0 : 1;
} ToxicCloudFlags;

typedef struct {
    /* 0x00 */ u8 pad[0x64];
    /* 0x64 */ u8 pad64_7 : 7;
    /* 0x64 */ u8 unk64_0 : 1;
} ToxicCloudByte64;

typedef struct {
    /* 0x00 */ u8 pad[0x65];
    /* 0x65 */ u8 pad65_7 : 4;
    /* 0x65 */ u8 unk65_3 : 1;
    /* 0x65 */ u8 pad65_2 : 2;
    /* 0x65 */ u8 unk65_0 : 1;
} ToxicCloudByte65;

void func_80800A34_chfactorytoxiccloud(Actor*, void*);
void func_80800FCC_chfactorytoxiccloud(Actor*, f32*);
s32 func_80800BF8_chfactorytoxiccloud(Actor*, f32*);

extern u32 D_80801434_chfactorytoxiccloud;
extern f32 D_8080155C_chfactorytoxiccloud;
extern s32 D_80801518_chfactorytoxiccloud;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800000_chfactorytoxiccloud.s")
#else
// NONMATCHING: loop counter/pointer in $s0/$s1 swapped
void func_80800000_chfactorytoxiccloud(Actor* arg0)
{
    u8* base;
    s32 i;
    u8* p;

    base = actor_getAdditionalMem(arg0, 0);
    if (((ToxicCloudFlags*)arg0)->unk78_5) {
        arg0->scale = 1.0f;
        _subaddiefade_entrypoint_1(arg0, 0xFF);
        *(f32*)&arg0->actorData[3] = 600.0f;
    } else {
        func_80102424(arg0, 1);
        arg0->unk58 = 0.0f;
        _subaddiefade_entrypoint_1(arg0, 0);
        ((ToxicCloudByte65*)arg0)->unk65_0 = 0;
        arg0->scale = 0.0f;
        actor_disableCollision(arg0);
    }
    ((ToxicCloudByte64*)arg0)->unk64_0 = 1;
    func_80800FCC_chfactorytoxiccloud(arg0, (f32*)1);
    p = base;
    for (i = 0; i < 0x144; i += 0x24) {
        func_80800A34_chfactorytoxiccloud(arg0, p);
        p += 0x24;
    }
}
#endif

s32 func_808000F0_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    s32 sp2C;

    if (func_800CC338(arg1, arg0->unk70_25 - 1, arg0->unk70_4 - 1) == -1) {
        return 0;
    }
    if (!func_80800BF8_chfactorytoxiccloud(arg0, arg1)) {
        return 0;
    }
    sp2C = arg0->unk70_10;
    if (sp2C == 5) {
        return 0;
    }
    if (sp2C == 1) {
        return 0;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x1601)) {
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_808001B8_chfactorytoxiccloud.s")
#else
// NONMATCHING: frame 0x70 vs 0x78 (sp50 vec / temp slots 8 bytes apart), delay-slot fill of first func_80102424 call, .rodata vs R_808013F4 label
void func_80800AD8_chfactorytoxiccloud(Actor*, f32*);
s32 func_808012C4_chfactorytoxiccloud(Actor*);
void func_808010B8_chfactorytoxiccloud(Actor*);
s32 func_80801164_chfactorytoxiccloud(Actor*, s32, s32);
s32 timer_reachedValueInc(f32*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 time_getDelta(void);
f32 rand_f(void);
f32 ml_vec3f_distance(f32*, f32*);
f32 func_800EFB8C(f32*, f32*);
f32 func_800F1DF4(f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_apply_scale(f32*, f32);
void func_800CF2D4(s32);
void actor_enableCollision(Actor*);
s32 _subaddieDll_entrypoint_11(Actor*, s32, s32);
extern s32 D_8080148C_chfactorytoxiccloud;

void func_808001B8_chfactorytoxiccloud(Actor* arg0)
{
    f32 sp6C[3];
    f32 sp68;
    f32 sp5C;
    f32 sp50[3];
    f32 dist;
    f32 speed;
    f32 f2;
    s32 s0;
    s32 i;
    s32 j;
    u8* e;
    u8* p;

    func_80800AD8_chfactorytoxiccloud(arg0, sp6C);
    if (func_808000F0_chfactorytoxiccloud(arg0, sp6C)) {
        func_80102424(arg0, 4);
    } else if (arg0->unk64_19) {
        func_800CF494();
        ((ToxicCloudByte65*)arg0)->unk65_3 = 0;
    }
    if (((ToxicCloudFlags*)arg0)->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
        case 1:
            if (timer_reachedValueInc(&arg0->unk58, 0.3f)) {
                _subaddiefade_entrypoint_1(arg0, 0xFF);
                arg0->scale = 1.0f;
                if (arg0->unk64_29) {
                    func_80102424(arg0, 3);
                } else {
                    func_80102424(arg0, 2);
                }
            } else {
                sp68 = ml_map_f(arg0->unk58, 0.0f, 0.3f, 0.0f, 1.0f);
                _subaddiefade_entrypoint_1(arg0, (u16)(u32)(255.0f * sp68));
                ((ToxicCloudByte65*)arg0)->unk65_0 = 1;
                arg0->scale = sp68;
                actor_enableCollision(arg0);
                arg0->position[1] += 10.0f;
            }
            break;
        case 2:
            if (arg0->unk64_29) {
                func_808010B8_chfactorytoxiccloud(arg0);
            } else {
                *(f32*)&arg0->actorData[3] = func_800F15F8(*(f32*)&arg0->actorData[3], 150.0f, time_getDelta() * 200.0f);
                func_80102BAC(arg0, 0.5f, 0.05f, 5.0f);
                if ((func_80801164_chfactorytoxiccloud(arg0, 0x125, 4) & 4) || rand_f() < 0.004f) {
                    f2 = rand_f() * 360.0f;
                    s0 = (s32)f2;
                    for (j = 0; j != 6; j++) {
                        if (_subaddieDll_entrypoint_11(arg0, s0, (s32)*(f32*)&arg0->actorData[3])) {
                            arg0->unk54 = f2;
                            break;
                        }
                    }
                }
                if (func_800CC338(sp6C, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1) {
                    if (func_808012C4_chfactorytoxiccloud(arg0)) {
                        func_80102424(arg0, 3);
                    }
                }
            }
            func_80800FCC_chfactorytoxiccloud(arg0, 0);
            arg0->position[1] = func_800F15F8(arg0->position[1], *(f32*)&arg0->actorData[7] + 120.0f, time_getDelta() * 100.0f);
            if (*(f32*)&arg0->actorData[4] < arg0->position[1]) {
                arg0->position[1] = *(f32*)&arg0->actorData[4];
            }
            break;
        case 3:
            if (arg0->unk64_29) {
                func_808010B8_chfactorytoxiccloud(arg0);
            } else {
                arg0->unk54 = func_800F1DF4(arg0->position, sp6C);
                func_80102BAC(arg0, 1.0f, 0.1f, 10.0f);
                *(f32*)&arg0->actorData[3] = func_800F15F8(*(f32*)&arg0->actorData[3], 600.0f, time_getDelta() * 500.0f);
                if (func_80801164_chfactorytoxiccloud(arg0, 0x125, 4) & 4) {
                    func_80102424(arg0, 2);
                }
                if (func_800CC338(sp6C, arg0->unk70_25 - 1, arg0->unk70_4 - 1) == -1 || !func_808012C4_chfactorytoxiccloud(arg0)) {
                    func_80102424(arg0, 2);
                }
            }
            func_80800FCC_chfactorytoxiccloud(arg0, 0);
            if (*(f32*)&arg0->actorData[7] < sp6C[1] && sp6C[1] < *(f32*)&arg0->actorData[4]) {
                arg0->position[1] = func_800F15F8(arg0->position[1], sp6C[1], time_getDelta() * 100.0f);
            } else {
                arg0->position[1] = func_800F15F8(arg0->position[1], *(f32*)&arg0->actorData[7] + 120.0f, time_getDelta() * 100.0f);
                if (*(f32*)&arg0->actorData[4] < arg0->position[1]) {
                    arg0->position[1] = *(f32*)&arg0->actorData[4];
                }
            }
            break;
        case 4:
            if (arg0->unk64_29) {
                func_808010B8_chfactorytoxiccloud(arg0);
            } else {
                dist = ml_vec3f_distance(sp6C, arg0->position);
                sp5C = dist / time_getDelta() / 600.0f;
                speed = func_800EFB8C(arg0->position, sp6C);
                f2 = speed / time_getDelta();
                *(f32*)&arg0->actorData[3] = f2;
                if (600.0f < f2) {
                    *(f32*)&arg0->actorData[3] = 600.0f;
                }
                if (1.0f < sp5C) {
                    ml_getdiff_vec3f(sp50, sp6C, arg0->position);
                    ml_vec3f_apply_scale(sp50, 1.0f / sp5C);
                    ml_vec3f_add(arg0->position, sp50);
                } else {
                    arg0->position[0] = sp6C[0];
                    arg0->position[2] = sp6C[2];
                }
                arg0->unk54 = func_800F5F24(character_getActiveIndex());
                func_80102BAC(arg0, 1.0f, 0.1f, 10.0f);
            }
            func_80102424(arg0, 3);
            if (!arg0->unk64_19) {
                func_800CF2D4(4);
                ((ToxicCloudByte65*)arg0)->unk65_3 = 1;
            }
            func_80800FCC_chfactorytoxiccloud(arg0, 0);
            if (*(f32*)&arg0->actorData[7] < sp6C[1] && sp6C[1] < *(f32*)&arg0->actorData[4]) {
                arg0->position[1] = func_800F15F8(arg0->position[1], sp6C[1], time_getDelta() * 100.0f);
            } else {
                arg0->position[1] = func_800F15F8(arg0->position[1], *(f32*)&arg0->actorData[7] + 120.0f, time_getDelta() * 100.0f);
                if (*(f32*)&arg0->actorData[4] < arg0->position[1]) {
                    arg0->position[1] = *(f32*)&arg0->actorData[4];
                }
            }
            break;
        case 5:
            if (!((ToxicCloudFlags*)arg0)->unk78_2) {
                func_80102424(arg0, 2);
            }
            break;
    }
    if (arg0->unk70_10 != 5) {
        if (arg0->unk7C_12) {
            e = actor_getAdditionalMem(arg0, 0);
            p = e + 4;
            for (i = 0; i != 0x144; i += 0x24) {
                if (timer_reachedValueInc((f32*)p, *(f32*)e)) {
                    if (rand_f() < 0.5f) {
                        func_800BBCB8(arg0->position, 0, arg0->scale, 1, &D_8080148C_chfactorytoxiccloud);
                    }
                    func_80800A34_chfactorytoxiccloud(arg0, e);
                }
                p += 0x24;
                e += 0x24;
            }
        }
    }
}
#endif

void func_80800A34_chfactorytoxiccloud(Actor* arg0, void* arg1)
{
    f32* p = arg1;

    p[0] = rand_fBounded(0.5f, 1.0f);
    p[1] = 0.0f;
    p[3] = rand_fBounded(0.4f, 0.5f) + 0.2f;
    p[4] = rand_fBounded(0.7f, 0.9f) + 0.2f;
    ((s32*)arg1)[2] = rand_iBounded(0, 0x10);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800AD8_chfactorytoxiccloud.s")
#else
// NONMATCHING: tail pointer reload uses $t6 where the original uses $v0
void func_80800AD8_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    s32 t;

    t = character_getTransform(character_getActiveIndex());
    if (t == 1 || t == 10 || t == 11) {
        func_800F5A2C(character_getActiveIndex(), 5, sp34);
        func_800F5A2C(character_getActiveIndex(), 2, sp28);
        func_800EFE50(arg1, sp34, sp28, 0.5f);
        ml_vec3f_getVecFromYaw(sp34, func_800F5F24(character_getActiveIndex()), 20.0f);
        sp34[1] += 20.0f;
        ml_vec3f_add(arg1, sp34);
    } else {
        character_getCoords(character_getActiveIndex(), arg1);
        ml_translateAngleDist(arg1, func_800F5F24(character_getActiveIndex()), 30.0f);
        arg1[1] += 140.0f;
    }
}
#endif

s32 func_80800BF8_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    f32 limit;

    limit = (arg0->unk64_29 ? 6.0f : 2.0f) * 25.0f;
    return ml_vec3f_distance_sq(arg1, (f32*)arg0->actorData) < limit * limit;
}

typedef struct {
    f32 v[9][2];
} ToxicCloudOffsets;

extern ToxicCloudOffsets D_808014D0_chfactorytoxiccloud;
extern void _subaddiedraw25d_entrypoint_0(void);
void func_80101870(Actor*, void*);
void _subaddieskeleton_entrypoint_1(Actor*, s32, f32*);
void func_800E3980(f32*);
void func_800EEC30(f32*, f32, f32, f32);
void ml_vec3f_sum(f32*, f32*, f32*);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void* asset_load(s32);
void func_800E24E4(s32, s32);
void func_800E24F8(s32, s32, s32);
void func_800E2440(s32, s32, s32);
void func_800E257C(s32);
void func_800E24B4(s32);
void func_800E2588(s32);
void func_800E2AA4(void*, void*, s32, s32, f32*, f32*);
void func_800F18FC(f32*, f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800C7C_chfactorytoxiccloud.s")
#else
// NONMATCHING: 0.9f literal hoisted once into an fp reg (orig loads it twice) so f22 is spilled; frame 288 vs 296, saved regs, constants order, .rodata vs R_ labels
void func_80800C7C_chfactorytoxiccloud(Actor* arg0, void* arg1)
{
    f32 sp11C[3];
    f32 sp110[3];
    f32 sp108[2];
    void* sp100;
    f32 spEC[3];
    ToxicCloudOffsets sp9C;
    u8* mem;
    u8* e;
    f32* p;
    f32 f20;
    f32 f22;
    f32 f2;
    s32 i;
    s32 alpha;

    func_80101870(arg0, arg1);
    if (!arg0->unk7C_12) {
        return;
    }
    sp100 = asset_load(0x9D0);
    mem = actor_getAdditionalMem(arg0, 0);
    _subaddieskeleton_entrypoint_1(arg0, 4, (f32*)((u8*)arg0 + 0x18));
    func_800E3980(sp11C);
    func_800F18FC((f32*)((u8*)arg0 + 0x18), sp11C, sp108);
    for (i = 0, e = mem; i != 9; i++, e += 0x24) {
        if (*(f32*)e == 0.0f) {
            continue;
        }
        f20 = ml_map_f(*(f32*)(e + 4), 0.0f, *(f32*)e, 0.0f, 1.0f);
        sp9C = D_808014D0_chfactorytoxiccloud;
        p = sp9C.v[i];
        func_800EEC30(sp11C, p[0] + sp108[0], p[1] + sp108[1], arg0->unk64_29 ? 75.0f : 25.0f);
        ml_vec3f_sum(sp110, (f32*)((u8*)arg0 + 0x18), sp11C);
        if (arg0->unk64_29) {
            f22 = *(f32*)((u8*)arg0 + 0x38) * 3.0f;
        } else {
            f22 = *(f32*)((u8*)arg0 + 0x38);
        }
        f2 = ml_mapNormal_f(f20, *(f32*)(e + 0xC), *(f32*)(e + 0x10)) * f22;
        spEC[2] = f2;
        spEC[1] = f2;
        spEC[0] = f2;
        if (f20 < 0.2f) {
            alpha = (s32)ml_map_f(f20, 0.0f, 0.2f, 0.0f, 140.0f);
        } else if (f20 < 0.9f) {
            alpha = 0x8C;
        } else {
            alpha = (s32)ml_map_f(f20, 0.9f, 1.0f, 140.0f, 0.0f);
        }
        if (((ToxicCloudFlags*)arg0)->unk78_2) {
            alpha = alpha >> 1;
        }
        func_800E24E4((s32)_subaddiedraw25d_entrypoint_0, (s32)arg0);
        func_800E24F8(0xA, 0xFF, 4);
        func_800E2440(4, 0x8C, 2);
        func_800E257C(alpha);
        func_800E24B4(0);
        func_800E2588(1);
        func_800E2AA4(arg1, sp100, *(s32*)(e + 8), 0, sp110, spEC);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800FCC_chfactorytoxiccloud.s")
#else
// NONMATCHING: every stack slot 4 bytes high (one extra 4-byte local slot)
void func_80800FCC_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    f32 sp44[3];
    f32 sp34[3];
    f32 sp28[3];
    ToxicCloudGround* g;

    if (func_8001210C(3) && arg1 == NULL) {
        return;
    }
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += 400.0f;
    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] -= 1000.0f;
    if (func_800BEF00(sp44, sp34, sp28, 0)) {
        *(f32*)&arg0->actorData[7] = sp34[1];
    } else {
        *(f32*)&arg0->actorData[7] = arg0->position[1];
    }
    g = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    *(f32*)&arg0->actorData[4] = g->unk4 + (f32)g->unkE - 25.0f;
}
#endif

void func_808010B8_chfactorytoxiccloud(Actor* arg0)
{
    f32 temp;

    temp = _subaddiejoy_entrypoint_3(arg0) * 650.0f;
    func_80102BAC(arg0, 1.5f, 1.0f, 25.0f);
    if (mlAbsF(ml_absNormalizeAngle_f(arg0->unk54 - arg0->rotation[1])) < 90.0f) {
        *(f32*)&arg0->actorData[3] = temp;
    } else {
        *(f32*)&arg0->actorData[3] = temp / 10.0f;
    }
    func_8010BA80(arg0, 0x200026, 0x20);
}

s32 func_80801164_chfactorytoxiccloud(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 temp;
    s32 ret;

    temp = arg0->rotation[1];
    arg0->rotation[1] = arg0->unk54;
    ret = func_8010BA80(arg0, arg1, arg2);
    arg0->rotation[1] = temp;
    return ret;
}

s32 func_808011A0_chfactorytoxiccloud(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 one = 1;

    switch (arg1) {
        case 0x40:
            func_800BBCB8((f32*)arg0->actorData, NULL, arg0->scale, 4, &D_80801518_chfactorytoxiccloud);
            actor_mark_delete(arg0);
            if (arg0->unk64_19) {
                func_800CF494();
                ((ToxicCloudByte65*)arg0)->unk65_3 = 0;
            }
            return 1;
        case 1:
            if (arg0->unk70_10 != one) {
                func_80102424(arg0, 3);
            }
            return 1;
        case 2:
            if (!func_80107070(arg0, 1)) {
                func_80102424(arg0, 6);
                _subaddiefade_entrypoint_3(arg0);
            }
            return 1;
        case 0x38:
            func_80101074(&D_80801434_chfactorytoxiccloud);
            return 2;
        case 0x97:
            func_80101010(&D_8080155C_chfactorytoxiccloud);
            return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_808012C4_chfactorytoxiccloud.s")
#else
// NONMATCHING: register choice, one stack slot, guard branch layout
s32 func_808012C4_chfactorytoxiccloud(Actor* arg0)
{
    Actor* sp68[10];
    f32 sp4C[3];
    f32 dist;
    s32 n;
    s32 i;
    s32 ret;

    n = _subaddiefind_entrypoint_4(0x3FF, sp68, 0xA);
    if (n < 2) {
        return 1;
    }
    ret = 1;
    character_getCoords(character_getActiveIndex(), sp4C);
    dist = ml_vec3f_distance_sq(arg0->position, sp4C);
    for (i = 0; i < n; i++) {
        if (((ToxicCloudFlags*)sp68[i])->unk78_2) {
            continue;
        }
        if (sp68[i] == arg0) {
            continue;
        }
        ret &= dist < ml_vec3f_distance_sq(sp68[i]->position, sp4C);
        if (!ret) {
            return 0;
        }
    }
    return ret;
}
#endif

extern ActorData D_80801568_chfactorytoxiccloud;
ActorData* chfactorytoxiccloud_entrypoint_0()
{
    return &D_80801568_chfactorytoxiccloud;
}
