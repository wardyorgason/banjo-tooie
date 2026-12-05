#include "common.h"

/* prototypes for this unit */
void *actor_getAdditionalMem(Actor *, u32);
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);
s32 func_800E1610(s32, f32, f32, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
f32 time_getDelta(void);
s32 func_800F1EA4(f32 *, f32 *);
void _subaddiefade_entrypoint_3(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);
f32 func_800CEA60(s32);
void func_800FE820(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void character_getCoords(s32, f32 *);
u32 character_getActiveIndex(void);
f32 func_800F5F24(u32);
void func_800F7F98(u32, s32);
void ml_translateAngleDist(f32 *, f32, f32);
void collectable_spawnItem(u32, s32, f32 *, u32, void *);
s32 collectable_isSpawned(s32, s32);
void func_80101FDC(Actor *, u32);
s32 timer_reachedZero(f32 *);
f32 rand_f(void);
s32 rand_i(void);
s32 func_800D395C();
void func_801085CC(s32, void *, s32);
void *func_80106790(Unk80132ED0 *);
void func_80102BF8(Actor *, f32, f32, f32);
s32 func_8010B990(Actor *, s32);
f32 func_8010CD28(Actor *);
f32 ml_normalizeAngle_f(f32);
void _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
s32 _gccubesearch_entrypoint_9(s32, void *, s32);
void func_80102424(Actor *, s32);
s32 actor_disableCollision(Actor *);
void func_80800830_chtntmineshoot(Actor *, s32);
s32 func_80800A1C_chtntmineshoot(Actor *);
s32 func_80101DDC(Actor *);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 func_8001211C(void);
void func_800BA3FC(s32, s32);
void func_800BA22C(s32, s32);
void func_800BA4B0(s32, s32);
extern s32 D_8080287C_chtntmineshoot;
extern s32 D_808028C4_chtntmineshoot;
s32 func_800EA090(void);
s32 ability_getValue(s32);
s32 func_800C964C(s32);
s32 character_getTransform(s32);
s32 func_800DA9E4(s32, s32);
void func_800F49D4(s32, void *, s32);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
extern void _bsfirstp_entrypoint_18();
void func_80801BA0_chtntmineshoot(void);
void func_80801F90_chtntmineshoot(Actor **, s32);
f32 rand_fBounded(f32, f32);
s32 func_800C35E8(u8, f32 *);
void func_800C301C(u8, s32);
void func_800C3058(u8, s32);
void func_800C3BDC(u8);
void func_800C3CE8(u8);
s32 func_80801974_chtntmineshoot(Actor *, s32);
void func_800A7AD4(s32, s32);
u32 _gcgoto_entrypoint_1(u32, u32);
void _glcutDll_entrypoint_6(u32, u32);
void _gcfrontend_entrypoint_10();
void _gcfrontend_entrypoint_11();
void func_80800078_chtntmineshoot(Actor *, f32);
void func_80800150_chtntmineshoot(Actor *);

extern s32 D_80802590_chtntmineshoot;
extern s32 D_8080259C_chtntmineshoot;
void func_800C4AF0(f32 *, void *);
void func_80800000_chtntmineshoot(Actor *arg0)
{
    func_800C4AF0(arg0->position, &D_80802590_chtntmineshoot);
    func_800C4AF0(arg0->position, &D_8080259C_chtntmineshoot);
}

extern s32 D_808025A8_chtntmineshoot;
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);
void func_8080003C_chtntmineshoot(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, 1.0f, 4, &D_808025A8_chtntmineshoot);
}

void func_800187B4(s32, f32, f32, f32);
extern s32 D_808025CC_chtntmineshoot;
void func_80800078_chtntmineshoot(Actor *arg0, f32 arg1)
{
    f32 sp1C[3];

    if (arg0) {
        func_800C4AF0((f32 *)arg0, &D_808025CC_chtntmineshoot);
        if (arg1 != 0.0f) {
            func_800E1610(0, 50.0f, arg1, (f32 *)arg0);
        }
    } else {
        s32 idx;

        idx = character_getActiveIndex();
        character_getCoords(idx, sp1C);
        func_800C4AF0(sp1C, &D_808025CC_chtntmineshoot);
        if (arg1 != 0.0f) {
            func_800E1610(0, 50.0f, arg1, sp1C);
        }
    }
    func_800187B4(0, 0.5f, 2.0f, 0.5f);
}

void _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
extern u32 D_808025DC_chtntmineshoot;
void func_80800150_chtntmineshoot(Actor *arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_808025DC_chtntmineshoot);
    arg0->unk5F = 0;
}

extern s32 D_808025F8_chtntmineshoot;
extern s32 D_80802644_chtntmineshoot;
void func_80800188_chtntmineshoot(f32 *arg0)
{
    f32 sp2C[3];
    s32 idx;

    if (arg0) {
        ml_vec3f_copy(sp2C, arg0);
    } else {
        idx = character_getActiveIndex();
        character_getCoords(idx, sp2C);
        ml_translateAngleDist(sp2C, func_800F5F24(idx), 200.0f);
    }
    func_800BBCB8(sp2C, 0, 1.0f, 1, &D_808025F8_chtntmineshoot);
    func_800BBCB8(sp2C, 0, 1.0f, 1, &D_80802644_chtntmineshoot);
}

void func_80800BCC_chtntmineshoot(Actor *);
void func_80800440_chtntmineshoot(Actor *, s32);
void _subaddierouteDll_entrypoint_3(Actor *, void *, f32 *);
void func_80800228_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    func_80800BCC_chtntmineshoot(arg0);
    func_80800440_chtntmineshoot(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, p + 0x18, arg0->position);
}

s32 func_80800AD0_chtntmineshoot(Actor *);
s32 func_808004BC_chtntmineshoot(Actor *, s32);
s32 func_8010D248(void);
void func_80108B04(Actor *, u32);
f32 func_80103EAC(Actor *);
f32 func_80103EF4(Actor *);
void func_8008FB10(f32 *, f32, s32, f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800280_chtntmineshoot.s")
#else
// NONMATCHING: jtbl label, move a2,zero vs li a2,0
void func_80800280_chtntmineshoot(Actor *arg0)
{
    u8 *p;
    s32 flags;

    p = actor_getAdditionalMem(arg0, 0);
    flags = func_80800AD0_chtntmineshoot(arg0);
    switch (arg0->unk70_10) {
    case 1:
        if (func_8010D248()) {
            func_808004BC_chtntmineshoot(arg0, 2);
        }
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BF8(arg0, 0.1f, 4.0f, 360.0f);
        break;
    case 2:
        if (flags & 4) {
            ((f32 *)arg0->actorData)[3] = 0.0f;
        }
        if (p[0x14] == 4) {
            if (flags & 4) {
                arg0->unk54 = ml_normalizeAngle_f(arg0->rotation[1] + rand_fBounded(140.0f, 220.0f));
                func_808004BC_chtntmineshoot(arg0, 3);
            } else {
                func_808004BC_chtntmineshoot(arg0, 1);
            }
        }
        break;
    case 3:
        func_80102BF8(arg0, 0.75f, 4.0f, 360.0f);
        if (arg0->unk54 == arg0->rotation[1]) {
            func_808004BC_chtntmineshoot(arg0, 1);
        }
        break;
    case 4:
        func_80800000_chtntmineshoot(arg0);
        func_80108B04(arg0, 4);
        break;
    case 5:
        func_8080003C_chtntmineshoot(arg0);
        func_80108B04(arg0, 5);
        break;
    }
    func_8008FB10(arg0->position, func_80103EF4(arg0), 0, func_80103EAC(arg0));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800440_chtntmineshoot.s")
#else
// NONMATCHING: bnel vs beq+nop+b, and order of the two case bodies
void func_80800440_chtntmineshoot(Actor *arg0, s32 arg1)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    if (p[0] != 2) {
        switch (arg1) {
        case 0:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
        case 1:
        case 2:
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
        }
        p[0] = arg1;
    }
}
#endif

s32 func_808004BC_chtntmineshoot(Actor *arg0, s32 arg1)
{
    switch (arg1) {
    case 2:
        func_80102424(arg0, arg1);
        func_80800830_chtntmineshoot(arg0, 1);
        break;
    case 4:
        func_80102424(arg0, 4);
        func_80800830_chtntmineshoot(arg0, 2);
        actor_disableCollision(arg0);
        func_80800440_chtntmineshoot(arg0, 2);
        break;
    case 5:
        func_80102424(arg0, 5);
        func_80800830_chtntmineshoot(arg0, 2);
        actor_disableCollision(arg0);
        func_80800440_chtntmineshoot(arg0, 2);
        func_800187B4(0, 0.5f, 2.0f, 0.75f);
        /* fallthrough */
    default:
        func_80102424(arg0, arg1);
        break;
    }
    return 1;
}

void func_80800BF4_chtntmineshoot(Actor *, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808005AC_chtntmineshoot.s")
#else
// NONMATCHING: bnel vs bne+nop at default, t8 vs t9, a1 from a2 vs zero, dead trailing b/li v0,1
s32 func_808005AC_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    ret = 0;
    switch (arg1) {
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        return 1;
    case 0xA:
        func_80800BF4_chtntmineshoot(arg0, 1);
        return 1;
    case 5:
        func_808004BC_chtntmineshoot(arg0, 5);
        return 1;
    case 0x40:
        event_sendToActorsOfType(0x2BC, 5, 0);
        func_808004BC_chtntmineshoot(arg0, 5);
        func_80800078_chtntmineshoot((Actor *)&arg0->position[0], 0.95f);
        return 1;
    case 0x3F:
        event_sendToActorsOfType(0x2BC, 0x4F, 0);
        func_808004BC_chtntmineshoot(arg0, 4);
        func_80800BF4_chtntmineshoot(arg0, 2);
        return 1;
    case 0x3D:
        if ((s32)(*(u32 *)((u8 *)arg0 + 0x7C) << 19) < 0) {
            func_80801F90_chtntmineshoot(&arg0, arg2);
        }
        actor_mark_delete(arg0);
        break;
    }
    return ret;
}
#endif

void func_800DF744(s32, s32);
void func_800DF5D8(u32, u32, u32, s32);
void func_80101870(Actor *, void *);
s32 func_80104130();
void func_800DBEFC(s32, s32, f32 *);
void *asset_load(s32);
void func_800E2588(s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void func_800E24D8(s32);
void func_800E2AA4(s32, void *, s32, s32, f32 *, f32 *);
void func_80800C90_chtntmineshoot(Actor *);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808006D0_chtntmineshoot.s")
#else
// NONMATCHING: stack slot of pos temp (sp+0x28 vs sp+0x2C)
void func_808006D0_chtntmineshoot(Actor *arg0, void *arg1)
{
    u8 *p;
    void *asset;
    f32 sp34[3];
    f32 *pos;

    p = actor_getAdditionalMem(arg0, 0);
    func_800DF744(3, p[1] != 2);
    if (p[4] != 0) {
        func_800DF5D8(arg0->unk98, arg0->unk99, arg0->unk9A, arg0->alpha);
    }
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        func_80800C90_chtntmineshoot(arg0);
        if (p[1] == 1) {
            arg0->unk50 += 1.0f;
            if (arg0->unk50 >= 16.0f) {
                arg0->unk50 = 0.0f;
            }
            pos = (f32 *)&arg0->actorData[0];
            func_800DBEFC(func_80104130(), 4, pos);
            asset = asset_load(0x9C6);
            ml_vec3f_assign_value(sp34, 0.5f, 0.5f, 0.5f);
            func_800E2588(1);
            func_800E24D8(1);
            func_800E2AA4((s32)arg1, asset, (s32)arg0->unk50, 0, pos, sp34);
        }
    }
}
#endif

f32 ml_vec3f_distance(f32 *, f32 *);
f32 ml_min_f(f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_clear(f32 *);
void func_80101CDC(Actor *, f32);
extern s32 D_80802580_chtntmineshoot;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800830_chtntmineshoot.s")
#else
// NONMATCHING: stack slots, $f14/$f16 register choice, float literals in .rodata not R_ labels
void func_80800830_chtntmineshoot(Actor *arg0, s32 arg1)
{
    u8 *p;
    f32 coords[3];
    f32 a;
    f32 b;
    f32 c;
    f32 d;

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 1:
        character_getCoords(character_getActiveIndex(), coords);
        d = ml_min_f(ml_vec3f_distance(coords, arg0->position), 2000.0f);
        a = d * 0.0005f;
        ((f32 *)arg0->actorData)[3] = arg0->scale * (1.0f - a) * 500.0f;
        b = a * 0.669999957f + 0.33f;
        c = (a * 200.0f + 200.0f) * arg0->scale;
        ml_vec3f_assign_value((f32 *)&arg0->actorData[4], 0.0f, c, 0.0f);
        ((f32 *)arg0->actorData)[7] = (-c - c) / b;
        func_80101CDC(arg0, b + a * 0.5f);
        func_800C4AF0(arg0->position, &D_80802580_chtntmineshoot);
        func_80800440_chtntmineshoot(arg0, 1);
        break;
    case 2:
        if (0.0f < ((f32 *)arg0->actorData)[5]) {
            ((f32 *)arg0->actorData)[5] = 0.0f;
        }
        break;
    case 3:
        ml_vec3f_clear((f32 *)&arg0->actorData[4]);
        ((f32 *)arg0->actorData)[7] = 0.0f;
        break;
    case 4:
        ml_vec3f_clear((f32 *)&arg0->actorData[4]);
        ((f32 *)arg0->actorData)[7] = 0.0f;
        ((f32 *)arg0->actorData)[3] = 0.0f;
        func_80800440_chtntmineshoot(arg0, 0);
        break;
    }
    p[0x14] = arg1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800A1C_chtntmineshoot.s")
#else
// NONMATCHING: result of the first func_8010B990 stays in $v0 instead of $v1
s32 func_80800A1C_chtntmineshoot(Actor *arg0)
{
    s32 r;
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    arg0->unk54 = ml_normalizeAngle_f(func_8010CD28(arg0) + 180.0f);
    _subaddierouteDll_entrypoint_7(arg0, p + 0x18, arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
    func_80102BF8(arg0, 0.1f, 4.0f, 100.0f);
    r = func_8010B990(arg0, 0x325);
    return r | func_8010B990(arg0, 0x4004);
}
#endif

s32 func_80800AD0_chtntmineshoot(Actor *arg0)
{
    u8 *p;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    v = 0;
    switch (p[0x14]) {
    case 1:
        v = func_80800A1C_chtntmineshoot(arg0);
        if (v & 8) {
            func_80800830_chtntmineshoot(arg0, 3);
        }
        break;
    case 2:
        ((f32 *)arg0->actorData)[3] *= 0.5f;
        v = func_80800A1C_chtntmineshoot(arg0);
        if (v & 8) {
            func_80800830_chtntmineshoot(arg0, 4);
        }
        break;
    case 3:
        ((f32 *)arg0->actorData)[3] *= 0.5f;
        v = func_80800A1C_chtntmineshoot(arg0);
        if (func_80101DDC(arg0)) {
            func_80800830_chtntmineshoot(arg0, 4);
        }
        break;
    case 4:
        break;
    }
    return v;
}

void func_80800BCC_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    p[1] = 0;
    p[4] = 0;
}

void func_80800BF4_chtntmineshoot(Actor *arg0, s32 arg1)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    p[1] = arg1;
    switch (arg1) {
    case 0:
        p[4] = 0;
        break;
    case 1:
        p[4] = (rand_i() & 1) ? 1 : 2;
        *(f32 *)(p + 8) = rand_f();
        break;
    case 2:
        p[4] = 3;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800C90_chtntmineshoot.s")
#else
// NONMATCHING: register numbers (t-regs, f4/f10 etc.) in tail
void func_80800C90_chtntmineshoot(Actor *arg0)
{
    u8 *p;
    f32 dt;
    f32 v;
    f32 fa;
    f32 fb;

    p = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    switch (p[4]) {
    case 2:
        *(f32 *)(p + 8) -= dt * 4.0f;
        if (*(f32 *)(p + 8) < 0.0f) {
            *(f32 *)(p + 8) = 0.0f;
            p[4] = 1;
        }
        break;
    case 1:
        *(f32 *)(p + 8) += dt * 4.0f;
        if (*(f32 *)(p + 8) > 1.0f) {
            *(f32 *)(p + 8) = 1.0f;
            p[4] = 2;
        }
        break;
    case 3:
        *(f32 *)(p + 8) += dt * 4.0f;
        if (*(f32 *)(p + 8) > 1.0f) {
            *(f32 *)(p + 8) = 1.0f;
            p[4] = 0;
        }
        break;
    }
    v = *(f32 *)(p + 8);
    fa = v * 224.0f;
    fb = fa * 0.5f;
    arg0->alpha = 0xFF;
    arg0->unk99 = (s32)fa + 0x1F;
    arg0->unk9A = (s32)fa + 0x1F;
    arg0->unk98 = 0xFF - (s32)fb;
}
#endif

extern ActorData D_80802690_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_0()
{
    return &D_80802690_chtntmineshoot;
}
u8 func_800C2E04(void);
void func_800C330C(u8, s32);
s32 func_800C431C(u8, s32);
void _susubgame_entrypoint_11(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800E10_chtntmineshoot.s")
#else
// NONMATCHING: register allocation of the additional-mem pointer only
void func_80800E10_chtntmineshoot(Actor *arg0)
{
    u32 v;
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    v = func_800C2E04();
    p[0xC] = v;
    func_800C330C(v, 3);
    func_800C431C(p[0xC], 0);
    _susubgame_entrypoint_11(0);
}
#endif

void func_800D2498(s32, s32, s32);
s32 func_800D24E8(s32, s32, s32);
s32 func_800D2054(s32, s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void _susubgame_entrypoint_11(s32);
s32 func_800D284C(s32);
s32 func_800F7B9C(s32, u32);
s32 func_800F7C58(s32, s32, s32);
s16 func_800D211C(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80800E64_chtntmineshoot.s")
#else
// NONMATCHING: register choice for the u32->f32 temp, stack slot of idx, jtbl label
void func_80800E64_chtntmineshoot(Actor *arg0, s32 arg1)
{
    s32 *p;
    u32 x;
    s32 idx;
    s32 v;
    s32 msg;

    p = actor_getAdditionalMem(arg0, 0);
    if (arg1 == arg0->unk70_10) {
        return;
    }
    switch (arg1) {
    case 2:
        p[1] = 0;
        func_800D2498(0x102, p[0], 0);
        break;
    case 3:
        _gcfrontend_entrypoint_9(0x63);
        x = arg0->unk74_7;
        func_800CE8D8(0, x, x);
        func_800CE88C(0, 1);
        event_sendToActorsOfType(0x2BE, 0xA, 0);
        break;
    case 4:
        func_800FE820(1.0f);
        p[1] = 1;
        _susubgame_entrypoint_11(0);
        func_80801974_chtntmineshoot(arg0, 0xFA2);
        break;
    case 5:
        p[1] = 2;
        p[4] = 0;
        _susubgame_entrypoint_11(0);
        break;
    case 6:
        break;
    case 7:
        _susubgame_entrypoint_11(0);
        func_800D284C(0xCC);
        func_800D284C(0x102);
        break;
    case 8:
        idx = character_getActiveIndex();
        func_800F49D4(idx, 0, 0);
        func_800F7B9C(idx, 0x8F);
        func_800F7B9C(idx, 0x62);
        func_800F7C58(idx, 0x61, 0);
        func_80801974_chtntmineshoot(arg0, func_800D211C(0x95) ? 0xFB3 : 0xCEC);
        func_800F7F98(character_getActiveIndex(), 1);
        break;
    case 9:
        p[1] = 0;
        ((f32 *)p)[2] = 0.0f;
        func_800D2498(0xCC, ((f32 *)p)[2], 0);
        func_800D2498(0x102, p[0], 0);
        event_sendToActorsOfType(0x2BE, 0xA, 0);
        break;
    case 11:
        v = func_800D2054(1, 0x95, ((f32 *)p)[2]);
        switch (v) {
        case -1:
            msg = 0xFB6;
            break;
        case 0:
            msg = 0xFB5;
            break;
        case 1:
            msg = 0xFB4;
            break;
        }
        func_80801974_chtntmineshoot(arg0, msg);
        break;
    case 10:
        p[4] = 0;
        break;
    case 12:
        func_80801974_chtntmineshoot(arg0, 0xCEB);
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

void func_80801128_chtntmineshoot(Actor *arg0)
{
    f32 v;
    f32 r;

    r = func_800CEA60(0);
    if (10.0f < r) {
        v = ml_map_f(r, arg0->unk74_7, 0.0f, 1.0f, 1.4f);
    } else {
        v = ml_map_f(r, 10.0f, 0.0f, 1.4f, 1.55f);
    }
    func_800FE820(v);
}

s32 func_800CEAD0(s32);
f32 ml_min_f(f32, f32);
void func_80801318_chtntmineshoot(Actor *);
void func_8080146C_chtntmineshoot(Actor *);
void func_80800E64_chtntmineshoot(Actor *, s32);
typedef struct {
    s32 unk0;
    s32 pad4;
    f32 unk8;
} MineShootMem;
void func_808011D4_chtntmineshoot(Actor *arg0)
{
    MineShootMem *p = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 2:
            func_800D24E8(0x102, p->unk0, 0);
            break;
        case 3:
            func_800D24E8(0x102, p->unk0, 0);
            func_80801128_chtntmineshoot(arg0);
            if (func_800CEAD0(0)) {
                func_80800E64_chtntmineshoot(arg0, 5);
            }
            break;
        case 4:
            break;
        case 5:
            func_80801318_chtntmineshoot(arg0);
            break;
        case 6:
        case 7:
        case 8:
            break;
        case 9:
            p->unk8 = ml_min_f(time_getDelta() + p->unk8, 999.0f);
            func_800D2498(0x102, p->unk0, 0);
            func_800D2498(0xCC, p->unk8, 0);
            break;
        case 11:
            func_800D2498(0xCC, p->unk8, 0);
            break;
        case 10:
            func_8080146C_chtntmineshoot(arg0);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801318_chtntmineshoot.s")
#else
// NONMATCHING: original has a dead lw a1,arg0; addiu a1,4 before the switch; 0.67f from .rodata not R_ label
void func_80801318_chtntmineshoot(Actor *arg0)
{
    f32 sp28[4];
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    character_getCoords(character_getActiveIndex(), sp28);
    switch (*(s32 *)(p + 0x10)) {
    case 0:
        func_800C35E8(p[0xC], arg0->position);
        func_800C301C(p[0xC], 0x414);
        func_800C3058(p[0xC], 0x7FFF);
        func_800C3BDC(p[0xC]);
        arg0->unk58 = 1.0f;
        *(s32 *)(p + 0x10) = 1;
        break;
    case 1:
        if (timer_reachedZero((f32 *)&arg0->unk58)) {
            func_800C3CE8(p[0xC]);
            event_sendToActorsOfType(0x2BE, 5, 0);
            func_80801974_chtntmineshoot(arg0, 0xFA3);
            *(s32 *)(p + 0x10) = 2;
        }
        break;
    case 2:
        func_80800078_chtntmineshoot(0, 0.95f);
        func_80800188_chtntmineshoot(0);
        arg0->unk58 = rand_fBounded(0.67f, 1.0f);
        *(s32 *)(p + 0x10) = 3;
        break;
    case 3:
        if (timer_reachedZero((f32 *)&arg0->unk58)) {
            *(s32 *)(p + 0x10) = 2;
        }
        break;
    }
}
#endif


void func_8080146C_chtntmineshoot(Actor *arg0)
{
    f32 sp28[4];
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    character_getCoords(character_getActiveIndex(), sp28);
    switch (*(s32 *)(p + 0x10)) {
    case 0:
        func_800C35E8(p[0xC], arg0->position);
        func_800C301C(p[0xC], 0x414);
        func_800C3058(p[0xC], 0x7FFF);
        func_800C3BDC(p[0xC]);
        arg0->unk58 = 1.0f;
        *(s32 *)(p + 0x10) = 1;
        *(f32 *)(p + 0x14) = 5.0f;
        break;
    case 1:
        if (timer_reachedZero(&arg0->unk58)) {
            func_800C3CE8(p[0xC]);
            event_sendToActorsOfType(0x2BE, 5, 0);
            *(s32 *)(p + 0x10) = 2;
        }
        break;
    case 2:
        func_80800078_chtntmineshoot(0, 0.95f);
        func_80800188_chtntmineshoot(0);
        arg0->unk58 = rand_fBounded(0.67f, 1.0f);
        *(s32 *)(p + 0x10) = 3;
        break;
    case 3:
        if (timer_reachedZero((f32 *)(p + 0x14))) {
            func_80800078_chtntmineshoot(0, 0.95f);
            func_80800150_chtntmineshoot(arg0);
            *(s32 *)(p + 0x10) = 4;
            arg0->unk58 = 1.0f;
        } else if (timer_reachedZero(&arg0->unk58)) {
            *(s32 *)(p + 0x10) = 2;
        }
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80800E64_chtntmineshoot(arg0, 0xC);
        }
        break;
    }
}

s32 func_800D284C(s32);
s32 func_800C2FDC(u8);
void func_80801604_chtntmineshoot(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    func_800D284C(0x102);
    if (p[0xC] != 0)
    {
        func_800C2FDC(p[0xC]);
        p[0xC] = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801658_chtntmineshoot.s")
#else
// NONMATCHING: frame 8 bytes short, stack slots and $t registers differ
s32 func_80801658_chtntmineshoot(Actor **arg0)
{
    s32 count;
    s32 i;
    Unk80132ED0 *p;
    void *sp38[20];

    p = (*arg0)->unk0;
    count = 0;
    if (!collectable_isSpawned(0xF, 1) || func_800D395C()) {
        count = _gccubesearch_entrypoint_9(0x2BA, sp38, 0x14);
    }
    for (i = 0; i < count; i++) {
        func_801085CC(0x2BE, sp38[i], ((u32 *)sp38[i])[3] >> 23);
    }
    *arg0 = (Actor *)func_80106790(p);
    return count;
}
#endif

s32 func_800FC660(s32);
s32 func_80801A18_chtntmineshoot(Actor *, s32, s32);
s32 func_80801A54_chtntmineshoot(Actor *, s32, s32);
void func_80800E64_chtntmineshoot(Actor *, s32);
s32 func_80801658_chtntmineshoot(Actor **);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801714_chtntmineshoot.s")
#else
// NONMATCHING: frame 32 vs 48, stack slots, branch-likely, trailing dead block, $t registers
s32 func_80801714_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x49:
        if (func_800D395C()) {
            i = func_80801658_chtntmineshoot(&arg0);
            p = actor_getAdditionalMem(arg0, 0);
            *(s32 *)p = i;
            func_80800E64_chtntmineshoot(arg0, 8);
        } else if (!collectable_isSpawned(0xF, 1)) {
            i = func_80801658_chtntmineshoot(&arg0);
            p = actor_getAdditionalMem(arg0, 0);
            *(s32 *)p = i;
            func_80800E64_chtntmineshoot(arg0, 2);
        } else {
            *(s32 *)p = 0;
        }
        return 1;
    case 5:
        func_80800E64_chtntmineshoot(arg0, func_800D395C() ? 10 : 5);
        func_800F7F98(character_getActiveIndex(), 1);
        return 1;
    case 0x4F:
        i = *(s32 *)p - 1;
        *(s32 *)p = i;
        if (i != 0) {
            if (!func_800D395C() && arg0->unk70_10 == 2) {
                func_80800E64_chtntmineshoot(arg0, 3);
            }
            if (arg0->unk70_10 == 3) {
                func_800FC660(0xE);
            }
        } else {
            i = func_800D395C() ? 0xB : 4;
            func_800FC660(0x10);
            func_80800E64_chtntmineshoot(arg0, i);
        }
        return 1;
    case 0x30:
        return func_80801A18_chtntmineshoot(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
    case 0x2E:
        func_80801A54_chtntmineshoot(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x9F:
        func_80800E64_chtntmineshoot(arg0, 7);
        return 1;
    case 0x96:
        if (!func_800D395C()) {
            return 0;
        }
        func_80800E64_chtntmineshoot(arg0, 0xC);
        return 1;
    }
    return 0;
}
#endif

s32 func_80801974_chtntmineshoot(Actor *arg0, s32 arg1)
{
    s32 msg;

    msg = 7;
    switch (arg1) {
    case 0xFA2:
    case 0xFA3:
    default:
        func_800F7F98(character_getActiveIndex(), 1);
        break;
    case 0xCEC:
    case 0xFB3:
        msg = 0x23;
        break;
    case 0xCEB:
        msg = 0x144;
        break;
    case 0xFA4:
        break;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, msg, 0, 0x3F);
    return 1;
}

s16 func_800D211C(s32);
s32 func_80801A18_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xFB3)
    {
        return func_800D211C(0x95);
    }
    return 0;
}

s32 func_80801A54_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0xFA3:
            func_80800078_chtntmineshoot(0, 0.95f);
            func_80800150_chtntmineshoot(arg0);
            func_800A7AD4(1, 5);
            _gcgoto_entrypoint_1(0x163, 3);
            break;
        case 0xFA2:
            _glcutDll_entrypoint_6(0x163, 0x18);
            break;
        case 0xFB3:
            func_80801974_chtntmineshoot(arg0, 0xCEC);
            break;
        case 0xCEC:
            func_800F7F98(character_getActiveIndex(), 0);
            func_80800E64_chtntmineshoot(arg0, 9);
            break;
        case 0xFB4:
        case 0xFB5:
        case 0xFB6:
            func_80800E64_chtntmineshoot(arg0, 0xC);
            break;
        case 0xCEB:
            func_800F7F98(character_getActiveIndex(), 0);
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
        case 0xFA4: case 0xFA5: case 0xFA6: case 0xFA7: case 0xFA8: case 0xFA9: case 0xFAA:
        case 0xFAB: case 0xFAC: case 0xFAD: case 0xFAE: case 0xFAF: case 0xFB0: case 0xFB1:
        case 0xFB2:
        default:
            break;
    }
}

extern ActorData D_808026D8_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_1()
{
    return &D_808026D8_chtntmineshoot;
}
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk80802720;
extern Unk80802720 D_80802720_chtntmineshoot;
extern s32 D_8080272C_chtntmineshoot;
void func_80801BA0_chtntmineshoot(void)
{
    Unk80802720 sp24;

    sp24 = D_80802720_chtntmineshoot;
    func_800BBCB8((f32 *)&sp24, 0, 1.0f, 2, &D_8080272C_chtntmineshoot);
    func_800E1610(0, 20.0f, 0.9f, (f32 *)&sp24);
}

void func_80801C10_chtntmineshoot(s32 arg0) 
{
}
void func_80801C18_chtntmineshoot(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801C20_chtntmineshoot.s")
#else
// NONMATCHING: $t register numbering in the first four instructions only
void func_80801C20_chtntmineshoot(Actor *arg0)
{
    s32 st;
    u8 *p;

    if (arg0->unk74_18) {
        return;
    }
    p = (u8 *)arg0;
    p[0x75] |= 4;
    if (arg0->unk70_10 == 3) {
        return;
    }
    st = func_800EA090();
    switch (st) {
    case 3:
        func_800C964C(6);
        func_80801BA0_chtntmineshoot();
        func_80800078_chtntmineshoot(0, 0.25f);
        func_80101FDC(arg0, 4);
        _capod_entrypoint_13(arg0->unk0, 0, 7, 0x2000);
        break;
    case 2:
        func_80101FDC(arg0, 4);
        _capod_entrypoint_13(arg0->unk0, 0, 2, 0x2000);
        break;
    case 1:
        if (ability_getValue(0x15)) {
            if (character_getTransform(0) == 1) {
                if (!func_800DA9E4(0x6B9, 1)) {
                    func_80101FDC(arg0, 2);
                    _capod_entrypoint_13(arg0->unk0, 0, 5, 0x2020);
                    func_800F49D4(character_getActiveIndex(), _bsfirstp_entrypoint_18, 0);
                }
            }
        }
        break;
    }
}
#endif


void func_80801C20_chtntmineshoot(Actor *);
void func_80801D6C_chtntmineshoot(Actor *arg0)
{
    func_80801C20_chtntmineshoot(arg0);
    switch (arg0->unk70_10) {
    case 2:
        break;
    case 3:
        if (timer_reachedZero((f32 *)&arg0->unk58)) {
            collectable_spawnItem(0xF, 1, 0, 1, 0);
            func_80101FDC(arg0, 1);
        }
        break;
    case 4:
        break;
    }
}

s32 func_800F7B9C(s32, u32);
s32 _glcutDll_entrypoint_19(u32);
void _capod_entrypoint_14(void);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801DEC_chtntmineshoot.s")
#else
// NONMATCHING: branch-likely vs plain branch, one extra b+move v0,zero, float literal in .rodata
s32 func_80801DEC_chtntmineshoot(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0xB:
        if (arg0->unk70_10 == 4) {
            func_800F7F98(character_getActiveIndex(), 0);
            func_800F7B9C(character_getActiveIndex(), 0x73);
            func_80101FDC(arg0, 1);
            if (!collectable_isSpawned(0xF, 1)) {
                if (func_800EA090() == 2) {
                    func_80801974_chtntmineshoot(arg0, 0xFAB);
                } else {
                    func_80801974_chtntmineshoot(arg0, 0xFA4);
                }
            }
        }
        return 3;
    case 0x49:
        if (!_glcutDll_entrypoint_19(0x18)) {
            return 0;
        }
        _capod_entrypoint_13(arg0->unk0, 0, 0, 0x900);
        func_80101FDC(arg0, 3);
        arg0->unk58 = 0.15f;
        return 1;
    case 0x2E:
        func_800F7F98(character_getActiveIndex(), 0);
        return 1;
    case 0x77:
        if (arg0->unk70_10 == 2) {
            func_800F7B9C(arg2, 0x73);
            func_80101FDC(arg0, 1);
            _capod_entrypoint_14();
            func_800F7B9C(character_getActiveIndex(), 0x99);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

extern ActorData D_80802774_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_2()
{
    return &D_80802774_chtntmineshoot;
}
typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Unk808027BC;
extern Unk808027BC D_808027BC_chtntmineshoot[2][2];
extern Actor *func_801084B0(s32, Actor **);
extern void func_80103140(Actor *, u16, u16);
extern void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
extern void ml_vec3f_add(f32 *, f32 *);
extern void func_800EFA98(f32 *, f32 *, f32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80801F90_chtntmineshoot.s")
#else
// NONMATCHING: frame 24 bytes smaller, stack slots/registers differ, loop tail uses addiu vs move
void func_80801F90_chtntmineshoot(Actor **arg0, s32 arg1)
{
    Unk808027BC *e;
    Unk808027BC *base;
    Actor *spawn;
    s32 i;
    f32 v[3];
    f32 y;

    base = &D_808027BC_chtntmineshoot[arg1 == 4 ? 0 : 1][0];
    e = base;
    y = *(f32 *)((u8 *)(*arg0) + 0x48);
    for (i = 0; i < 5; i++, e = base + 1) {
        spawn = func_801084B0(0x2C3, arg0);
        *(u32 *)((u8 *)spawn + 0x98) = *(u32 *)((u8 *)(*arg0) + 0x98);
        func_80101FDC(spawn, e->unk0);
        func_80103140(spawn, e->unk6, spawn->unk0->unk16);
        ((f32 *)spawn->actorData)[7] = e->unk8;
        spawn->unk54 = e->unkC;
        spawn->rotation[1] = rand_fBounded(-30.0f, 30.0f) + y;
        y += 72.0f;
        ml_vec3f_getVecFromYaw(v, spawn->rotation[1], e->unk10);
        v[1] = e->unk14;
        ml_vec3f_add(spawn->position, v);
        v[1] = 0.0f;
        func_800EFA98((f32 *)&spawn->actorData[4], v, rand_fBounded(e->unk18, e->unk1C));
        ((f32 *)spawn->actorData)[5] = rand_fBounded(e->unk20, e->unk24);
        spawn->unk50 = rand_fBounded(e->unk28, e->unk2C);
    }
}
#endif

void func_80802140_chtntmineshoot(s32 arg0) 
{
}
void func_800DF5D8(u32, u32, u32, s32);
void func_80101870(Actor *, void *);
void func_80802320_chtntmineshoot(Actor *);
void func_80802148_chtntmineshoot(Actor *arg0, void *arg1)
{
    func_800DF5D8(arg0->unk98, arg0->unk99, arg0->unk9A, arg0->alpha);
    func_80101870(arg0, arg1);
    func_80802320_chtntmineshoot(arg0);
}

s32 func_808021C4_chtntmineshoot(Actor *);
void func_808022A8_chtntmineshoot(Actor *, s32);
void func_80802198_chtntmineshoot(Actor *arg0)
{
    func_808022A8_chtntmineshoot(arg0, func_808021C4_chtntmineshoot(arg0));
}

s32 func_800FAB50(f32 *, f32 *, f32 *, s32, f32);
void ml_getScaledVec3f(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void func_800F059C(f32 *, f32 *, f32 *);

typedef struct {
    u8 pad0[0x10];
    f32 unk28[3];
    f32 unk34;
} MineShootMine;

#define MINE(a) ((MineShootMine *)(a)->actorData)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_808021C4_chtntmineshoot.s")
#else
// NONMATCHING: stack slot offsets and final ret instruction order only
s32 func_808021C4_chtntmineshoot(Actor *arg0)
{
    f32 sp2C[3];
    f32 sp38[3];
    f32 sp48[3];
    f32 dt;
    s32 hit;
    s32 ret;

    dt = time_getDelta();
    MINE(arg0)->unk28[1] += MINE(arg0)->unk34 * dt;
    if (MINE(arg0)->unk28[1] < arg0->unk54) {
        MINE(arg0)->unk28[1] = arg0->unk54;
    }
    ml_getScaledVec3f(sp38, MINE(arg0)->unk28, dt);
    ml_vec3f_sum(sp48, arg0->position, sp38);
    hit = func_800FAB50(arg0->position, sp48, sp2C, 0x24200A1, 15.0f);
    if (hit != 0) {
        func_800F059C(MINE(arg0)->unk28, MINE(arg0)->unk28, sp2C);
    }
    ml_vec3f_copy(arg0->position, sp48);
    ret = 0;
    if (hit != 0) {
        ret = 1;
    }
    return ret;
}
#endif

void func_808022A8_chtntmineshoot(Actor *arg0, s32 arg1)
{
    f32 sp2C;

    if (arg1 != 0) {
        if (func_800F1EA4((f32 *)&arg0->actorData[4], &sp2C) != 0) {
            arg0->rotation[1] = sp2C;
        }
        ml_vec3f_apply_scale((f32 *)&arg0->actorData[4], 0.8f);
        _subaddiefade_entrypoint_3(arg0);
    }
    arg0->rotation[0] += arg0->unk50 * time_getDelta();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/mineshoot/func_80802320_chtntmineshoot.s")
#else
// NONMATCHING: register choice of the switch value, frame 8 bytes larger
void func_80802320_chtntmineshoot(Actor *arg0)
{
    f32 sp2C[3];
    s32 handle;
    s32 handle2;
    s32 sound;

    switch (arg0->unk70_10) {
    case 5:
        if (!(rand_i() & 3)) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp2C)) {
                handle = func_800BABB8(0, sp2C, 0, 1.0f, &D_8080287C_chtntmineshoot);
                sound = (func_8001211C() & 1) ? 0x9E3 : 0x9E2;
                func_800BA3FC(handle, sound);
                func_800BA22C(handle, 1);
            }
        }
        break;
    case 3:
        if ((u32)(rand_i() & 0xF) < 3) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp2C)) {
                handle2 = func_800BABB8(0, sp2C, 0, 1.0f, &D_808028C4_chtntmineshoot);
                func_800BA4B0(handle2, arg0->alpha);
                func_800BA22C(handle2, 1);
            }
        }
        break;
    }
}
#endif

extern ActorData D_808028E4_chtntmineshoot;
ActorData* chtntmineshoot_entrypoint_3()
{
    return &D_808028E4_chtntmineshoot;
}
