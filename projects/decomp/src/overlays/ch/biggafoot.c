#include "ch/biggafoot.h"

void func_80102FDC(Actor*, f32);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
u8 func_800C4350(u8, f32*, s16*);
void func_800C32C4(u8 id, s32);
void func_800C3BDC(u8 id);
void func_80102424(Actor*, s32);
void _capod_entrypoint_20(Unk80132ED0 *, s32, s32);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
void character_getCoords(s32, f32[3]);
f32 func_80102D78(Actor*, f32*);
void func_80102BF8(Actor*, f32, f32, f32);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0 *);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _chexploder_entrypoint_6(Actor*, f32, f32);

extern s32 D_80801198_chbiggafoot[];
extern s32 D_80801244_chbiggafoot[];
extern s16 D_80801224_chbiggafoot[];
extern u8 D_80801038_chbiggafoot[];
extern s16 D_80801030_chbiggafoot[];
extern s32 D_80801238_chbiggafoot[];

void func_80800CDC_chbiggafoot(Actor *arg0);
void func_80800E98_chbiggafoot(Actor *arg0);
s32 func_800F6478(s32);
f32 func_800F5BF0(s32, f32*);
int func_800F0008(f32* arg0, f32 arg1, f32* arg2, f32 arg3);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32*, f32, f32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
s32 func_8010C9B0(f32[3], u32);
s32 timer_reachedZero(f32*);
s32 func_800A9C98();
s32 _glcutDll_entrypoint_20();
void actor_mark_delete(Actor*);
void _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
s32 func_801022E4(Actor*);
void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
extern u32 D_808011B4_chbiggafoot[];
extern u32 D_808011C4_chbiggafoot[];
extern u32 D_808011D4_chbiggafoot[];
extern u32 D_808011E4_chbiggafoot[];
extern u32 D_808011F4_chbiggafoot[];
extern u32 D_80801200_chbiggafoot[];
extern u32 D_80801208_chbiggafoot[];
extern u32 D_80801218_chbiggafoot[];
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_800EFE50(f32*, f32*, f32*, f32);
void _chexploder_entrypoint_3(void*, void*, u32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void func_80101FDC(Actor*, u32);
s32 func_8010114C(Unk80132ED0*, ActorEventId, s32);

extern ActorData D_80801094_chbiggafoot;
ActorData* chbiggafoot_entrypoint_0()
{
    return &D_80801094_chbiggafoot;
}
extern ActorData D_808010DC_chbiggafoot;
ActorData* chbiggafoot_entrypoint_1()
{
    return &D_808010DC_chbiggafoot;
}
void func_80800018_chbiggafoot(Actor *arg0) {
    f32 pad[3];
    f32 sp28[3];

    func_80102FDC(arg0, arg0->scale * 1.6f);
    ((f32 *)arg0->actorData)[5] = 0.0f;
    ((f32 *)arg0->actorData)[4] = 0.0f;
    ((f32 *)arg0->actorData)[6] = 0.0f;
    arg0->unk50 = arg0->rotation[1];
    if (func_800A9C98()) {
        flag_setValueTrue(FLAG_1C7_UNK);
        flag_setValueFalse(FLAG_1CC_UNK);
    }
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xA);
    } else if (flag_getValue(FLAG_1CC_UNK)) {
        actor_mark_delete(arg0);
        return;
    } else {
        _subaddiemarker_entrypoint_1(arg0, 800, 0x32, sp28, 1);
        ml_vec3f_copy((f32 *)arg0->actorData, sp28);
    }
    ((f32 *)arg0->actorData)[7] = 3.0f;
}

void func_800F7F98(u32, s32);
void func_80108B04(Actor*, u32);
void _subaddieDll_entrypoint_4(Actor*, u32);
f32 func_80101F24(Actor*);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
f32 func_800F3780(f32, s32[], s32);
void func_80102B2C(Actor*, f32);
s32 func_8010B990(Actor*, s32);
f32 func_80013970(f32);
f32 func_800F15F8(f32, f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _sudeflect_entrypoint_0(f32*, f32, f32, s32);
void _sudeflect_entrypoint_3(f32*, f32*, void*, void*, s32);
void _sudeflect_entrypoint_4(s32, f32*);
f32 time_getDelta(void);
void func_80800980_chbiggafoot(Actor *arg0);
s32 func_808009EC_chbiggafoot(Actor *arg0);
s32 func_808008FC_chbiggafoot(Actor *arg0);
void func_808008D4_chbiggafoot(Actor *arg0);
void func_80800C04_chbiggafoot(Actor *arg0);
void func_80800BA4_chbiggafoot(Actor *arg0);
void func_80800A9C_chbiggafoot(Actor *arg0);
extern s32 D_80801124_chbiggafoot[];
extern u32 D_8080113C_chbiggafoot[];
extern u32 D_80801148_chbiggafoot[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800100_chbiggafoot.s")
#else
// NONMATCHING: frame 0x58 vs 0x50 (8 bytes extra local space), jump table / 0.35f via .rodata
void func_80800100_chbiggafoot(Actor *arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 *pos;

    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            func_80800980_chbiggafoot(arg0);
            if (func_808009EC_chbiggafoot(arg0)) {
                func_800F7F98(character_getActiveIndex(), 1);
                func_80102424(arg0, 4);
                func_80108B04(arg0, 0);
                _subaddieDll_entrypoint_4(arg0, 1);
            } else if (func_808008FC_chbiggafoot(arg0)) {
                arg0->unk64_20 = 0;
                func_80102424(arg0, 3);
            } else {
                func_808008D4_chbiggafoot(arg0);
            }
            break;
        case 2:
            func_80800980_chbiggafoot(arg0);
            break;
        case 3:
            if (!arg0->unk64_20) {
                if (func_80101F24(arg0) > 0.35f) {
                    actor_enableCollision(arg0);
                }
            }
            func_80800980_chbiggafoot(arg0);
            if (func_80101DDC(arg0)) {
                actor_disableCollision(arg0);
                func_80101FDC(arg0, 1);
            }
            break;
        case 4:
            arg0->unk54 = arg0->unk50;
            func_80102BF8(arg0, 0.15f, 5.0f, 120.0f);
            break;
        case 5:
            if (func_80101E14(arg0, 0.9f)) {
                func_80800BA4_chbiggafoot(arg0);
            }
            break;
        case 6:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 7);
            }
            func_80800C04_chbiggafoot(arg0);
            break;
        case 7:
            func_80800C04_chbiggafoot(arg0);
            break;
        case 9:
            arg0->unk54 = func_80102D78(arg0, (f32 *)arg0->actorData);
            *(f32 *)&arg0->actorData[3] = func_800F3780(func_80101F24(arg0), D_80801124_chbiggafoot, 3) * 400.0f;
            func_80102B2C(arg0, time_getDelta() * 100.0f);
            func_8010B990(arg0, 0x1005);
            break;
        case 8:
        default:
            break;
    }
    if ((s32)arg0->unk70_10 >= 5 && (s32)arg0->unk70_10 < 10) {
        *(f32 *)&arg0->actorData[6] += time_getDelta() * 400.0f;
        *(f32 *)&arg0->actorData[5] = ml_map_f(func_80013970(*(f32 *)&arg0->actorData[6]), -1.0f, 1.0f, -0.2f, 0.0f);
        *(f32 *)&arg0->actorData[4] = func_800F15F8(*(f32 *)&arg0->actorData[4], 1.0f, time_getDelta());
    }
    pos = arg0->position;
    ml_vec3f_copy(sp44, pos);
    if (_sudeflect_entrypoint_0(pos, 140.0f, 160.0f, 10) & 2) {
        _sudeflect_entrypoint_4(9, pos);
    }
    ml_translateAngleDist(sp44, arg0->unk50, -250.0f);
    ml_vec3f_assign_value(sp38, 0.0f, arg0->unk50, 0.0f);
    _sudeflect_entrypoint_3(sp44, sp38, D_8080113C_chbiggafoot, D_80801148_chbiggafoot, 2);
    func_80800A9C_chbiggafoot(arg0);
}
#endif

void func_808004B0_chbiggafoot(s32 arg0)
{
    flag_setValueFalse(FLAG2_6CD_UNK);
}

void func_80800840_chbiggafoot(Actor *arg0, s32 arg1, s32 arg2);
void _capod_entrypoint_3(s32);
void func_8010D930(s32, s32, f32 *, s32 *);
extern f32 ml_clamp_f(f32, f32, f32);
s32 func_800B2768(s32);
s32 func_80103CB8(Actor *, s32);
s32 func_800B2840(s32);
void _dbmorph_entrypoint_3(s32, s32, s32, s32, f32 *);
s32 func_801015D0(Actor *);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
f32 func_800F1DF4(f32 *, f32 *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
f32 ml_vec3f_distance(f32 *, f32 *);
extern f32 D_80801154_chbiggafoot[];
extern s32 D_8080115C_chbiggafoot[];
extern s32 D_80801170_chbiggafoot[];
extern f32 D_80801188_chbiggafoot[];
s32 _capod_entrypoint_17(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_808004D4_chbiggafoot.s")
#else
// NONMATCHING: frame 0x58 vs 0x60, saved-register use (s0 holds arg2/p in the original), a few delay slots, jump table via .rodata
s32 func_808004D4_chbiggafoot(Actor *arg0, s32 arg1, s32 arg2) {
    f32 sp50[2];
    f32 sp40[3];
    s32 sp30;
    s32 sp2C;
    Actor *p;
    f32 *s0;
    f32 t;

    switch (arg1) {
        case 46:
            func_80800840_chbiggafoot(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 11:
            if (arg2 == 0x50) {
                flag_setValueTrue(FLAG_1CC_UNK);
                actor_mark_delete(arg0);
                _capod_entrypoint_3(0);
                return 4;
            }
            return 3;
        case 14:
            if (arg2 == 0x5A) {
                p = func_80106790(arg0->unk3C);
                s0 = D_80801154_chbiggafoot;
                do {
                    if (_capod_entrypoint_17(*s0++)) {
                        func_8010D930(4, p->unk70_0, p->position, D_8080115C_chbiggafoot);
                        return 3;
                    }
                } while (s0 != (f32 *)D_8080115C_chbiggafoot);
            }
            return 3;
        case 63:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 1;
            func_8010D930(1, arg0->unk70_0, arg0->position, D_80801170_chbiggafoot);
            if (!arg0->unk64_19) {
                arg0->unk64_19 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x12B1, 0xE, arg0->position, 0xA8);
            }
            return 1;
        case 31:
            t = ml_clamp_f(*(f32 *)&arg0->actorData[5] + *(f32 *)&arg0->actorData[4], 0.0f, 1.0f);
            sp50[1] = t;
            sp50[0] = t;
            sp2C = func_800B2768(arg2);
            sp30 = func_80103CB8(arg0, arg2);
            _dbmorph_entrypoint_3(sp2C, sp30, func_800B2840(arg2), 1, sp50);
            func_801015D0(arg0);
            return 1;
        case 82:
            _gcdialogcamera_entrypoint_3(D_80801188_chbiggafoot, arg0->scale);
            return 1;
        case 61:
            func_800F7F98(character_getActiveIndex(), 0);
            ml_vec3f_copy(sp40, arg0->position);
            ml_translateAngleDist(sp40, arg0->unk50 - 40.0f, 100.0f);
            sp40[1] += 60.0f;
            p = func_80108528(0x44E, (f32 *)arg0->actorData, (s32)func_800F1DF4((f32 *)arg0->actorData, sp40), &arg0);
            p->unk3C = arg0->unk0;
            arg0->unk3C = p->unk0;
            ml_vec3f_copy((f32 *)p->actorData, sp40);
            ml_vec3f_copy((f32 *)&p->actorData[4], (f32 *)arg0->actorData);
            t = ml_vec3f_distance((f32 *)arg0->actorData, sp40) / 1600.0f;
            *(f32 *)&p->actorData[3] = t;
            p->unk58 = t;
            _capod_entrypoint_2(arg0->unk0, 0x23, 0);
            _capod_entrypoint_6(p->unk0, 0x5A, 0x30);
            return 1;
        case 10:
            func_80102424(arg0, 5);
            return 1;
        default:
            return 0;
    }
}
#endif

void func_80800840_chbiggafoot(Actor *arg0, s32 arg1, s32 arg2) {
    arg0->unk58 = 1.5f;
    switch (arg1) {
        case 0x12B1:
            break;
        case 0x12B2:
            ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
            ml_translateAngleDist((f32 *)arg0->actorData, arg0->unk50, 1000.0f);
            func_80102424(arg0, 9);
            _capod_entrypoint_6(arg0->unk0, 0x50, 0x2010);
            break;
        default:
            func_80102424(arg0, 1);
            break;
    }
}

void func_808008D4_chbiggafoot(Actor *arg0) {
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80801198_chbiggafoot);
}

s32 func_808008FC_chbiggafoot(Actor *arg0) {
    f32 sp24[3];
    f32 tmp;
    s32 idx;

    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    idx = character_getActiveIndex();
    if (!func_800F6478(idx)) {
        return 0;
    }
    tmp = func_800F5BF0(idx, sp24);
    return func_800F0008(sp24, tmp, arg0->position, 180.0f);
}

void func_80800980_chbiggafoot(Actor *arg0) {
    f32 sp1C[3];

    if (func_800F6438(character_getActiveIndex())) {
        character_getCoords(character_getActiveIndex(), sp1C);
        arg0->unk54 = func_80102D78(arg0, sp1C);
        func_80102BF8(arg0, 0.15f, 5.0f, 120.0f);
    }
}

s32 func_808009EC_chbiggafoot(Actor *arg0) {
    s32 sp1C;

    sp1C = func_8010C9B0(arg0->position, 800);
    flag_setValue(FLAG2_6CD_UNK, sp1C);
    if (!sp1C) {
        *(f32 *)&arg0->actorData[7] = 3.0f;
        return 0;
    }
    if (!func_800F6478(character_getActiveIndex())) {
        return 0;
    }
    if (flag_getValue(FLAG3_9FB_UNK) && flag_getValue(FLAG_1C7_UNK)) {
        return timer_reachedZero((f32 *)&arg0->actorData[7]);
    }
    return 0;
}

void func_80800A9C_chbiggafoot(Actor *arg0) {
    f32 *pos;

    switch (func_801022E4(arg0)) {
        case 0x389:
            pos = arg0->position;
            _subaddieaudioquick_entrypoint_3(arg0, pos, D_808011B4_chbiggafoot, 0.75f);
            _subaddieaudioquick_entrypoint_4(arg0, pos, D_808011D4_chbiggafoot, D_808011F4_chbiggafoot);
            _subaddieaudioquick_entrypoint_4(arg0, pos, D_808011C4_chbiggafoot, D_808011E4_chbiggafoot);
            break;
        case 0x38B:
            pos = arg0->position;
            _subaddieaudioquick_entrypoint_3(arg0, pos, D_80801200_chbiggafoot, 0.12f);
            _subaddieaudioquick_entrypoint_3(arg0, pos, D_80801208_chbiggafoot, 0.62f);
            break;
        case 0x38A:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801218_chbiggafoot, 0.35f);
            break;
    }
}

void func_80800BA4_chbiggafoot(Actor *arg0) {
    func_80102424(arg0, 6);
    arg0->unk3C = NULL;
    arg0->unk6C_0 = 0;
    *(f32 *)&arg0->actorData[3] = 1.0f;
    _capod_entrypoint_20(arg0->unk0, D_80801030_chbiggafoot[0], 0x10);
    func_80800CDC_chbiggafoot(arg0);
}

void func_80800C04_chbiggafoot(Actor *arg0) {
    if (timer_reachedZero((f32 *)&arg0->actorData[3])) {
        arg0->unk6C_0++;
        if (arg0->unk6C_0 == 4) {
            _capod_entrypoint_20(arg0->unk0, 0x7F, 0x10);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12B2, 6, arg0->position, 0xA8);
            func_80102424(arg0, 8);
        } else {
            _capod_entrypoint_20(arg0->unk0, D_80801030_chbiggafoot[arg0->unk6C_0], 0x10);
            func_80800CDC_chbiggafoot(arg0);
            *(f32 *)&arg0->actorData[3] = 1.0f;
        }
    }
}

void func_80800CDC_chbiggafoot(Actor *arg0) {
    u8 id;

    id = func_800C4350(0, NULL, D_80801224_chbiggafoot);
    func_800C32C4(id, D_80801038_chbiggafoot[arg0->unk6C_0]);
    func_800C3BDC(id);
}

void func_80800D38_chbiggafoot(Actor *arg0) {
    func_80102FDC(arg0, 1.4f);
}

void func_80800D5C_chbiggafoot(Actor *arg0) {
    s32 sp3C;
    f32 t;
    f32 sp2C[3];

    sp3C = timer_reachedZero(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 0.0f, *(f32 *)&arg0->actorData[3], 1.0f, 0.0f);
    func_800EFE50(arg0->position, (f32 *)&arg0->actorData[4], (f32 *)arg0->actorData, t);
    func_80800E98_chbiggafoot(arg0);
    if (arg0->unk70_10 == 1 && sp3C) {
        ml_vec3f_copy(sp2C, arg0->position);
        _chexploder_entrypoint_3(arg0, sp2C, 0xB);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801238_chbiggafoot);
        func_80101FDC(arg0, 2);
        func_8010114C(arg0->unk3C, 0xA, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800E2C_chbiggafoot.s")
#else
// NONMATCHING: original has an extra unreachable `b` before the final `move v0,zero`; everything else identical
s32 func_80800E2C_chbiggafoot(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *p;

    if (arg1 == 0x90) {
        p = func_80106790(func_80101080());
        _chexploder_entrypoint_9(p, 1, 2);
        _chexploder_entrypoint_6(p, 400.0f, 500.0f);
        return 1;
    }
    return 0;
}
#endif

void func_80800E98_chbiggafoot(Actor *arg0) {
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80801244_chbiggafoot);
}
