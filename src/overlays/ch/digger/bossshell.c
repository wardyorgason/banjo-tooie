#include "common.h"
#include "ch/light/fader.h"
#include "core1/1E2B200.h"
#include "core1/1E2F380.h"
#include "core2/1E93440.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "fx/egg.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x18 */ f32 unk18[3];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28[3];
} ChDiggerBossShellLocal;

#define LOCAL(a) ((ChDiggerBossShellLocal *)&(a)->actorData)

f32 sqrtf(f32);
s32 *_fxgenlist_entrypoint_2(void);
void func_808001EC_chdiggerbossshell(Actor *arg0);
void func_808002CC_chdiggerbossshell(f32 *arg0);
Actor *func_80800330_chdiggerbossshell(Actor *arg0);
void func_80800504_chdiggerbossshell(Actor *arg0);
extern s32 D_808005F0_chdiggerbossshell[];
extern u32 D_80800600_chdiggerbossshell[];
extern s32 D_8080060C_chdiggerbossshell[];

extern ActorData D_80800560_chdiggerbossshell;
ActorData* chdiggerbossshell_entrypoint_0()
{
    return &D_80800560_chdiggerbossshell;
}
extern ActorData D_808005A8_chdiggerbossshell;
ActorData* chdiggerbossshell_entrypoint_1()
{
    return &D_808005A8_chdiggerbossshell;
}
void func_80800018_chdiggerbossshell(Actor *arg0)
{
    f32 sp34;
    f32 sp30;
    f32 pad[2];

    sp34 = func_800EFB8C(arg0->position, LOCAL(arg0)->unk18);
    sp30 = arg0->position[1] - LOCAL(arg0)->unk18[1];
    arg0->rotation[0] = 45.0f;
    arg0->rotation[1] = func_80102D78(arg0, LOCAL(arg0)->unk18);
    func_800EEC30(LOCAL(arg0)->unk28, arg0->rotation[0], arg0->rotation[1], sqrtf((sp34 * sp34 * 9800.0f) / (sp34 + sp30)));
}

void func_808000B4_chdiggerbossshell(Actor *arg0)
{
    f32 dt;

    if (arg0->unk70_10 == 1)
    {
        dt = time_getDelta();
        _fxegg_entrypoint_5(arg0->position, LOCAL(arg0)->unk28, 1.0f);
        ml_vec3f_translate_scale(arg0->position, LOCAL(arg0)->unk28, time_getDelta());
        if (arg0->position[1] < LOCAL(arg0)->unk18[1])
        {
            arg0->position[1] = LOCAL(arg0)->unk18[1];
            func_808001EC_chdiggerbossshell(arg0);
        }
        LOCAL(arg0)->unk28[1] += -9800.0f * dt;
        func_800F1A88(LOCAL(arg0)->unk28, arg0->rotation);
        arg0->rotation[0] += 90.0f;
    }
}

s32 func_80800188_chdiggerbossshell(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        func_808001EC_chdiggerbossshell(arg0);
        break;
    case 0x3D:
        actor_mark_delete(func_80800330_chdiggerbossshell(arg0));
        break;
    default:
        return 0;
    }
    return 1;
}

void func_808001EC_chdiggerbossshell(Actor *arg0)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 50.0f;
    func_800BBCB8(sp34, NULL, 1.4f, 1, _fxgenlist_entrypoint_2());
    _subaddieaudioquick_entrypoint_2(arg0, sp34, D_808005F0_chdiggerbossshell);
    func_800E1610(0, 20.0f, 0.9f, arg0->position);
    func_80018820(0, 2.0f, 0.25f);
    sp34[1] += 50.0f;
    func_808002CC_chdiggerbossshell(sp34);
    actor_disableCollision(arg0);
    func_80101FDC(arg0, 2);
    func_80108B04(arg0, 0);
}

void func_808002CC_chdiggerbossshell(f32 *arg0)
{
    s32 sp1C;

    sp1C = func_800C8A98();
    func_800C8CB8(sp1C, arg0);
    func_800C8E84(sp1C, D_80800600_chdiggerbossshell);
    func_800C8E54(sp1C, 600.0f, 1000.0f);
    _chlightfader_entrypoint_1(sp1C, 1.4f, 5);
}

Actor *func_80800330_chdiggerbossshell(Actor *arg0)
{
    f32 angle;
    s32 i;
    Actor *child;
    f32 sp40[3];

    angle = func_8010CD28(arg0) + arg0->unk54;
    ml_vec3f_copy(sp40, arg0->position);
    if (sp40[1] < 7500.0f)
    {
        sp40[1] = 7500.0f;
    }
    sp40[1] += 60.0f;
    for (i = 0; i < 4; i++)
    {
        child = func_80108528(0x4F4, sp40, (s32)angle, &arg0);
        func_80102FDC(child, arg0->scale);
        func_80103140(child, (u16)(i + 0x905), 0);
        LOCAL(child)->unk24 = LOCAL(arg0)->unk24;
        angle = ml_normalizeAngle_f(angle + 90.0f);
    }
    return arg0;
}

void func_8080044C_chdiggerbossshell(Actor *arg0)
{
    arg0->unk58 = 1.75f;
}

void func_8080045C_chdiggerbossshell(Actor *arg0)
{
    if (arg0->unk70_10 == 1)
    {
        if (func_8010B990(arg0, 0x400005) & 0x20)
        {
            func_80800504_chdiggerbossshell(arg0);
        }
        if (timer_reachedZero(&arg0->unk58))
        {
            _subaddiefade_entrypoint_3(arg0);
        }
    }
}

s32 func_808004C8_chdiggerbossshell(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        func_80800504_chdiggerbossshell(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800504_chdiggerbossshell(Actor *arg0)
{
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 3, D_8080060C_chdiggerbossshell);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}
