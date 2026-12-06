#include "common.h"
#include "su/baddiefind.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC070.h"
#include "core2/1EA1DA0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDFED0.h"
#include "core2/1EC8070.h"
#include "core2/1EB2C90.h"
#include "core2/1EB93C0.h"
#include "core2/1EDD9C0.h"
#include "core2/1EB2840.h"
#include "su/deflect.h"

void func_80102780(Actor*, f32*);
void func_80102B6C(Actor*, f32);
s32 func_80102CCC(Actor*);
s32 func_80102CA4(Actor*);
s32 func_808008A4_chspotlight(Actor*);
Actor* func_808008EC_chspotlight(Actor*);
void func_80800730_chspotlight(Actor*);
void func_80800600_chspotlight(Actor*, f32);
void func_808007F4_chspotlight(Actor*, f32);
void func_808006B8_chspotlight(Actor*);
void func_80800580_chspotlight(Actor*);

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 pad[0x10];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
} SpotMem;

extern f32 D_80800990_chspotlight[];
s32 func_800F3214(s32*, s32*, s32*, f32);
extern f32 D_80800998_chspotlight[];
extern f32 D_808009A4_chspotlight[];

extern ActorData D_808009B0_chspotlight;
ActorData* chspotlight_entrypoint_0()
{
    return &D_808009B0_chspotlight;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_8080000C_chspotlight.s")
#else
// NONMATCHING: one store scheduled a slot later, one spilled pointer 4 bytes off, and the 525.0f float in .rodata rather than R_80800970
void func_8080000C_chspotlight(Actor *arg0)
{
    SpotMem *mem;
    Actor *obj;
    f32 *p;
    f32 mag;
    f32 sign;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy((f32 *)((u8 *)mem + 0x10), arg0->position);
    if (flag_getValue(0x9C) != 0 || func_808008EC_chspotlight(arg0) == NULL) {
        func_80101FDC(arg0, 5);
    } else if (func_808008A4_chspotlight(arg0) != 0) {
        obj = func_80106790(arg0->unk3C);
        ml_vec3f_copy((f32 *)((u8 *)mem + 0x10), obj->position);
        arg0->unk54 = func_80102D78(arg0, obj->position);
        arg0->rotation[1] = arg0->unk54;
    }
    p = (f32 *)((u8 *)mem + 0x10);
    if ((s32)arg0->unk74_7 < 0x34) {
        mem->unk0 = (void *)func_800C8A98();
        mem->unk24 = 0;
        mem->unk1C = arg0->rotation[1];
        mem->unk20 = 0.0f;
        func_800C8D4C((s32)mem->unk0, D_80800990_chspotlight);
        func_800C8E84((s32)mem->unk0, (u32 *)D_80800998_chspotlight);
        func_800C8CB8((s32)mem->unk0, p);
        func_800C8FE0((s32)mem->unk0, 0);
    } else {
        mem->unk0 = NULL;
    }
    mem->unk28 = rand_fBounded(0.0f, 360.0f);
    mag = rand_fBounded(20.0f, 60.0f);
    if (rand_percentChance(0.5f) != 0) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    mem->unk2C = sign * mag;
    mem->unk30 = rand_fBounded(0.0f, 360.0f);
    mag = rand_fBounded(20.0f, 60.0f);
    if (rand_percentChance(0.5f) != 0) {
        sign = 1.0f;
    } else {
        sign = -1.0f;
    }
    mem->unk34 = sign * mag;
    mem->unk38 = 525.0f;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800210_chspotlight.s")
#else
// NONMATCHING: instruction order, register numbers, and the three float literals in .rodata rather than their R_ labels
void func_80800210_chspotlight(Actor *arg0)
{
    SpotMem *mem;
    f32 scale;
    f32 var_f2;
    void *obj;
    s32 flag;

    mem = actor_getAdditionalMem(arg0, 0);
    scale = arg0->scale;
    _sudeflect_entrypoint_1(arg0->position, scale * 200.0f, 0.0f, scale * 125.0f, 0xA);
    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk74_7 == 0x33) {
            flag = 2;
        } else {
            flag = 4;
        }
        if (flag_getValue(flag) != 0) {
            func_80101FDC(arg0, 2);
            obj = mem->unk0;
            mem->unk24 = 1;
            if (obj != NULL) {
                func_800C8FE0((s32)obj, 1);
            }
        }
        break;
    case 2:
        var_f2 = mem->unk20 + 0.06f;
        if (var_f2 > 1.0f) {
            mem->unk20 = 1.0f;
            var_f2 = 1.0f;
            func_80101FDC(arg0, 3);
        } else {
            mem->unk20 = var_f2;
            if (var_f2 < 0.9f && rand_percentChance(0.6f) != 0) {
                var_f2 *= rand_fBounded(0.25f, 0.5f);
                mem->unk24 = 0;
            } else {
                mem->unk24 = 1;
            }
        }
        func_808007F4_chspotlight(arg0, var_f2);
        break;
    case 3:
        func_808007F4_chspotlight(arg0, 1.0f);
        break;
    case 4:
        func_80102B2C(arg0, time_getDelta() * 60.0f);
        func_80102B6C(arg0, time_getDelta() * 60.0f);
        if (func_80102CCC(arg0) != 0 && func_80102CA4(arg0) != 0) {
            arg0->rotation[1] = mem->unk1C;
            arg0->rotation[0] = 0.0f;
            func_80101FDC(arg0, 5);
        }
        break;
    }
}
#endif

void func_8080047C_chspotlight(Actor *arg0)
{
    SpotMem *mem;
    s32 g;
    f32 sp2C[3];
    f32 sp1C[4];

    mem = actor_getAdditionalMem(arg0, 0);
    g = func_801040D0();
    func_801015D0(arg0);
    func_800DF41C(g);
    ml_vec3f_assign_value(sp2C, arg0->rotation[0] + 90.0f, 0.0f, 0.0f);
    func_800D93A0(sp1C, sp2C);
    func_800DFF2C(g, 1, sp1C);
    func_800DF744(1, mem->unk24);
}

void func_80800518_chspotlight(Actor *arg0, s32 arg1)
{
    f32 sp2C[3];

    func_80102780(arg0, sp2C);
    sp2C[0] = 0.0f;
    func_800DF47C(func_801017D0, arg0);
    func_800DE448(arg0->position, sp2C, arg0->scale, NULL, func_8010347C(arg0->unk0));
}

void func_80800580_chspotlight(Actor *arg0)
{
    SpotMem *mem;
    Actor *obj;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    obj = func_80106790(arg0->unk3C);
    dt = time_getDelta();
    mem->unk28 = mem->unk28 + (mem->unk2C * dt);
    mem->unk30 = mem->unk30 + (mem->unk34 * dt);
    mem->unk38 = *(f32 *)((u8 *)obj + 0x28) * 1500.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800600_chspotlight.s")
#else
// NONMATCHING: only the stack slots of two saved temporaries differ
void func_80800600_chspotlight(Actor *arg0, f32 arg1)
{
    f32 sp30[4];
    SpotMem *mem;
    f32 dist;

    mem = actor_getAdditionalMem(arg0, 0);
    dist = ml_vec3f_distance(arg0->position, (f32 *)((u8 *)mem + 4));
    func_800EEC30((f32 *)((u8 *)mem + 0x10), -arg0->rotation[0], arg0->rotation[1], dist);
    ml_vec3f_add((f32 *)((u8 *)mem + 0x10), arg0->position);
    if (mem->unk0 != NULL) {
        func_800F3214((s32*)sp30, (s32*)D_80800998_chspotlight, (s32*)D_808009A4_chspotlight, arg1);
        func_800C8E84((s32)mem->unk0, (u32 *)sp30);
        func_800C8CB8((s32)mem->unk0, (f32 *)((u8 *)mem + 0x10));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_808006B8_chspotlight.s")
#else
// NONMATCHING: only register numbers and the f32 temp's stack slot differ
void func_808006B8_chspotlight(Actor *arg0)
{
    Unk80132ED0 *mem;
    Actor *obj;
    f32 sp1C[2];

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk0 != NULL) {
        obj = func_80106790(arg0->unk3C);
        sp1C[0] = *(f32 *)((u8 *)obj + 0x28) * D_80800990_chspotlight[0];
        sp1C[1] = *(f32 *)((u8 *)obj + 0x28) * D_80800990_chspotlight[1];
        func_800C8D4C((s32)mem->unk0, sp1C);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/spotlight/func_80800730_chspotlight.s")
#else
// NONMATCHING: only the stack slots of the spilled mem+4 pointer and the two f32 temps differ (frame 0x38 vs 0x30)
void func_80800730_chspotlight(Actor *arg0)
{
    SpotMem *mem;
    f32 *sp20;
    f32 sp28;
    f32 sp2C;

    mem = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(0) == 0) {
        if (func_8010114C(arg0->unk3C, 6, 4) != 0) {
            func_80101038((f32 *)((u8 *)mem + 4));
        }
        sp20 = (f32 *)((u8 *)mem + 4);
        if (flag_getValue(4) != 0) {
            ml_translateAngleDist_3D(sp20, mem->unk28, mem->unk30, mem->unk38);
        }
        func_800F18FC(arg0->position, sp20, &sp28);
        arg0->unk50 = -sp28;
        arg0->unk54 = sp2C;
        func_80102B2C(arg0, 2.0f);
        func_80102B6C(arg0, 2.0f);
    }
}
#endif

void func_808007F4_chspotlight(Actor *arg0, f32 arg1)
{
    SpotMem *mem;
    s32 ret;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = func_808008A4_chspotlight(arg0);
    if (ret == 0) {
        Unk80132ED0 *obj;

        func_80101FDC(arg0, 4);
        arg0->unk50 = 0.0f;
        arg0->unk54 = mem->unk1C;
        mem->unk24 = 0;
        mem->unk20 = 0.0f;
        obj = mem->unk0;
        if (obj != NULL) {
            func_800C8FE0((s32)obj, 0);
        }
    } else {
        func_80800580_chspotlight(arg0);
        func_80800730_chspotlight(arg0);
        func_80800600_chspotlight(arg0, arg1);
        func_808006B8_chspotlight(arg0);
    }
}

s32 func_808008A4_chspotlight(Actor *arg0)
{
    if (arg0->unk3C == NULL) {
        return 0;
    }
    if (flag_getValue(3)) {
        return 0;
    }
    return 1;
}

Actor* func_808008EC_chspotlight(Actor *arg0)
{
    Actor *ret;

    ret = _subaddiefind_entrypoint_0(&arg0->position[0], 0x13C, -1, 0);
    if (ret != NULL) {
        arg0->unk3C = ret->unk0;
    }
    return ret;
}

s32 func_80800934_chspotlight(Actor *arg0, s32 arg1, f32 arg2)
{
    if (arg1 == 0x1F) {
        func_8080047C_chspotlight(arg0);
        return 1;
    }
    return 0;
}
