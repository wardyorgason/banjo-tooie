#include "common.h"

void character_getCoords(s32, f32[3]);
Actor* func_80108474(u32, f32*, s32);
void* actor_getAdditionalMem(Actor*, u32);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);
s32 func_801039E4(Unk80132ED0*);
void func_800E3A58(Vec3f*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F0F9C(f32, f32);
f32 func_80013970(f32);
void func_800DF410(s32);
void func_800DF830(s32);
void* func_800DE448(f32*, f32*, f32, f32*, s32);
s32 func_800A940C(s32);
void func_800C4B90(s32, f32, f32);
void func_800CB840(s32, s32);
void func_800CB870();
void func_80109CC4(f32*, f32, s32);
f32 time_getDelta(void);
void func_800FFA88(Unk80132ED0*);
void ml_vec3f_copy(f32[3], f32[3]);

typedef struct {
    /* 0x0 */ Actor* unk0;
    /* 0x4 */ f32 unk4;
} ChPingExtra;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/ping/func_80800000_chping.s")
#else
// NONMATCHING: registers, one stack slot and instruction order only
void func_80800000_chping(Actor* arg0, s32 arg1)
{
    Vec3f sp84;
    ChPingExtra* extra;
    s32 s5;
    f32 f12;
    f32 f26;
    f32 f20;
    s32 i;

    extra = actor_getAdditionalMem(arg0, 0);
    s5 = func_801039E4(arg0->unk0);
    func_800E3A58(&sp84);
    for (i = 0; i < 3; i++)
    {
        f12 = extra->unk4 - i * 0.4f;
        if (!(f12 < 0.0f) && !(f12 > 3.0f))
        {
            f26 = ml_map_f(f12, 0.0f, 3.0f, 0.5f, 30.0f);
            f20 = ml_map_f(extra->unk4, 0.0f, 3.0f, 40.0f, 0.0f);
            func_800DF410(10.0f + f20 + f20 * func_80013970(func_800F0F9C(extra->unk4, 0.5f) * 360.0f));
            func_800DF830(2);
            func_800DE448(arg0->position, sp84.f, f26, 0, s5);
        }
    }
}
#endif

void func_808001B8_chping(Actor* arg0)
{
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    Vec3f sp3C;
    Unk80132ED0* sp38;
    ChPingExtra* extra;

    extra = actor_getAdditionalMem(arg0, 0);
    sp38 = extra->unk0;
    character_getCoords((s32)extra->unk0, sp3C.f);
    sp3C.pos.y += 60.0f;
    ml_vec3f_copy(arg0->position, sp3C.f);
    sp48 = extra->unk4;
    sp5C = func_800F0F9C(extra->unk4, 0.5f);
    sp58 = func_80013970(sp5C * 360.0f);
    sp54 = func_80013970(sp5C * 360.0f + 180.0f);
    sp50 = ml_map_f(sp48, 0.0f, 3.0f, 3.0f, 0.01f);
    func_800C4B90(func_800A940C(sp38), sp58 * sp50, sp54 * sp50);
    if (sp48 < 3.0f)
    {
        sp4C = ml_map_f(sp48, 0.0f, 3.0f, 14.0f, 840.0f);
        actor_enableCollision(arg0);
        func_800CB840(5, arg0);
        func_80109CC4(arg0->position, sp4C, arg0->unk0);
        func_800CB870();
        actor_disableCollision(arg0);
    }
    extra->unk4 += time_getDelta();
    if (extra->unk4 > 4.2f)
    {
        func_800FFA88(arg0->unk0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/ping/chping_entrypoint_0.s")
#else
// NONMATCHING: one stack slot offset only (Vec3f at sp+0x1C vs sp+0x20)
Unk80132ED0* chping_entrypoint_0(s32 arg0)
{
    Actor* actor;
    ChPingExtra* extra;
    Vec3f sp20;
    s32 arg0v;

    arg0v = arg0;
    character_getCoords(arg0v, sp20.f);
    actor = func_80108474(0x169, sp20.f, 0);
    extra = actor_getAdditionalMem(actor, 0);
    extra->unk4 = 0.0f;
    extra->unk0 = (Actor*)arg0v;
    actor_disableCollision(actor);
    return actor->unk0;
}
#endif

extern ActorData D_80800410_chping;
ActorData* chping_entrypoint_1()
{
    return &D_80800410_chping;
}
