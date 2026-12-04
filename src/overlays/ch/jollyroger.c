#include "common.h"

void func_80800624_chjollyroger(Actor*, s32, s32);
s32 _glcutDll_entrypoint_20();
void func_80102424(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
s32 flag_getValue(GameFlag);
s32 func_8080059C_chjollyroger(Actor*, s32, s32, s32);
void func_8080056C_chjollyroger(Actor*);
void inventory_showValue(s32);
void _suexpression_entrypoint_18(s32, s32);
s32 func_801022E4(Actor*);
s32 _chbadshad_entrypoint_2(Actor*, s32, f32, s32);
s32 func_80101E14(Actor*, f32);
s32 func_80101DDC(Actor*);
int rand_percentChance(f32);
void func_80103DFC(Actor*, f32*);
s32 _subaddieitem_entrypoint_3(Actor*, s32*, void*);
void func_80800FBC_chjollyroger(Actor*, s32, s32);
s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);
void _subaddieitem_entrypoint_2(s32);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(s32, s32, f32*, s32, s32);
s32 inventory_getValue(s32);
void func_800C01A8(s16, s32);
void func_800C0850();
s32 event_sendToActorsOfType(s32, s32, s32);
extern u32 D_80801200_chjollyroger[];
extern u32 D_80801238_chjollyroger[];
s32 func_80800BA0_chjollyroger(Actor*, s32, s32);
void func_80800D28_chjollyroger(Actor*, s32, s32);
void func_800F8300(s32, s32, f32*);
extern u8 D_808012B8_chjollyroger[];
void func_80105A9C(Actor*, f32);
void func_80105BAC(Actor*);
void func_800F82D4(s32, s32);
void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_4(f32*);
void _gcdialogcamera_entrypoint_5(f32*);
void _gcdialogcamera_entrypoint_8(void);
s32 func_80800DD8_chjollyroger(Actor*, s32, s32);
void func_80800E30_chjollyroger(Actor*);
void func_80800E6C_chjollyroger(Actor *, s32, s32);
void func_80800F3C_chjollyroger(Actor*, s32, s32);
void func_80800CC4_chjollyroger(Actor*);
void _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void func_800F7F98(u32, s32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);
s32 _suexpression_entrypoint_20();
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32*, f32, f32);
s32 func_8010CA74(f32*, s32);
void func_80105230(Actor*, s32);
void func_80105854(Actor*);
void func_8008F8B0();
void func_8008F8D8(s32);
void func_8008F904(void*, s32);
void func_8008F990(s32, f32);
s32 func_8010D5DC(s32, s32);
extern f32 D_808012A8_chjollyroger;
extern f32 D_80801458_chjollyroger;
extern f32 D_80801270_chjollyroger;

extern ActorData D_80801358_chjollyroger;
ActorData* chjollyroger_entrypoint_0()
{
    return &D_80801358_chjollyroger;
}
extern ActorData D_808013A0_chjollyroger;
ActorData* chjollyroger_entrypoint_1()
{
    return &D_808013A0_chjollyroger;
}
extern ActorData D_808013E8_chjollyroger;
ActorData* chjollyroger_entrypoint_2()
{
    return &D_808013E8_chjollyroger;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800024_chjollyroger.s")
#else
// NONMATCHING: stack slot layout (frame 80 vs 72, pos/vec spill slots swapped) and call-argument scheduling; same calls and values
void func_80800024_chjollyroger(Actor* arg0)
{
    f32 tmp[3];
    s32 ex;
    f32* vec;
    f32* pos;

    ex = _suexpression_entrypoint_20();
    if (!flag_getValue(0) && !_glcutDll_entrypoint_20()) {
        inventory_showValue(0x4E);
    }
    _suexpression_entrypoint_10((u32*)ex, arg0->unk0, 0);
    if (func_801022E4(arg0) == 0x155) {
        _suexpression_entrypoint_18(ex, 1);
    }
    pos = arg0->position;
    vec = (f32*)&arg0->actorData[0];
    ml_vec3f_copy(vec, pos);
    if (arg0->unk7C_12) {
        if (_chbadshad_entrypoint_2(arg0, 3, 1.5f, (s32)vec)) {
            _sudeflect_entrypoint_1(vec, 250.0f, 0.0f, 80.0f, 10);
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        func_8080059C_chjollyroger(arg0, (s32)D_80801200_chjollyroger, 7, 2);
        break;
    case 3:
        if (!func_8080059C_chjollyroger(arg0, (s32)D_80801238_chjollyroger, 7, 5)) {
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk64_19) {
                    arg0->unk64_19 = 0;
                } else if (flag_getValue(0xC3)) {
                    if (rand_percentChance(0.35f)) {
                        func_80102424(arg0, 4);
                        arg0->unk64_19 = 1;
                    }
                }
            }
        }
        break;
    case 4:
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        } else {
            func_8080059C_chjollyroger(arg0, (s32)D_80801238_chjollyroger, 7, 6);
        }
        func_8080056C_chjollyroger(arg0);
        break;
    case 6:
        if (func_80101E14(arg0, 0.999f)) {
            func_80102424(arg0, 5);
        }
        break;
    case 7:
    case 8:
        func_80103DFC(arg0, tmp);
        if (_subaddieitem_entrypoint_3(arg0, (s32*)tmp, actor_getAdditionalMem(arg0, 0))) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1004, 0xE, pos, 0x55);
            func_80102424(arg0, flag_getValue(0xC0) ? 5 : 2);
        }
        break;
    case 9:
        func_8080056C_chjollyroger(arg0);
        break;
    case 2:
    case 5:
    default:
        break;
    }
    if (func_801022E4(arg0) == 0x155) {
        arg0->unk94_30 = 0;
    } else {
        arg0->unk94_30 = 1;
    }
}
#endif

s32 _glcutDll_entrypoint_20();
void func_80102424(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void _subaddieitem_entrypoint_0(s32, u32, s32, s32);
void _subaddieitem_entrypoint_1(void*, s32);
s32 flag_getValue(GameFlag);

void func_808002E8_chjollyroger(Actor *arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 9);
    } else if (flag_getValue(0xC0)) {
        func_80102424(arg0, 4);
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0), 0x4E4, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800370_chjollyroger.s")
#else
// NONMATCHING: temp register numbers in case 0x6E (t4 vs v0, t2/t5/t6/t3 vs t5/t3/t4/t6)
s32 func_80800370_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;
    s32 expr;

    switch (arg1) {
    case 0xB:
        switch (arg2) {
        case 1:
            func_800F7F98(character_getActiveIndex(), 0);
            if (!flag_getValue(0xC2) && !flag_getValue(0x41)) {
                func_80800E6C_chjollyroger(arg0, 3, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1002, 0x4E, arg0->position, 0x55);
                return 4;
            }
            func_80800E30_chjollyroger(arg0);
            func_80102424(arg0, 3);
            return 4;
        case 3:
            if (flag_getValue(0xC0)) {
                ret = 0x1043;
            } else {
                ret = 0x1042;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, ret, 0xE, arg0->position, 0x55);
            break;
        }
        return 3;
    case 0x2E:
        func_80800624_chjollyroger(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(&D_808012A8_chjollyroger, arg0->scale);
        break;
    case 0x57:
        return func_80800DD8_chjollyroger(arg0, arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        expr = _suexpression_entrypoint_7(arg0, 1, 0x55);
        _suexpression_entrypoint_12((void*)expr, 60.0f, 20.0f);
        _suexpression_entrypoint_17(expr, 0x3E8);
        break;
    case 0x6E:
        *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & 0xFFFE) | ((arg2 == 0) & 1);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern u32 D_80801430_chjollyroger[];
extern u32 D_8080143C_chjollyroger[];
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);

void func_8080056C_chjollyroger(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, (f32 *)arg0->actorData, D_80801430_chjollyroger, D_8080143C_chjollyroger);
}

extern u8 D_80801456_chjollyroger;
extern u32 D_80801448_chjollyroger[];
void func_80800E6C_chjollyroger(Actor *, s32, s32);
s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32, s32, s32);
s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);

s32 func_8080059C_chjollyroger(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 ret;

    D_80801456_chjollyroger = arg3;
    ret = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80801448_chjollyroger, arg1, arg2);
    if (ret == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, ret, arg1, arg2) != 3) {
        func_80800E6C_chjollyroger(arg0, 3, 0);
    }
    return 1;
}

void func_80800624_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    switch (arg1) {
    case 0x1002:
        if (arg2 > 0) {
            if (inventory_getValue(0x4E) < 2) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1005, 0xE, arg0->position, 0x55);
            } else if (character_includedInTransformMask(character_getActiveIndex(), 0x201)) {
                func_80800FBC_chjollyroger(arg0, 0xD, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1041, 0xE, arg0->position, 0x55);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1225, 0xE, arg0->position, 0x55);
            }
        } else {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1003, 0xE, arg0->position, 0x55);
        }
        break;
    case 0x1041:
        _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
        func_80102424(arg0, flag_getValue(0xC0) ? 8 : 7);
        break;
    case 0x1004:
        event_sendToActorsOfType(0x36A, 7, 0);
        func_80800F3C_chjollyroger(arg0, 3, 0x10);
        break;
    default:
        if (flag_getValue(0xC0)) {
            ret = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801238_chjollyroger, 7);
            switch (ret) {
            case 1:
                if (!collectable_isSpawned(0x24, 1)) {
                    func_800F7F98(character_getActiveIndex(), 1);
                    func_80800F3C_chjollyroger(arg0, 1, 0x20);
                    collectable_spawnItem(0x24, 1, NULL, 1, NULL);
                    return;
                }
            case 2:
                if (!flag_getValue(0xC2) && !flag_getValue(0x41)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1002, 0x4E, arg0->position, 0x55);
                    return;
                }
                func_800C01A8(0x64, 0);
                func_800C0850();
                break;
            }
            func_80800E30_chjollyroger(arg0);
            func_80102424(arg0, 3);
        } else {
            ret = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801200_chjollyroger, 7);
            if (ret == 1 || ret == 2) {
                if (!flag_getValue(0xC2) && !flag_getValue(0x41)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1002, 0x4E, arg0->position, 0x55);
                    return;
                }
                func_800C01A8(0x64, 0);
                func_800C0850();
            }
            func_80800E30_chjollyroger(arg0);
            func_80102424(arg0, 1);
        }
        break;
    }
}

void func_80800930_chjollyroger(Actor* arg0)
{
    f32 sp34[3];
    s32 idx;

    _sudeflect_entrypoint_1(arg0->position, 230.0f, 0.0f, 100.0f, 0xA);
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    switch (arg0->unk70_10) {
    case 1:
        idx = character_getActiveIndex();
        if (character_includedInTransformMask(idx, 0x201)) {
            if (func_8010CA74(arg0->position, 0x4B0)) {
                func_80102424(arg0, 2);
                func_80800F3C_chjollyroger(arg0, 1, 0x220);
                ml_vec3f_copy(sp34, arg0->position);
                ml_translateAngleDist(sp34, arg0->rotation[1] + 20.0f, 250.0f);
                func_8008F8B0();
                func_8008F8D8(1);
                func_8008F904((void*)func_8010D5DC, arg0->unk0);
                func_8008F990((s32)sp34, 250.0f);
            }
        }
        break;
    case 2:
        if (arg0->unk64_20) {
            func_80800CC4_chjollyroger(arg0);
        }
        break;
    case 4:
        func_80105230(arg0, 0);
        func_80105854(arg0);
        if (func_80105A5C(arg0)) {
            flag_setValueTrue(0xC0);
            flag_setValueFalse(0xC3);
            func_80800E30_chjollyroger(arg0);
        }
        break;
    case 5:
        _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80801458_chjollyroger, (s32)&D_80801270_chjollyroger, 7);
        break;
    }
}

void func_80800AEC_chjollyroger(Actor *arg0)
{
    u32 cond;

    cond = (flag_getValue(0xC0) != 0) || (_glcutDll_entrypoint_20() != 0);
    switch (map_getCurrent()) {
    case 0xED:
        if (!cond) {
            actor_mark_delete(arg0);
            break;
        }
        func_80102424(arg0, _glcutDll_entrypoint_20() ? 7 : 5);
        break;
    case 0xF8:
        if (cond) {
            actor_mark_delete(arg0);
        }
        break;
    }
}

s32 func_80800BA0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 expr;

    switch (arg1) {
    case 0x2E:
        func_80800D28_chjollyroger(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x32:
        arg0->unk64_20 = 1;
        func_800F8300(character_getActiveIndex(), 1, arg0->position);
        break;
    case 0x57:
        return func_80800DD8_chjollyroger(arg0, arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32*)D_808012B8_chjollyroger, arg0->scale);
        break;
    case 0x95:
        expr = _suexpression_entrypoint_7(arg0, 1, 0x56);
        _suexpression_entrypoint_12((void*)expr, 60.0f, 20.0f);
        _suexpression_entrypoint_17(expr, 0x3E8);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800CC4_chjollyroger(Actor *arg0)
{
    s32 charIdx;

    charIdx = character_getActiveIndex();
    _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(charIdx, 0x200) ? 0x1054 : 0xFFB, 6, arg0->position, 0x56);
    func_80102424(arg0, 3);
}

void func_80800D28_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xFFB || arg1 == 0x1054) {
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 350.0f);
        func_80105BAC(arg0);
        func_800F82D4(character_getActiveIndex(), 0);
        func_80800F3C_chjollyroger(arg0, 4, 0x30);
    } else {
        func_80102424(arg0, 5);
    }
}

void func_80800DB8_chjollyroger(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 _gcdialogcamera_entrypoint_0(s32, s32);

s32 func_80800DD8_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (arg0->actorData[4] != 2) {
            func_80800E6C_chjollyroger(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void _capod_entrypoint_3(u32);

void func_80800E30_chjollyroger(Actor *arg0)
{
    if (arg0->actorData[4]) {
        _capod_entrypoint_3(0);
        arg0->actorData[4] = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jollyroger/func_80800E6C_chjollyroger.s")
#else
// NONMATCHING: switch value kept in $v0 not $a3; cam pointer in $a0 not $a3
void func_80800E6C_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    f32* camData;

    switch (arg0->actorData[4]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x10, 0);
    case 1:
    case 3:
        _capod_entrypoint_8(1);
        arg0->actorData[4] = 2;
        if (arg0->unk6C_9 == 0x360) {
            camData = &D_808012A8_chjollyroger;
        } else {
            camData = (f32*)D_808012B8_chjollyroger;
        }
        _gcdialogcamera_entrypoint_3(camData, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}
#endif

void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
void _capod_entrypoint_6(Unk80132ED0*, s32, s32);

void func_80800F3C_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
    case 2:
    case 3:
        arg0->actorData[4] = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

void _capod_entrypoint_20(Unk80132ED0*, s32, s32);

void func_80800FBC_chjollyroger(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[4]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
    case 1:
    case 2:
        arg0->actorData[4] = 1;
    case 3:
        _capod_entrypoint_20(arg0->unk0, arg1, arg2);
        break;
    }
}

s32 _chdoormake_entrypoint_0(Actor*, f32, u32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void func_8010A800(Actor*, s32);
void func_8010A63C(Actor*);

void func_8080103C_chjollyroger(Actor *arg0)
{
    if (_chdoormake_entrypoint_0(arg0, -120.0f, 0x8000, 0xC2)) {
        _chdoormake_entrypoint_8(arg0, 1);
        _chdoormake_entrypoint_5(arg0, 3.5f);
    }
    func_8010A800(arg0, 0);
    func_8010A63C(arg0);
}

void func_80801194_chjollyroger(Actor*);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void _chexploder_entrypoint_3(void*, void*, u32);

s32 func_808010A0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    Actor* other;

    switch (arg1) {
    case 0x90:
        func_80801194_chjollyroger(arg0);
        break;
    case 0x40:
        other = _subaddiefind_entrypoint_2(0x360, 0);
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, arg0->rotation[1] - 90.0f, 100.0f);
        sp34[1] += 25.0f;
        _chexploder_entrypoint_3(arg0, sp34, 0x28);
        _subaddiedialog_entrypoint_11(other->unk0, 0x1044, 0x4C, other->position, 0x55);
        func_80102424(other, 2);
        break;
    default:
        return _chdoor_entrypoint_1(arg0, arg1, arg2);
    }
    return 1;
}

void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_12(Actor*, s32);

void func_80801194_chjollyroger(Actor *arg0)
{
    _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x3C);
    flag_setValueTrue(0x41);
}
