#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"
#include "su/baddieaudioquick.h"

#include "core2/1EAD060.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddierouteDll.h"

extern ActorData D_80801288_chbadjinjo;
extern s16 D_80801384_chbadjinjo[];
extern s16 D_808012D0_chbadjinjo[];
extern f32 func_80800278_chbadjinjo();
extern void func_800BA594(unkStruct800BA198 *, f32, f32);
extern void func_800BA834(unkStruct800BA198 *, s16, s16, s16, s16, s16, s16);
extern s32 func_800B53A4(s32);
extern void func_800BA22C(s32, s32);
extern void func_800BA994(unkStruct800BA198 *, s16, s16, s16, s16, s16, s16);
extern void func_8080000C_chbadjinjo(s32, f32 *, s32);
extern void func_80801090_chbadjinjo(Actor *, s16 *);
extern s16 D_808012E8_chbadjinjo[];
extern s16 D_8080124C_chbadjinjo[];
extern Vec3f D_80801330_chbadjinjo;
extern Vec3f D_8080133C_chbadjinjo;
extern s16 D_808012DC_chbadjinjo[];
extern f32 func_800F2094(f32, f32);
extern s32 func_80107070(Actor *, s32);
extern s32 func_801015D0(Actor *);
extern void func_800DF744(s32, s32);
extern void func_80101074(void *);
extern s32 func_8001210C(s32);
extern void func_808001B0_chbadjinjo(Actor *, f32 *, f32, s32);
extern void func_80800E28_chbadjinjo(Actor *, s32);
ActorData* chbadjinjo_entrypoint_0()
{
    return &D_80801288_chbadjinjo;
}
void func_8080000C_chbadjinjo(s32 arg0, f32 *arg1, s32 arg2)
{
    func_800BA3FC(arg0, 0x9EA);
    func_800BA450(arg0, 0, -0xFA, 0, 0, -0xFA, 0);
    func_800BA594((unkStruct800BA198 *)arg0, 0.4f, 0.8f);
    func_800BA75C(arg0, arg1);
    func_800BA7FC((unkStruct800BA198 *)arg0, 0.03f, 0.03f);
    func_800BA834((unkStruct800BA198 *)arg0, 0, 0, 0xC8, 0, 0, 0xF0);
    func_800BA8F8((unkStruct800BA198 *)arg0, 0.7f, 0.7f);
    func_800BA5A8((s16 *)arg0, 0x1000);
    func_800BA7C4((unkStruct800BA198 *)arg0, 0.5f, 0.5f);
}

void func_8080010C_chbadjinjo(Actor *arg0, f32 arg1, s32 arg2)
{
    s32 obj;

    obj = func_800B53A4(0xA);
    func_8080000C_chbadjinjo(obj, (f32 *)arg0, arg2);
    func_800BA994((unkStruct800BA198 *)obj, -0xF, (s16)(-60.0f + arg1), 0x15E, -5, (s16)(60.0f + arg1), 0x1C2);
    func_800BA22C(obj, 0xA);
}

void func_808001B0_chbadjinjo(Actor *arg0, f32 *arg1, f32 arg2, s32 arg3)
{
    s32 obj;

    obj = func_800B53A4(4);
    func_8080000C_chbadjinjo(obj, arg1, arg3);
    func_800BA994((unkStruct800BA198 *)obj, -0xF, (s16)(-60.0f + arg2), 0x32, -5, (s16)(60.0f + arg2), 0x96);
    func_800BA22C(obj, 4);
    if (rand_percentChance(0.1f) != 0) {
        func_80801090_chbadjinjo(arg0, D_808012D0_chbadjinjo);
    }
}

extern u8 D_8012762C;

f32 func_80800278_chbadjinjo(void)
{
    switch (D_8012762C)
    {
    case 19:
        return 420.0f;
    case 16:
        return 440.0f;
    case 15:
        return 460.0f;
    case 18:
        return 450.0f;
    case 20:
        return 500.0f;
    case 21:
        return 550.0f;
    case 22:
        return 600.0f;
    case 23:
        return 650.0f;
    case 24:
        return 700.0f;
    case 25:
        return 630.0f;
    case 26:
        return 600.0f;
    case 17:
    default:
        return 0.0f;
    }
}

void func_80800358_chbadjinjo(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    if (func_800D395C() != 0) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddierouteDll_entrypoint_3(arg0, p, arg0->position);
    ((f32 *)arg0->actorData)[3] = 0.0f;
    ((f32 *)arg0->actorData)[5] = 0.0f;
    ml_vec3f_copy((f32 *)(p + 0x10), arg0->position);
    p[0x24] = rand_iBounded(0, 9);
    ((f32 *)arg0->actorData)[6] = func_80800278_chbadjinjo();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_808003EC_chbadjinjo.s")
#else
// NONMATCHING: register choice, stack slots and frame size only (sp-80 vs sp-72)
void func_808003EC_chbadjinjo(Actor *arg0)
{
    u8 *p;
    Vec3f sp3C;
    Vec3f sp2C;
    f32 temp_f0;

    p = actor_getAdditionalMem(arg0, 0);
    if (0.0f < *(f32 *)(p + 0x1C)) {
        *(f32 *)(p + 0x1C) -= time_getDelta();
        return;
    }
    *(f32 *)(p + 0x1C) = 0.5f;
    temp_f0 = func_8010CD28(arg0);
    if (120.0f < func_800F2094(arg0->rotation[1], temp_f0)) {
        return;
    }
    if (func_8010C9B0(arg0->position, 0xFA) != 0) {
        p = actor_getAdditionalMem(arg0, 0);
        sp3C = D_80801330_chbadjinjo;
        ml_vec3f_add(sp3C.f, arg0->position);
        func_8080010C_chbadjinjo((Actor *)sp3C.f, func_8010CD28(arg0), p[0x24]);
        func_80801090_chbadjinjo(arg0, D_808012D0_chbadjinjo);
        arg0->unk58 = 0.5f;
        *(f32 *)(p + 0x20) = 0.5f;
        func_80800E28_chbadjinjo(arg0, 6);
    } else {
        p = actor_getAdditionalMem(arg0, 0);
        sp2C = D_8080133C_chbadjinjo;
        ml_vec3f_add(sp2C.f, arg0->position);
        func_808001B0_chbadjinjo(arg0, sp2C.f, arg0->rotation[1], p[0x24]);
        if (func_8001210C(7) != 0) {
            func_80801090_chbadjinjo(arg0, D_808012DC_chbadjinjo);
        }
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_8080059C_chbadjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/jinjo/func_80800C90_chbadjinjo.s")

void func_80800DF0_chbadjinjo(s32 arg0) 
{
}
s16 func_80800DF8_chbadjinjo(Actor *arg0)
{
    u8 *p = actor_getAdditionalMem(arg0, 0);

    return D_80801384_chbadjinjo[p[0x24]];
}

extern s16 D_808012F8_chbadjinjo[];

void func_80800E28_chbadjinjo(Actor *arg0, s32 arg1)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 1:
        break;
    case 5:
        if (func_800DA9E4(0x57, 1) == 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCE8, 3, arg0->position, func_80800DF8_chbadjinjo(arg0));
        }
        func_80801090_chbadjinjo(arg0, D_808012F8_chbadjinjo);
        ((f32 *)arg0->actorData)[5] = ((f32 *)arg0->actorData)[6];
        break;
    case 6:
        ml_vec3f_copy((f32 *)arg0->actorData, (f32 *)(mem + 0x10));
        ((f32 *)arg0->actorData)[5] *= 0.5f;
        break;
    case 7:
        arg0->unk70_4 = 0;
        arg0->unk70_25 = arg0->unk70_4;
        arg0->unk64_30 = 0;
        arg0->unk64_31 = arg0->unk64_30;
        actor_disableCollision(arg0);
        _subaddieDll_entrypoint_4(arg0, 1);
        break;
    }
}

extern f32 _subaddiejoy_entrypoint_9(Actor *, f32 *, s32);
extern s32 _suchase_entrypoint_1(Actor *);
extern s32 func_8010C9B0(f32[3], u32);
extern s32 func_8010C500(Actor *);

s32 func_80800F7C_chbadjinjo(Actor *arg0)
{
    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    if (arg0->unk64_29) {
        if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) > 0.1f) {
            return 1;
        }
        return 0;
    }
    if (_subaddierouteDll_entrypoint_4(arg0) && func_8010C9B0(arg0->position, 1000) &&
        _suchase_entrypoint_1(arg0) && func_8010C500(arg0)) {
        return 1;
    }
    return 0;
}

void func_80801054_chbadjinjo(Actor *arg0, s16 *arg1, f32 arg2)
{
    if (func_80101E14(arg0, arg2) != 0) {
        func_80801090_chbadjinjo(arg0, arg1);
    }
}

void func_80801090_chbadjinjo(Actor *arg0, s16 *arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        func_800C330C(arg0->unk5F, 3);
    }
    func_800C3058(arg0->unk5F, 0x55F0);
    func_800C31DC(arg0->unk5F, 1.0f);
    func_800C4350(arg0->unk5F, arg0->position, arg1);
    func_800C3BDC(arg0->unk5F);
}

void func_80801118_chbadjinjo(Actor *arg0)
{
    u8 a1 = arg0->unk5F;

    if ((a1 != 0) && (func_800C3D78(a1) == 0)) {
        func_800C2FDC(arg0->unk5F);
        arg0->unk5F = 0;
    }
}
