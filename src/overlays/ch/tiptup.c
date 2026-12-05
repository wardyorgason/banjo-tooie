#include "common.h"
#include "collectableTypes.h"
#include "ca/pod.h"
#include "su/baddieaudioquick.h"

void collectable_spawnItem(u32, CollectableId, f32*, u32, Unk80132ED0*);

/* prototypes for this unit's functions and data */
void func_80800200_chtiptup(Actor*);
void func_808004C4_chtiptup(Actor*);
s32 func_808002F4_chtiptup(Actor*, s32, s32);
void func_80800694_chtiptup(Actor*);
void func_80800808_chtiptup(Actor*, s32, s32);
void func_80800C70_chtiptup(Actor*);
s32 func_80800D78_chtiptup(Actor*, s32, f32);
void func_80800E9C_chtiptup(Actor*);
void func_80800FE8_chtiptup(Actor*);
void func_808010CC_chtiptup(Actor*);
s32 func_80801180_chtiptup(Actor*, s32, s32);
void func_80800534_chtiptup(Actor*, s32, s32);
void func_80800578_chtiptup(Actor*, s32, s32);
void func_80800614_chtiptup(f32*, f32*, s32, f32, s32*);
s32 func_80800774_chtiptup(Actor*, s32, s32);
void func_808007CC_chtiptup(Actor*);
void func_808008B4_chtiptup(Actor*, s32, s32);
void func_80800934_chtiptup(Actor*, s32, s32);

extern s32 D_80801398_chtiptup;
extern s32 D_80801580_chtiptup[];
extern s32 D_808015B0_chtiptup[];
extern s32 D_808015C0_chtiptup[];
extern s32 D_808015CC_chtiptup[];
extern s32 D_808015DC_chtiptup[];
extern s32 D_808015EC_chtiptup[];
extern s32 D_80801600_chtiptup[];
extern s32 D_80801690_chtiptup[];
extern s32 D_808016A0_chtiptup[];
extern s32 D_808016AC_chtiptup[];
extern s32 D_80801520_chtiptup[];
extern s32 D_8080152C_chtiptup[];
extern s32 D_8080154C_chtiptup[];
extern s32 D_80801558_chtiptup[];
extern s32 D_80801568_chtiptup[];

extern void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
extern void _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern void ml_translateAngleDist(f32*, f32, f32);
extern s32 func_80105A5C(Actor*);
extern f32 func_80105AE8(Actor*);
extern void func_80105834(Actor*);
extern s32 func_80101DDC(Actor*);
extern void func_80102424(Actor*, s32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern s32 func_8001210C(s32);
extern s32 func_800D9154(f32*, f32);

extern s32 collectable_isSpawned(s32, CollectableId);
extern s32 _glcutDll_entrypoint_20(void);
extern s32 _subaddiesect_entrypoint_1(Actor*);
extern void _subaddiesect_entrypoint_2(Actor*, s32, s32);
extern Actor* _subaddiefind_entrypoint_2(s32, s32);
extern void actor_mark_delete(Actor*);
extern void func_80105A9C(Actor*, f32);
extern void func_80102424(Actor*, s32);
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern void _gcdialogcamera_entrypoint_4(f32*);
extern void _gcdialogcamera_entrypoint_5(f32*);
extern void _gcdialogcamera_entrypoint_8(void);
extern s32 func_801022E4(Actor*);
extern s32 func_80101E4C(Actor*, f32*);
extern u8 func_800C4350(u8, f32*, s16*);
extern s32 flag_getValue(GameFlag);
extern s32 actor_enableCollision(Actor*);
extern void func_80103110(Actor*, u32);
extern void func_80105BAC(Actor*);
extern u32 character_getActiveIndex(void);
extern void func_800F8300(s32, s32, f32*);
extern void actor_disableCollision(Actor*);
extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern void func_800FC660(s32);
extern s32 func_800D9154(f32*, f32);
extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);
extern void ml_translateAngleDist(f32*, f32, f32);
extern s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
extern void _chbadshad_entrypoint_1(Actor*, f32*, f32);
extern s32 _plsu_entrypoint_3(Unk80132ED0*);
extern void func_800F7BC8(s32, s32, Unk80132ED0*);
extern s32 func_80101DDC(Actor*);
extern void flag_setValueTrue(GameFlag);
extern void func_800F4F34(s32, f32*, f32, f32);

extern ActorData D_80801448_chtiptup;
ActorData* chtiptup_entrypoint_0()
{
    return &D_80801448_chtiptup;
}
extern ActorData D_80801490_chtiptup;
ActorData* chtiptup_entrypoint_1()
{
    return &D_80801490_chtiptup;
}
extern ActorData D_808014D8_chtiptup;
ActorData* chtiptup_entrypoint_2()
{
    return &D_808014D8_chtiptup;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800024_chtiptup.s")
#else
// NONMATCHING: 0.45f loads from .rodata not R_80801340; sp30 at sp+0x34 not sp+0x30
void func_80800024_chtiptup(Actor* arg0)
{
    f32 sp30[3];
    s32* s3C;

    _sudeflect_entrypoint_1(arg0->position, 250.0f, 0.0f, 70.0f, 0xE);
    func_80800694_chtiptup(arg0);
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        func_808004C4_chtiptup(arg0);
        return;
    case 4:
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_80801520_chtiptup, 0.7f)) {
            func_80800614_chtiptup(arg0->position, arg0->position, 8, 1.5f, D_8080152C_chtiptup);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
        }
        return;
    case 5:
        if (!func_80105A5C(arg0) && func_800D9154(&arg0->unk58, 2.4f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801558_chtiptup);
        }
        if (func_8001210C(3) == 0) {
            s3C = (func_80105AE8(arg0) < 0.45f) ? (s32*)0 : D_80801568_chtiptup;
            ml_vec3f_copy(sp30, arg0->position);
            ml_translateAngleDist(sp30, arg0->rotation[1], 50.0f);
            sp30[1] -= 40.0f;
            func_80800614_chtiptup(arg0->position, sp30, 3, 1.0f, s3C);
        }
        func_80105834(arg0);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, (u32)func_80105A5C(arg0) < 1, D_8080154C_chtiptup);
        break;
    }
}
#endif

void func_80800200_chtiptup(Actor* arg0)
{
    Actor* temp;

    if (collectable_isSpawned(0x20, TYPE_1_JIGGY)) {
        if (!_glcutDll_entrypoint_20()) {
            actor_mark_delete(arg0);
            return;
        }
    }
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    temp = _subaddiefind_entrypoint_2(0x359, 0);
    if (temp != NULL) {
        arg0->unk3C = temp->unk0;
    }
    func_80105A9C(arg0, 400.0f);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 6);
    }
}

extern s8 _subaddieaudioloop_entrypoint_3(u8);

void func_808002C8_chtiptup(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x28));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808002F4_chtiptup.s")
#else
// NONMATCHING: case-body block order and register numbers differ only
s32 func_808002F4_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v;
    s32 t;

    switch (arg1) {
    case 0xB:
        if (arg2 == 4) {
            func_808007CC_chtiptup(arg0);
            func_800FFA88(arg0->unk3C);
            actor_mark_delete(arg0);
            return 4;
        }
        return 3;
    case 0x29:
    case 0x2A:
        return 1;
    case 0x2E:
        func_80800578_chtiptup(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x2F:
        func_80800534_chtiptup(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32*)&D_80801398_chtiptup, arg0->scale);
        return 1;
    case 0x57:
        return func_80800774_chtiptup(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        *(u8*)((u8*)arg0 + 0x28) = 0;
        return 1;
    case 0xB8:
        v = arg2 & 0xFFFF;
        t = flag_getValue(0xBD);
        switch (v) {
        case 1:
            return t ? 0xFF8 : 0xFF7;
        case 2:
            return t ? 0xFF8 : 0x104F;
        case 3:
            return t ? 0xFF8 : 0xFF7;
        }
        return 0;
    }
    return 0;
}
#endif

extern s32 D_80801360_chtiptup[];
extern s32 D_80801570_chtiptup[];
extern s32 _subaddiedialog_entrypoint_8(Actor*, f32*, s32, s32, s32);
extern s32 _subaddiedialog_entrypoint_9(Actor*, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808004C4_chtiptup.s")
#else
// NONMATCHING: frame 40 vs 32, and the D_80801360 address is spilled/reloaded where the original re-materialises lui/addiu after the first call
void func_808004C4_chtiptup(Actor* arg0)
{
    s32 v;

    v = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80801570_chtiptup, (s32)D_80801360_chtiptup, 7);
    if (v != 0) {
        if (_subaddiedialog_entrypoint_9(arg0, v, (s32)D_80801360_chtiptup, 7) != 3) {
            func_80800808_chtiptup(arg0, 2, 0);
        }
    }
}
#endif

void func_80800934_chtiptup(Actor*, s32, s32);

void func_80800534_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80800934_chtiptup(arg0, 0x40, 0);
    collectable_spawnItem(0x20, 1, 0, 0, 0);
}

extern u32 character_getActiveIndex(void);
extern void func_800F82D4(s32, s32);
extern void func_80102424(Actor*, s32);
void func_808007CC_chtiptup(Actor*);
void func_808008B4_chtiptup(Actor*, s32, s32);

void func_80800578_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xFFA) {
        func_800F82D4(character_getActiveIndex(), 0);
        func_80102424(arg0, 4);
        func_808008B4_chtiptup(arg0, 4, 0x30);
    } else {
        if (arg0->actorData[5] != 0) {
            func_808007CC_chtiptup(arg0);
        }
        func_80102424(arg0, flag_getValue(0xBE) ? 3 : 1);
    }
}

extern s32 D_80801580_chtiptup[];
extern s32 func_800B53A4(s32);
extern void func_800BABB8(s32, f32*, f32*, s32, s32*);
extern void func_800BA22C(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800614_chtiptup.s")
#else
// NONMATCHING: arg4 is held in $v0 where the original uses $v1 (register choice only)
void func_80800614_chtiptup(f32* arg0, f32* arg1, s32 arg2, f32 arg3, s32* arg4)
{
    s32 tmp;

    tmp = func_800B53A4(arg2);
    func_800BABB8(tmp, arg0, arg1, arg3, D_80801580_chtiptup);
    if (arg4 != 0) {
        func_800BABB8(tmp, arg0, arg1, arg3, arg4);
    }
    func_800BA22C(tmp, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800694_chtiptup.s")
#else
// NONMATCHING: frame 8 bytes too big (sp-48 vs sp-40) and andi/sb swapped
void func_80800694_chtiptup(Actor* arg0)
{
    u8 r;

    switch (func_801022E4(arg0)) {
    case 0x18A:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_808015B0_chtiptup, 0.7f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_808015C0_chtiptup, 0.35f);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32*)D_808015CC_chtiptup, (u32*)D_808015DC_chtiptup);
        break;
    case 0x189:
        if (func_80101E4C(arg0, (f32*)D_80801600_chtiptup) == 0) {
            break;
        }
        r = *(u8*)((u8*)arg0 + 0x28);
        if (r == 0) {
            r = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            *(u8*)((u8*)arg0 + 0x28) = r;
        }
        func_800C4350(r, arg0->position, (s16*)D_808015EC_chtiptup);
        break;
    }
}
#endif

extern s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_80800808_chtiptup(Actor*, s32, s32);

s32 func_80800774_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->actorData[5] != 2) {
            func_80800808_chtiptup(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

extern void _capod_entrypoint_3(u32);

void func_808007CC_chtiptup(Actor* arg0)
{
    if (arg0->actorData[5] != 0) {
        _capod_entrypoint_3(0);
        arg0->actorData[5] = 0;
    }
}

void func_80800808_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[5]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x16, 0);
        /* fallthrough */
    case 1:
    case 3:
        _capod_entrypoint_8(1);
        arg0->actorData[5] = 2;
        _gcdialogcamera_entrypoint_3((f32*)&D_80801398_chtiptup, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
        /* fallthrough */
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_808008B4_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch ((s32)arg0->actorData[5]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x16, arg2);
        /* fallthrough */
    case 2:
    case 3:
        arg0->actorData[5] = 1;
        /* fallthrough */
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

void func_80800934_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[5]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x16, arg2);
        /* fallthrough */
    case 1:
    case 2:
        arg0->actorData[5] = 3;
        /* fallthrough */
    case 3:
        _capod_entrypoint_20(arg0->unk0, arg1, arg2);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_808009B4_chtiptup.s")
#else
// NONMATCHING: stack slots 4 bytes lower, temp register numbers, delay-slot scheduling at the first call, jump table label
extern s32 D_80801620_chtiptup[];
extern s32 D_8080162C_chtiptup[];
extern s32 D_80801638_chtiptup[];
extern s32 D_80801644_chtiptup[];
extern s32 _subaddieskeleton_entrypoint_3(Unk80132ED0*, s32, f32*);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern Actor* func_80106790(Unk80132ED0*);
extern s32 func_80101E14(Actor*, f32);
extern f32 func_80101F24(Actor*);
extern f32 func_800F3780(f32, s32*, s32);
extern void func_80105854(Actor*);
extern s32 func_800F52B8(s32, Unk80132ED0*);
void func_80800E2C_chtiptup(Actor*);

void func_808009B4_chtiptup(Actor* arg0)
{
    f32* q;
    Actor* v;
    f32* pos;

    q = (f32*)arg0->actorData;
    if (_subaddieskeleton_entrypoint_3(arg0->unk0, 4, q)) {
        _chbadshad_entrypoint_1(arg0, q, 0.8f);
    }
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        return;
    case 2:
        func_80800E2C_chtiptup(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
            actor_enableCollision(arg0);
            v = func_80106790(arg0->unk3C);
            func_800F82D4(character_getActiveIndex(), 0);
            _subaddiedialog_entrypoint_11(v->unk0, 0xFF9, 0xC, v->position, 0x54);
        }
        break;
    case 3:
    case 7:
        if (func_80101E14(arg0, 0.2f)) {
            arg0->unk64_19 = arg0->unk64_19 ^ 1;
            if (arg0->unk64_19) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801620_chtiptup);
            }
        }
        break;
    case 4:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_8080162C_chtiptup, 0.4f);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            flag_setValueTrue(0xBE);
            v = func_80106790(arg0->unk3C);
            func_80102424(v, 3);
            pos = v->position;
            _subaddieaudioquick_entrypoint_2(v, pos, D_80801638_chtiptup);
            func_80800808_chtiptup(v, 3, 1);
            _subaddiedialog_entrypoint_11(v->unk0, 0xFFA, 0x46, pos, 0x54);
            _subaddieDll_entrypoint_4(v, 1);
        }
        break;
    case 5:
        func_80800E9C_chtiptup(arg0);
        func_80105A9C(arg0, func_800F3780(func_80101F24(arg0), D_80801644_chtiptup, 3) * 200.0f);
        func_80105854(arg0);
        break;
    case 6:
        func_80800E2C_chtiptup(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 7);
        }
        break;
    }
    if (func_800F52B8(character_getActiveIndex(), arg0->unk0) != 1) {
        func_800F4F34(character_getActiveIndex(), q, 0.0f, 30.0f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80800C70_chtiptup.s")
#else
// NONMATCHING: last lbu/ori/sb use t4/t5 where the original uses t5/t6
void func_80800C70_chtiptup(Actor* arg0)
{
    if (flag_getValue(0xBE)) {
        if (!_glcutDll_entrypoint_20()) {
            actor_mark_delete(arg0);
            return;
        }
    }
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 6);
    } else {
        if (flag_getValue(0xBD)) {
            func_80102424(arg0, 3);
            actor_enableCollision(arg0);
        } else {
            func_80102424(arg0, 1);
            func_80103110(arg0, 0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        }
    }
    func_80105BAC(arg0);
    *(u8*)((u8*)arg0 + 0x95) |= 1;
}
#endif

s32 func_80800D78_chtiptup(Actor* arg0, s32 arg1, f32 arg2)
{
    Actor* found;

    switch (arg1) {
    case 0x40:
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        actor_disableCollision(arg0);
        func_80102424(arg0, 4);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_800FC660(0xE);
        break;
    case 0x95:
        found = _subaddiefind_entrypoint_2(0x358, 0);
        if (found != NULL) {
            arg0->unk3C = found->unk0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
extern u32 D_8080165C_chtiptup[];
extern u32 D_80801668_chtiptup[];
extern u32 D_80801674_chtiptup[];
extern u32 D_8080167C_chtiptup[];

void func_80800E2C_chtiptup(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, (f32 *)arg0->actorData, D_8080165C_chtiptup, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, (f32 *)arg0->actorData, D_80801668_chtiptup, 0.14f);
    _subaddieaudioquick_entrypoint_4(arg0, (f32 *)arg0->actorData, D_80801674_chtiptup, D_8080167C_chtiptup);
}

void func_80800E9C_chtiptup(Actor* arg0)
{
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    s32* tbl;

    if (func_800D9154(&arg0->unk58, 2.2f)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)arg0->actorData, (s32*)D_808016A0_chtiptup);
    }
    if (_subaddieaudioquick_entrypoint_3(arg0, (f32*)arg0->actorData, (u32*)D_80801690_chtiptup, 0.1f)) {
        ml_vec3f_assign_value(sp44, ((f32*)arg0->actorData)[0], arg0->position[1], ((f32*)arg0->actorData)[2]);
        ml_vec3f_assign_value(sp38, ((f32*)arg0->actorData)[0], arg0->position[1], ((f32*)arg0->actorData)[2]);
        ml_vec3f_assign_value(sp2C, ((f32*)arg0->actorData)[0], arg0->position[1], ((f32*)arg0->actorData)[2]);
        ml_translateAngleDist(sp44, arg0->rotation[1], 20.0f);
        ml_translateAngleDist(sp38, arg0->rotation[1] + 70.0f, 10.0f);
        ml_translateAngleDist(sp2C, arg0->rotation[1] - 70.0f, 10.0f);
        sp44[1] = sp44[1] - 10.0f;
        tbl = D_808016AC_chtiptup;
        func_80800614_chtiptup(sp38, sp44, 1, 0.5f, tbl);
        func_80800614_chtiptup(sp2C, sp44, 1, 0.5f, tbl);
    }
}

void func_80800FE8_chtiptup(Actor* arg0)
{
    s32 idx;

    if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, (f32*)arg0->actorData)) {
        _chbadshad_entrypoint_1(arg0, (f32*)arg0->actorData, 1.0f);
    }
    switch (arg0->unk70_10) {
    case 1:
        idx = _plsu_entrypoint_3(arg0->unk0);
        if (idx != -1) {
            func_800F7BC8(idx, 0x53, arg0->unk0);
        }
        break;
    case 2:
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
            flag_setValueTrue(0xBD);
        }
        break;
    case 3:
        func_800F4F34(character_getActiveIndex(), (f32*)arg0->actorData, 30.0f, 80.0f);
        break;
    }
}

extern void func_8010A63C(Actor*);

void func_808010CC_chtiptup(Actor* arg0)
{
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
    _subaddiesect_entrypoint_2(arg0, arg0->unk6C_0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else if (flag_getValue(0xBD)) {
        actor_disableCollision(arg0);
        func_80102424(arg0, 3);
    } else {
        func_8010A63C(arg0);
        func_80102424(arg0, 1);
    }
}

extern void func_8010A624(Actor*);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tiptup/func_80801180_chtiptup.s")
#else
// NONMATCHING: frame 64 vs 72 and every stack slot 8 lower (one extra live 4-byte slot in the original); temp register numbers
s32 func_80801180_chtiptup(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    Actor* a;
    Actor* b;
    Actor* p;

    switch (arg1) {
    case 0x18:
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, arg0->rotation[1] + 40.0f, 150.0f);
        func_800F77E8(character_getActiveIndex(), sp34);
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        func_80102424(arg0, 2);
        actor_disableCollision(arg0);
        a = func_80106790(arg0->unk3C);
        b = func_80106790(a->unk3C);
        func_8010A624(arg0);
        func_80102424(a, 2);
        func_80103110(a, 1);
        *(u8*)((u8*)a + 0x65) |= 1;
        flag_setValueTrue(0xBC);
        func_808008B4_chtiptup(b, 0xB, 0x820);
        break;
    case 0x95:
        p = _subaddiefind_entrypoint_2(0x359, 0);
        if (p != NULL) {
            arg0->unk3C = p->unk0;
        } else {
            arg0->unk3C = NULL;
        }
        break;
    case 0x40:
        p = _subaddiefind_entrypoint_2(0x358, 0);
        if (p != NULL && p->unk70_10 == 1) {
            _subaddiedialog_entrypoint_11(p->unk0, 0x1045, 0xE, p->position, 0x54);
            func_80102424(p, 2);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif
