#include "common.h"

/* prototypes for this unit */
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void chlavagargoyle_entrypoint_1(s32, f32*);
extern s32 D_80800ED8_chlavagargoyle;
f32 rand_fBounded(f32, f32);
s32 func_80105010(Actor*);
void func_80800000_chlavagargoyle(Actor*);
s32 rand_iBounded(s32, s32);
void func_800C8CB8(s32, f32[3]);
void func_800C8E84(s32, u32[3]);
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} GargoyleVec3i;
extern GargoyleVec3i D_80800E44_chlavagargoyle;
void func_8080099C_chlavagargoyle(Actor*, f32*);
s32 func_8010C710(Actor*);
s32 func_8010CD88(Actor*, f32, f32);
u32 character_getActiveIndex(void);
s32 func_800F6478(s32);
s32 func_8080064C_chlavagargoyle(Actor*);
s32 func_800B53A4(s32);
void func_800BA544(s32, s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA22C(s32, s32);
void func_800C4140(u32, f32*, u32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void func_800FFA88(Unk80132ED0*);
extern s32 D_80800E50_chlavagargoyle;
extern s32 D_80800E98_chlavagargoyle;
extern void _chlavagargoyle_entrypoint_1();
void func_80800B8C_chlavagargoyle(Actor*, f32*, s32);
s32 func_8010C754(Actor*);
s32 timer_reachedValueInc(f32*, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 time_getDelta(void);
void ml_vec3f_translate_scale(f32*, f32*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_80013970(f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
s32 func_8001210C(s32);
f32 func_80103EAC(Actor*);
s32 func_800BF340(f32*, f32*, f32*, s32, f32);
void func_800EFDE8(f32*, f32*, f32*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
extern s32 D_80800DC4_chlavagargoyle;
extern s32 D_80800DD0_chlavagargoyle;
extern s32 D_80800E08_chlavagargoyle;
s32 func_80108528(s32, f32*, s32, Actor**);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
void func_8010D12C(s32, f32*, f32, s32);
void func_800F18FC(f32*, f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void _chskeletonexplode_entrypoint_6(Actor*, f32*, s32, u16);
s32 func_80107070(Actor*, s32);
void func_80102424(Actor*, s32);
void func_80101010(f32*);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chskeletonexplode_entrypoint_4(Actor*, s32);
extern s32 D_80800D3C_chlavagargoyle;
void func_8010C908(Actor*, f32*);
s32 timer_reachedZero_dupe(f32*);
f32 func_80101F24(Actor*);
s32 func_80101DDC(Actor*);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
void _subaddieaudioloop_entrypoint_5(Actor*, s32, s32, s32, s32*);
s32 func_80101E14(Actor*, f32);
void func_80108B04(Actor*, u32);
s32 func_8010262C(Unk80132ED0*, u32);
f32 func_800F1DF4(f32[3], f32[3]);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_clamp_f(f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
void func_800E0AFC(void*, u8, f32, f32, f32, f32);
extern s32 D_80800D2C_chlavagargoyle;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800000_chlavagargoyle.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8) in the flag byte update
void func_80800000_chlavagargoyle(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    arg0->unk58 = rand_fBounded(5.0f, 8.0f);
    func_80105010(arg0);
    arg0->unk54 = arg0->rotation[1];
}
#endif

typedef struct {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ u32 unk64;
    /* 0x68 */ u8 pad68[0x8];
    /* 0x70 */ u16 unk70;
    /* 0x72 */ u16 unk72;
    /* 0x74 */ u8 pad74[0x4];
    /* 0x78 */ u32 unk78;
} ChLavaGargoyleLocal;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800054_chlavagargoyle.s")
#else
// NONMATCHING: frame 88 vs 80 (sp28/sp48 at 44/80 vs 40/72), register numbers, .rodata vs R_ labels
void func_80800054_chlavagargoyle(Actor* arg0)
{
    s32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    f32 sp2C;
    f32* sp28;

    sp28 = arg0->position;
    func_8010C908(arg0, sp28);
    if ((s32)(((ChLavaGargoyleLocal*)arg0)->unk78 << 29) >= 0) {
        switch ((u32)((ChLavaGargoyleLocal*)arg0)->unk72 >> 10) {
        case 1:
            if ((s32)(((ChLavaGargoyleLocal*)arg0)->unk64 << 2) < 0) {
                if (func_8080064C_chlavagargoyle(arg0) != 0) {
                    if (_subaddiejoy_entrypoint_6(arg0, 1) != 0) {
                        func_80102424(arg0, 2);
                    }
                }
            } else if (timer_reachedZero_dupe(&arg0->unk58) != 0) {
                if (func_8080064C_chlavagargoyle(arg0) != 0) {
                    func_80102424(arg0, 2);
                }
            }
            break;
        case 2:
            sp48 = func_80101F24(arg0);
            if (func_80101DDC(arg0) != 0) {
                if ((s32)(((ChLavaGargoyleLocal*)arg0)->unk64 << 2) < 0) {
                    arg0->unk58 = 4.0f;
                } else {
                    arg0->unk58 = rand_fBounded(5.0f, 8.0f);
                }
                func_80102424(arg0, 1);
                _subaddieaudioloop_entrypoint_2(arg0);
            } else if (0.35f >= sp48) {
                _subaddieaudioloop_entrypoint_5(arg0, (s32)sp28, 1, 0x9C4, &D_80800D2C_chlavagargoyle);
                _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(sp48, 0.0f, 0.35f, 0.8f, 0.9f));
            } else if (0.65f <= sp48) {
                _subaddieaudioloop_entrypoint_5(arg0, (s32)sp28, 1, 0x9C4, &D_80800D2C_chlavagargoyle);
                _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(sp48, 0.65f, 1.0f, 0.9f, 0.8f));
            } else {
                _subaddieaudioloop_entrypoint_2(arg0);
            }
            if (func_80101E14(arg0, 0.18f) != 0) {
                if (func_8080064C_chlavagargoyle(arg0) != 0) {
                    func_80108B04(arg0, 0);
                    func_800C4140(0xA63B5DD1, sp28, 0xFA000FA);
                }
            }
            break;
        case 3:
            break;
        }
    }
    sp4C = func_8010262C(arg0->unk0, 2);
    if (sp4C != 0) {
        character_getCoords(character_getActiveIndex(), sp3C);
        arg0->unk54 = ml_absNormalizeAngle_f(func_800F1DF4(sp28, sp3C) - arg0->rotation[1]);
        sp2C = ml_absNormalizeAngle_f(-75.0f);
        arg0->unk54 = ml_normalizeAngle_f(ml_clamp_f(arg0->unk54, sp2C, ml_absNormalizeAngle_f(75.0f)));
        arg0->unk50 = func_800F1FF0(arg0->unk50, arg0->unk54, 0.5f, 1.0f, 28.0f);
        func_800E0AFC((void*)sp4C, 0x12, -1.0f, 0.0f, arg0->unk50, 0.0f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_80800394_chlavagargoyle.s")
#else
// NONMATCHING: only stack slot offsets of sp24/sp50/sp5C (4 bytes low) and .rodata vs R_ labels
s32 func_80800394_chlavagargoyle(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* sp64;
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    f32* sp24;

    switch (arg1) {
    case 0x3D:
        sp64 = (Actor*)func_80108528(0x402, arg0->position, 0, &arg0);
        character_getCoords(character_getActiveIndex(), sp50);
        sp24 = sp64->position;
        sp64->unk58 = ml_vec3f_distance(sp24, sp50) / 1100.0f;
        func_8010D12C(character_getActiveIndex(), sp50, sp64->unk58, 0);
        sp30 = ml_vec3f_distance(sp24, sp50);
        sp64->unk58 = sp30 / 1100.0f;
        ((f32*)sp64->actorData)[7] = ml_map_f(sp30, 300.0f, 3000.0f, 100.0f, 600.0f);
        func_800F18FC(sp24, sp50, sp5C);
        func_800EEBF0((f32*)((u8*)sp64 + 0x28), sp5C, 1100.0f);
        return 1;
    case 0x40:
        ml_vec3f_getVecFromYaw(sp40, arg0->rotation[1] - 180.0f, 400.0f);
        ml_vec3f_add(sp40, arg0->position);
        _chskeletonexplode_entrypoint_6(arg0, sp40, 0x902, arg0->unk0->unk16);
        func_80107070(arg0, 2);
        func_80102424(arg0, 3);
        return 1;
    case 1:
        arg0->unk58 = 4.0f;
        func_80102424(arg0, 1);
        return 1;
    case 2:
        func_80102424(arg0, 1);
        return 1;
    case 0x97:
        sp30 = func_80103EAC(arg0);
        ml_vec3f_getVecFromYaw(sp34, arg0->rotation[1], sp30);
        sp34[1] = sp34[1] + (sp30 + sp30);
        func_80101010(sp34);
        return 1;
    case 0xF:
        _chskeletonexplode_entrypoint_4(func_80106790(func_80101080()), 2);
        func_800BBCB8(arg0->position, (f32*)arg0->actorData, 1.0f, 2, &D_80800D3C_chlavagargoyle);
        func_800C4140(0x7FFB5C13, arg0->position, 0x4B000FA);
        func_800C4140(0x7FFB5C17, arg0->position, 0x4B000FA);
        return 1;
    }
    return 0;
}
#endif

s32 func_8080064C_chlavagargoyle(Actor* arg0)
{
    f32 f;

    f = func_8010C710(arg0);
    if (!func_8010CD88(arg0, 45.0f, 75.0f)) {
        return 0;
    }
    if (9000000.0f <= f || f < 90000.0f) {
        return 0;
    }
    return func_800F6478(character_getActiveIndex());
}

extern ActorData D_80800D7C_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_0()
{
    return &D_80800D7C_chlavagargoyle;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_808006EC_chlavagargoyle.s")
#else
// NONMATCHING: register numbers, one stack slot (40 vs 44), .rodata vs R_ label
void func_808006EC_chlavagargoyle(Actor* arg0)
{
    s32 sp54;
    f32 sp48[3];
    f32 sp3C[3];
    f32* sp2C;

    sp54 = func_8010C754(arg0);
    if (timer_reachedValueInc((f32*)arg0->actorData + 3, 3.0f) != 0) {
        func_80800B8C_chlavagargoyle(arg0, arg0->position, (s32)arg0->position);
        return;
    }
    ml_vec3f_copy(sp48, arg0->position);
    if (((f32*)arg0->actorData)[3] <= arg0->unk58) {
        ml_vec3f_translate_scale((f32*)arg0->actorData, (f32*)&arg0->actorData[4], time_getDelta());
        ml_vec3f_assign_value(arg0->position, ((f32*)arg0->actorData)[0], (func_80013970(ml_map_f(((f32*)arg0->actorData)[3], 0.0f, arg0->unk58, 0.0f, 180.0f)) * ((f32*)arg0->actorData)[7]) + ((f32*)arg0->actorData)[1], ((f32*)arg0->actorData)[2]);
    } else {
        ((f32*)arg0->actorData)[5] += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale(arg0->position, (f32*)&arg0->actorData[4], time_getDelta());
    }
    func_8080099C_chlavagargoyle(arg0, arg0->position);
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, sp54 < 0x3E8, (u32*)&D_80800DC4_chlavagargoyle);
    _subaddieaudioloop_entrypoint_0(arg0, ml_map_f((f32)sp54, 1000.0f, 0.0f, 0.8f, 1.1f));
    if (func_8001210C(1) != 0) {
        func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800DD0_chlavagargoyle);
        func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800E08_chlavagargoyle);
    }
    if (func_800BF340(sp48, arg0->position, sp3C, 0x20020, func_80103EAC(arg0)) != 0) {
        sp2C = (f32*)arg0->actorData;
        ml_vec3f_assign_value((f32*)arg0->actorData, arg0->position[0], arg0->position[1] + 50.0f, arg0->position[2]);
        func_800C8CB8(arg0->unk14, sp2C);
        ml_getdiff_vec3f(sp2C, arg0->position, sp48);
        func_800EFDE8(sp2C, sp2C, sp3C);
        ml_getdiff_vec3f(sp2C, arg0->position, sp2C);
        func_80800B8C_chlavagargoyle(arg0, arg0->position, (s32)sp2C);
    }
    arg0->rotation[1] += arg0->unk54 * time_getDelta();
    arg0->rotation[0] += arg0->unk50 * time_getDelta();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/gargoyle/func_8080099C_chlavagargoyle.s")
#else
// NONMATCHING: stack slot offsets only; vec3i temp and rand result swapped in frame
void func_8080099C_chlavagargoyle(Actor* arg0, f32* arg1)
{
    GargoyleVec3i sp18;
    s32 sp14;

    sp18 = D_80800E44_chlavagargoyle;
    sp14 = rand_iBounded(0, 10);
    func_800C8CB8(arg0->unk14, arg1);
    sp18.x -= sp14;
    sp18.y -= sp14;
    func_800C8E84(arg0->unk14, (u32*)&sp18);
}
#endif

s32 func_800C8A98(void);
void func_800C8D4C(s32, f32*);
void func_800C8F64(s32, s32);
void func_800C8FE0(s32, s32);

s32 func_80800A2C_chlavagargoyle(Actor* arg0, s32 arg1, f32* arg2)
{
    f32 sp30[2];

    switch (arg1) {
    case 0x3E:
        character_getCoords(character_getActiveIndex(), (f32*)arg0->actorData);
        func_80800B8C_chlavagargoyle(arg0, arg0->position, (s32)arg0->actorData);
        return 1;
    case 0x40:
        func_80800B8C_chlavagargoyle(arg0, arg0->position, (s32)arg0->actorData);
        return 1;
    case 0x95:
        arg0->scale = 0.5f;
        arg0->unk54 = rand_fBounded(180.0f, 360.0f);
        arg0->unk50 = rand_fBounded(180.0f, 360.0f);
        ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
        ((f32*)arg0->actorData)[3] = 0.0f;
        sp30[0] = func_80103EAC(arg0) * 10.0f;
        sp30[1] = func_80103EAC(arg0) * 15.0f;
        arg0->unk14 = func_800C8A98();
        func_800C8F64(arg0->unk14, 3);
        func_800C8D4C(arg0->unk14, sp30);
        func_800C8FE0(arg0->unk14, 1);
        func_800C8CB8(arg0->unk14, arg0->position);
        return 1;
    }
    return 0;
}

void func_80800B8C_chlavagargoyle(Actor* arg0, f32* arg1, s32 arg2)
{
    s32 obj;

    obj = func_800B53A4(6);
    func_800BA544(obj, (s32)&_chlavagargoyle_entrypoint_1);
    func_800BABB8(obj, arg1, arg1, arg0->scale, &D_80800E50_chlavagargoyle);
    func_800BA22C(obj, 6);
    func_800BBCB8(arg1, arg1, arg0->scale, 2, &D_80800E98_chlavagargoyle);
    func_800C4140(0x7FFB5C13, arg0->position, 0x4B000FA);
    func_800C4140(0x7FFB5C17, arg0->position, 0x4B000FA);
    _subaddieaudioloop_entrypoint_2(arg0);
    _chlightfader_entrypoint_1(arg0->unk14, 1.5f, 5);
    func_800FFA88(arg0->unk0);
}

void chlavagargoyle_entrypoint_1(s32 arg0, f32* arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80800ED8_chlavagargoyle);
}

extern ActorData D_80800F20_chlavagargoyle;
ActorData* chlavagargoyle_entrypoint_2()
{
    return &D_80800F20_chlavagargoyle;
}
