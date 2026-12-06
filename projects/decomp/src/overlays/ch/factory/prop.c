#include "common.h"

extern void _subaddiefade_entrypoint_14(Actor*);
extern void func_8010A63C(Actor*);
extern s8 _subaddieaudioloop_entrypoint_3(u8);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern u8 _subaddieaudioquick_entrypoint_1(Actor*, f32*);
extern f32 time_getDelta(void);
extern f32 ml_normalizeAngle_f(f32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 rand_fBounded(f32, f32);
extern void func_80101FDC(Actor*, u32);
extern s32 func_801065A4();
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
extern s32 _glcutDll_entrypoint_19(u32);
extern s32 _glcutDll_entrypoint_20();
extern s32 flag_getValue(GameFlag);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void activePlayer_getCoords(f32*);
extern void func_80090794(f32*);
extern void func_800907C0(f32[3]);
extern void ml_translateAngleDist(f32*, f32, f32);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern void func_800C3058(u8, s32);
extern u8 func_800C4350(u8, f32*, s16*);
extern void func_800C31DC(u8, f32);
extern void func_800C4B70(s32);
extern void func_800C4B64(f32);
extern s32 func_800DB9B0(void);
extern u32 character_getActiveIndex(void);
extern s32 func_800F55FC(s32);
extern void func_800E3980(f32*);
extern s32 func_800D9154(f32*, f32);
extern s32 map_getCurrent(void);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_6(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);
extern void _chdoormake_entrypoint_12(Actor*, s32, s32);
extern void actor_mark_delete(Actor*);
extern Actor* func_80106790(Unk80132ED0*);
extern s16 D_80800D08_chfactoryprop[];
extern s16 D_80800D14_chfactoryprop[];
extern s16 D_80800D24_chfactoryprop[];
extern s32 D_80800CF8_chfactoryprop[];

void func_80800674_chfactoryprop(Actor*);
void func_80800988_chfactoryprop(Actor*);
void func_80800324_chfactoryprop(Actor*);
extern void _chfactoryprop_entrypoint_3();

extern ActorData D_80800C20_chfactoryprop;
ActorData* chfactoryprop_entrypoint_0()
{
    return &D_80800C20_chfactoryprop;
}
extern ActorData D_80800C68_chfactoryprop;
ActorData* chfactoryprop_entrypoint_1()
{
    return &D_80800C68_chfactoryprop;
}
extern ActorData D_80800CB0_chfactoryprop;
ActorData* chfactoryprop_entrypoint_2()
{
    return &D_80800CB0_chfactoryprop;
}
void func_80800024_chfactoryprop(Actor* arg0)
{
    *(f32 *)&arg0->actorData[7] = 1.0f;
    *(f32 *)&arg0->actorData[3] = 1.0f;
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
    arg0->rotation[0] = 30.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/prop/func_80800070_chfactoryprop.s")
#else
// NONMATCHING: register allocation and add.s operand order only
void func_80800070_chfactoryprop(Actor* arg0)
{
    f32 delta;

    delta = time_getDelta();
    if (*(f32 *)&arg0->actorData[4] > 0.0f) {
        if (arg0->unk6C_9 == 0x3B2) {
            func_80800674_chfactoryprop(arg0);
        } else {
            func_80800988_chfactoryprop(arg0);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        arg0->rotation[0] = ml_normalizeAngle_f(*(f32 *)&arg0->actorData[4] * delta + arg0->rotation[0]);
        func_80800324_chfactoryprop(arg0);
        break;
    case 2:
        *(f32 *)&arg0->actorData[4] = func_800F15F8(*(f32 *)&arg0->actorData[4], 0.0f, 40.0f * delta);
        arg0->rotation[0] = ml_normalizeAngle_f(*(f32 *)&arg0->actorData[4] * delta + arg0->rotation[0]);
        if (*(f32 *)&arg0->actorData[4] == 0.0f) {
            func_80101FDC(arg0, 3);
        }
        break;
    }
    if (func_801065A4(arg0) != 0) {
        _glid_entrypoint_0(func_801065A4(arg0), 1, _chfactoryprop_entrypoint_3, arg0->unk0);
    }
}
#endif

void func_808001D8_chfactoryprop(Actor* arg0)
{
    ((u8 *)arg0->actorData)[0] = _subaddieaudioloop_entrypoint_3(((u8 *)arg0->actorData)[0]);
    ((u8 *)arg0->actorData)[4] = _subaddieaudioloop_entrypoint_3(((u8 *)arg0->actorData)[4]);
}

s32 func_80800214_chfactoryprop(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    switch (arg1) {
    case 0x49:
        if (_glcutDll_entrypoint_19(0x45) == 0) {
            return ret;
        }
        func_80101FDC(arg0, 2);
        if (arg0->unk6C_9 == 0x3B2) {
            _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x2910);
        }
        break;
    case 0x4F:
        func_80101FDC(arg0, 2);
        break;
    case 0x95:
        ((u8 *)arg0->actorData)[4] = 0;
        ((u8 *)arg0->actorData)[0] = 0;
        if (flag_getValue(0x18C) != 0 && _glcutDll_entrypoint_19(0x45) == 0 && _glcutDll_entrypoint_20() == 0) {
            func_80101FDC(arg0, 3);
            *(f32 *)&arg0->actorData[4] = 0.0f;
        } else {
            *(f32 *)&arg0->actorData[4] = 400.0f;
            *(f32 *)&arg0->actorData[5] = 0.0f;
        }
        break;
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/prop/func_80800324_chfactoryprop.s")
#else
// NONMATCHING: register allocation, operand order and .rodata slot for the float literals
void func_80800324_chfactoryprop(Actor* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp38;
    f32 delta;
    s32 sp30;
    s32 sp2C;

    if (arg0->unk6C_9 != 0x3B2) {
        return;
    }
    activePlayer_getCoords(sp40);
    if (1700.0f < sp40[2] || sp40[2] < -1700.0f) {
        return;
    }
    if (sp40[0] - arg0->position[0] <= -100.0f) {
        sp38 = ml_map_f(sp40[0] - arg0->position[0], -500.0f, -100.0f, 0.0f, 800.0f);
    } else {
        sp38 = ml_map_f(sp40[0] - arg0->position[0], 800.0f, 4000.0f, 800.0f, 0.0f);
    }
    delta = time_getDelta();
    *(f32 *)&arg0->actorData[5] = func_800F15F8(*(f32 *)&arg0->actorData[5], 0.0f, delta * 400.0f);
    if (sp40[0] < 1300.0f && 0.0f < sp40[0] && sp40[1] < arg0->position[1]) {
        *(f32 *)&arg0->actorData[5] = 600.0f;
    }
    func_80090794(sp4C);
    ml_translateAngleDist(sp4C, 90.0f, (*(f32 *)&arg0->actorData[5] + sp38) * delta);
    func_800907C0(sp4C);
    sp30 = 0;
    if (*(f32 *)&arg0->actorData[5] + sp38 > 240.0000153f) {
        sp30 = 1;
    }
    if (sp30 != 0 || ((u8 *)arg0->actorData)[4] == 0) {
        sp2C = (s32)ml_map_f(*(f32 *)&arg0->actorData[5] + sp38, 0.0f, 800.0f, 8000.0f, 22000.0f);
        ((u8 *)arg0->actorData)[4] = _subaddieaudioloop_entrypoint_7(((u8 *)arg0->actorData)[4], sp40, sp30, D_80800CF8_chfactoryprop, arg0->unk70_0);
        if (((u8 *)arg0->actorData)[4] != 0) {
            func_800C3058(((u8 *)arg0->actorData)[4], sp2C);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/prop/chfactoryprop_entrypoint_3.s")
#else
// NONMATCHING: 0.0f 4th arg via mfc1 a3,$f14 instead of li a3,0; one scheduling move
void chfactoryprop_entrypoint_3(s32 arg0, s32 arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    f32 val;
    u8* end;
    u8 byte;

    val = func_800F12D4(*(f32 *)&func_80106790(arg4)->actorData[4], 0.0f, 160.0f, 0.0f, 64.0f);
    end = arg2 + arg3 * 0x10;
    byte = (u8)(u32)val;
    while (arg2 < end) {
        arg2[0xF] = byte;
        arg2 += 0x10;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/prop/func_80800674_chfactoryprop.s")
#else
// NONMATCHING: stack slots of idx/sp3C are 8 bytes off (0x40/0x44 vs 0x38/0x3C), register numbers, scheduling; .rodata vs R_ labels
void func_80800674_chfactoryprop(Actor* arg0)
{
    f32 sp54;
    f32 sp48[3];
    s32 sp3C;
    s32 idx;
    f32 sp30;
    f32 dist;

    if (func_800DB9B0() == 0) {
        idx = func_800F55FC(character_getActiveIndex());
        activePlayer_getCoords(sp48);
        if (idx & 0x8000000) {
            *(f32 *)&arg0->actorData[7] = 0.3f;
        } else if (idx & 0x30000000) {
            *(f32 *)&arg0->actorData[7] = ml_map_f(sp48[2], -1200.0f, -2400.0f, 1.0f, 0.3f);
        } else {
            *(f32 *)&arg0->actorData[7] = 1.0f;
        }
    } else {
        *(f32 *)&arg0->actorData[7] = 1.0f;
        func_800E3980(sp48);
    }
    *(f32 *)&arg0->actorData[3] = func_800F15F8(*(f32 *)&arg0->actorData[3], *(f32 *)&arg0->actorData[7], time_getDelta());
    dist = arg0->position[0] - sp48[0];
    if (dist < 0.0f) {
        sp3C = (s32)ml_map_f(dist, 0.0f, -8000.0f, 32767.0f, 14000.0f);
    } else {
        sp3C = (s32)ml_map_f(dist, 0.0f, 2000.0f, 32767.0f, 0.0f);
    }
    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800D08_chfactoryprop);
    }
    sp54 = func_800F12D4(*(f32 *)&arg0->actorData[4], 0.0f, 400.0f, 0.4f, 1.0f);
    sp3C = (s32)((f32)sp3C * (func_800F12D4(*(f32 *)&arg0->actorData[4], 0.0f, 400.0f, 0.4f, 1.0f) * *(f32 *)&arg0->actorData[3]));
    func_800C31DC(arg0->unk5F, sp54);
    func_800C3058(arg0->unk5F, sp3C);
    func_800C4350(arg0->unk5F, arg0->position, NULL);
    if (func_800D9154((f32 *)&arg0->actorData[6], ml_map_f(*(f32 *)&arg0->actorData[4], 0.0f, 400.0f, 0.8f, 0.3f)) &&
        *(f32 *)&arg0->actorData[4] > 80.0f && sp3C != 0) {
        if (((u8 *)arg0->actorData)[0] == 0) {
            ((u8 *)arg0->actorData)[0] = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        sp30 = func_800F12D4(*(f32 *)&arg0->actorData[4], 0.0f, 400.0f, 0.2f, 0.5f);
        sp54 = rand_fBounded(-0.05f, 0.05f) + sp30;
        func_800C4B70((s32)(*(f32 *)&arg0->actorData[3] * (f32)sp3C));
        func_800C4B64(sp54);
        func_800C4350(((u8 *)arg0->actorData)[0], arg0->position, D_80800D14_chfactoryprop);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/prop/func_80800988_chfactoryprop.s")
#else
// NONMATCHING: -O0 original: arg0 homed to 0x48(sp) and reloaded before each use (mine keeps it in s0), frame 0x50 vs 0x48, unfilled delay slots
void func_80800988_chfactoryprop(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 s;

    if (func_800DB9B0() != 0) {
        func_800E3980(sp30);
    } else {
        activePlayer_getCoords(sp30);
    }
    ml_vec3f_copy(sp3C, arg0->position);
    sp3C[0] = sp30[0];
    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, sp3C, D_80800D24_chfactoryprop);
    }
    switch (map_getCurrent()) {
    case 0x10F:
        s = 20000;
        if (-1200.0f - sp30[0] < 0.0f) {
            s = (s32)ml_map_f(-1200.0f - sp30[0], 0.0f, -800.0f, 20000.0f, 0.0f);
        }
        break;
    case 0x110:
        s = 20000;
        if (0.0f < arg0->position[1] - sp30[1]) {
            s = (s32)ml_map_f(arg0->position[1] - sp30[1], 0.0f, 4000.0f, 20000.0f, 0.0f);
        }
        break;
    }
    func_800C3058(arg0->unk5F, (s32)(s * func_800F12D4(*(f32 *)&arg0->actorData[4], 0.0f, 400.0f, 0.4f, 1.0f)));
    func_800C4350(arg0->unk5F, sp3C, 0);
}
#endif

s32 func_80800B44_chfactoryprop(Actor* arg0)
{
    func_8010A63C(arg0);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 0x20, 0x18C)) {
        _chdoormake_entrypoint_6(arg0, 2.25f);
        _chdoormake_entrypoint_12(arg0, 0, 0x45);
        _chdoormake_entrypoint_8(arg0, 0xC);
    }
    if (flag_getValue(0x18C) != 0 && _glcutDll_entrypoint_19(0x45) == 0) {
        actor_mark_delete(arg0);
    }
}
