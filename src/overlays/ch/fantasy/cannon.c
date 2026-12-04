#include "common.h"

extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void actor_mark_delete(Actor*);
extern s32 func_8010C500(Actor*);
extern u32 character_getActiveIndex(void);
extern s32 func_800F64DC(u32);
extern s32 func_800B5BE4(s32);
extern void character_getCoords(s32, f32[3]);
extern s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 _plsu_entrypoint_3(Unk80132ED0*);
extern s32 timer_reachedZero_dupe(f32*);
extern void func_800C3F48(u32);
void func_808009B8_chfantasycannon(Actor*);

extern s32 D_80800CF8_chfantasycannon[];

s32 func_80800000_chfantasycannon(Actor* arg0)
{
    return flag_getValue(arg0->unk74_7 + 0x55D);
}

void func_80800028_chfantasycannon(Actor* arg0)
{
    flag_setValueTrue(arg0->unk74_7 + 0x55D);
}

s32 func_80800050_chfantasycannon(Actor* arg0)
{
    if (func_8010C500(arg0) == 0) {
        return 0;
    }
    if (func_800F64DC(character_getActiveIndex()) == 0) {
        return 0;
    }
    return 1;
}

void func_808000A4_chfantasycannon(void)
{
    f32 sp2C[3];
    s32 id;

    id = func_800B5BE4(0x1A);
    character_getCoords(character_getActiveIndex(), sp2C);
    sp2C[1] += 60.0f;
    func_800BABB8(id, sp2C, NULL, 1.0f, D_80800CF8_chfantasycannon);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/cannon/func_8080010C_chfantasycannon.s")
#else
// NONMATCHING: only the found-flag stack slot differs (sp+0x34 vs sp+0x3C)
extern s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
extern s32 _subaddieDll_entrypoint_1(Actor*);
extern void func_800FFA88(Unk80132ED0*);
extern s32 _gspropctrl_entrypoint_8(Prop*);
extern void _gspropctrl_entrypoint_11(Prop*, f32[3]);
extern f32 func_800F1DF4(f32[3], f32[3]);
extern void ml_translateAngleDist(f32*, f32, f32);

void func_8080010C_chfantasycannon(Actor* arg0)
{
    Prop* props[20];
    s32 count;
    s32 i;
    s32 found;

    found = 0;
    count = _gccubesearch_entrypoint_9(0x47E, props, 0x14);
    if (_subaddieDll_entrypoint_1(arg0) == 0) {
        func_800FFA88(arg0->unk0);
        return;
    }
    for (i = 0; i < count; i++) {
        if (_gspropctrl_entrypoint_8(props[i]) == arg0->unk74_7) {
            _gspropctrl_entrypoint_11(props[i], (f32*)arg0->actorData);
            ml_translateAngleDist((f32*)arg0->actorData, func_800F1DF4((f32*)arg0->actorData, arg0->position), -70.0f);
            ((f32*)arg0->actorData)[1] += 60.0f;
            found = 1;
            break;
        }
    }
    if (!found) {
        func_800FFA88(arg0->unk0);
        return;
    }
    func_808009B8_chfantasycannon(arg0);
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
}
#endif

extern s32 func_80101E14(Actor*, f32);
extern f32 func_80101F24(Actor*);
extern s32 func_80101DDC(Actor*);
extern void func_800F4CEC(s32, u32);
extern void func_800F4CC0(s32);
extern s32 character_isStable(s32);
extern s32 func_800F7B9C(s32, u32);
extern void func_800F8294(s32, f32*);
extern f32 func_80013970(f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
void func_80800544_chfantasycannon(Actor*, s32);
void func_808008B0_chfantasycannon(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/cannon/func_80800228_chfantasycannon.s")
#else
// NONMATCHING: float/temp register numbers; .rodata labels
void func_80800228_chfantasycannon(Actor* arg0)
{
    f32 g;
    f32 sp38[3];
    f32 f;

    switch (arg0->unk70_10) {
    case 1:
        if (func_80800050_chfantasycannon(arg0)) {
            func_80800544_chfantasycannon(arg0, 3);
        } else {
            g = arg0->scale * 226.0f * 0.75f;
            _sudeflect_entrypoint_0(arg0->position, g, g, 0xE);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk54)) {
            func_80800544_chfantasycannon(arg0, 3);
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.47f)) {
            func_800C3F48(0x7FFB5E0D);
            func_80800544_chfantasycannon(arg0, 4);
        }
        if (func_80101E14(arg0, 0.16f)) {
            func_800F4CEC(character_getActiveIndex(), 0x2E);
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFEF;
        }
        if (func_80101E14(arg0, 0.01f)) {
            func_800C3F48(0x665B5E0C);
        }
        if (func_80101F24(arg0) <= 0.3f) {
            f = ml_map_f(func_80101F24(arg0), 0.0f, 0.16f, 0.0f, 1.0f);
            func_800EFE50(sp38, (f32*)&arg0->actorData[4], arg0->position, f);
            sp38[1] = sp38[1] + func_80013970(f * 180.0f) * 300.0f;
            func_800F8294(character_getActiveIndex(), sp38);
        }
        break;
    case 4:
        if (func_80101DDC(arg0)) {
            func_80800544_chfantasycannon(arg0, 5);
        } else if (0.5f <= func_80101F24(arg0)) {
            func_808000A4_chfantasycannon();
            if (!arg0->unk64_20) {
                if (func_80101E14(arg0, 0.5f)) {
                    *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) | 0x10;
                    func_800F4CC0(character_getActiveIndex());
                }
            }
        }
        func_800F7B9C(character_getActiveIndex(), 0x8C);
        func_808008B0_chfantasycannon(arg0);
        break;
    case 5:
        func_808000A4_chfantasycannon();
        if (character_isStable(character_getActiveIndex())) {
            func_80800544_chfantasycannon(arg0, 6);
        }
        func_800F7B9C(character_getActiveIndex(), 0x8C);
        func_808008B0_chfantasycannon(arg0);
        break;
    case 6:
        if (timer_reachedZero_dupe(&arg0->unk54)) {
            func_80800544_chfantasycannon(arg0, 1);
        } else {
            func_808008B0_chfantasycannon(arg0);
        }
        break;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/cannon/func_80800544_chfantasycannon.s")

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _capod_entrypoint_1();
extern void func_800A516C(f32[3], f32[3], f32[3]);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern f32 ml_vec3f_distance_sq(f32[3], f32[3]);

void func_808008B0_chfantasycannon(Actor* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80800000_chfantasycannon(arg0)) {
        if ((s32)arg0->unk70_10 < 4) {
            _capod_entrypoint_1(mem, mem + 0xC);
        } else {
            func_800A516C(sp4C, (f32*)arg0->actorData, (f32*)(mem + 0x18));
            _capod_entrypoint_1(mem + 0x18, sp4C);
        }
    } else {
        character_getCoords(character_getActiveIndex(), sp34);
        func_800EFE50(sp40, (f32*)(mem + 0x18), (f32*)mem, ml_vec3f_distance_sq(sp34, (f32*)arg0->actorData) / ml_vec3f_distance_sq(arg0->position, (f32*)arg0->actorData));
        func_800A516C(sp4C, sp34, sp40);
        _capod_entrypoint_1(sp40, sp4C);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/cannon/func_808009B8_chfantasycannon.s")
#else
// NONMATCHING: only stack slots differ; local block sits 4 bytes high (mem at sp+0x78 vs sp+0x74)
extern f32 rand_f(void);
extern f32 func_800F1DF4(f32[3], f32[3]);
extern void func_800EEC30(f32[3], f32, f32, f32);
extern void ml_vec3f_sum(f32[3], f32[3], f32[3]);
extern s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
extern void ml_vec3f_apply_scale(f32[3], f32);

void func_808009B8_chfantasycannon(Actor* arg0)
{
    f32 sp88[3];
    f32 sp7C[3];
    f32 angle;
    u8* mem;
    u8* memP;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    angle = func_800F1DF4(arg0->position, (f32*)arg0->actorData) - 180.0f;
    memP = mem + 0x18;
    for (i = 5; i >= 0; i++) {
        func_800EEC30(sp88, rand_f() * 10.0f + 25.0f, (f32)(i * 12) + angle, 2000.0f);
        ml_vec3f_sum((f32*)memP, (f32*)arg0->actorData, sp88);
        if (!func_800BEF00(arg0->position, (f32*)memP, sp7C, 0)) {
            break;
        }
        func_800EEC30(sp88, rand_f() * 10.0f + 25.0f, (f32)(i * -12) + angle, 2000.0f);
        ml_vec3f_sum((f32*)memP, (f32*)arg0->actorData, sp88);
        if (!func_800BEF00(arg0->position, (f32*)memP, sp7C, 0)) {
            break;
        }
    }
    ml_vec3f_sum((f32*)mem, (f32*)memP, arg0->position);
    ml_vec3f_apply_scale((f32*)mem, 0.5f);
}
#endif

extern ActorData D_80800D30_chfantasycannon;
ActorData* chfantasycannon_entrypoint_0()
{
    return &D_80800D30_chfantasycannon;
}
void func_80800B84_chfantasycannon()
{
    func_80101870();
}

void func_80800BA4_chfantasycannon(Actor* arg0)
{
    arg0->rotation[1] = 0.0f;
    if (arg0->unk74_7 == 0x38) {
        actor_mark_delete(arg0);
    }
}

void func_80800BDC_chfantasycannon(Actor* arg0)
{
    u32 ret;

    ret = _plsu_entrypoint_3(arg0->unk0);
    if (ret == 0) {
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            if (!arg0->unk64_20) {
                func_800C3F48(0x731C5699);
                arg0->unk58 = 0.5f;
            }
        }
    }
    arg0->unk64_20 = (ret < 1);
}

extern ActorData D_80800D78_chfantasycannon;
ActorData* chfantasycannon_entrypoint_1()
{
    return &D_80800D78_chfantasycannon;
}
