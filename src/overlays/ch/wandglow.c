#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    Unk80132ED0* unk30;
    u8 pad34[4];
    f32 unk38;
} ChWandGlow;

extern void character_getCoords(s32, f32[3]);
extern void func_800F5A2C(s32, s32, f32[3]);
extern int ml_vec3f_is_equal(f32*, f32*);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800DF410(s32);
extern void func_800DF830(s32);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);
extern s32 func_801039E4(Unk80132ED0*);
extern void func_800FFA88();
extern s32 timer_reachedZero(f32*);

extern void func_8080011C_chwandglow(Actor*, s32);

void func_80800000_chwandglow(Actor* arg0, s32 arg1)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];

    character_getCoords(arg0->unk6C_0, sp4C);
    func_800F5A2C(arg0->unk6C_0, 6, sp34);
    if (ml_vec3f_is_equal(sp4C, sp34) == 0) {
        ml_vec3f_copy(arg0->position, sp34);
    }
    ml_vec3f_assign_value(sp40, 0.0f, 0.0f, 0.0f);
    func_800DF410((s32)ml_map_f(((ChWandGlow*)arg0)->unk2C, 0.0f, 1.0f, 0.0f, 255.0f));
    func_800DF830(2);
    func_800DE448(arg0->position, sp40, arg0->scale, NULL, func_801039E4(arg0->unk0));
}

void func_808000E8_chwandglow(Actor* arg0)
{
    ((void (*)(Unk80132ED0*, s32))arg0->actorData[6])(arg0->unk0, arg0->unk6C_0);
}

void func_8080011C_chwandglow(Actor* arg0, s32 arg1)
{
    f32 f;

    switch (arg1) {
    case 2:
        ((ChWandGlow*)arg0)->unk28 = 0.4f;
        ((ChWandGlow*)arg0)->unk2C = 0.0f;
        break;
    case 3:
        ((ChWandGlow*)arg0)->unk2C = 1.0f;
        ((ChWandGlow*)arg0)->unk38 = 1.0f;
        break;
    case 4:
        ((ChWandGlow*)arg0)->unk38 = 1.0f;
        f = ml_map_f(((ChWandGlow*)arg0)->unk2C, 0.0f, 1.0f, 0.0f, 0.3f);
        ((ChWandGlow*)arg0)->unk28 = f;
        if (f == 0.0f) {
            ((ChWandGlow*)arg0)->unk28 += 0.01f;
        }
        break;
    case 5:
        ((ChWandGlow*)arg0)->unk2C = 0.0f;
        break;
    }
    arg0->unk70_10 = arg1;
}

void func_80800218_chwandglow(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 2:
        ((ChWandGlow*)arg0)->unk2C = ml_map_f(((ChWandGlow*)arg0)->unk28, 0.0f, 0.4f, 1, 0.0f);
        if (timer_reachedZero(&((ChWandGlow*)arg0)->unk28)) {
            func_8080011C_chwandglow(arg0, 3);
        }
        break;
    case 3:
        if (((ChWandGlow*)arg0)->unk38 == 1.0f) {
            ((ChWandGlow*)arg0)->unk38 = 0.75f;
        } else {
            ((ChWandGlow*)arg0)->unk38 = 1.0f;
        }
        break;
    case 4:
        ((ChWandGlow*)arg0)->unk2C = ml_map_f(((ChWandGlow*)arg0)->unk28, 0.0f, 0.3f, 0.0f, 1);
        if (timer_reachedZero(&((ChWandGlow*)arg0)->unk28)) {
            func_8080011C_chwandglow(arg0, 5);
        }
        break;
    case 5:
        func_800FFA88(arg0->unk0);
        break;
    }
}

extern Actor* func_80108474(u32, f32*, s32);

Unk80132ED0* chwandglow_entrypoint_0(s32 arg0, Unk80132ED0* arg1)
{
    Actor* a;
    f32 sp18[3];

    func_800F5A2C(arg0, 6, sp18);
    a = func_80108474(0x164, sp18, 0);
    a->unk6C_0 = arg0;
    a->actorData[6] = (u32)arg1;
    func_8080011C_chwandglow(a, 2);
    return a->unk0;
}

void chwandglow_entrypoint_1()
{
    func_800FFA88();
}

extern Actor* func_80106790(Unk80132ED0*);

void chwandglow_entrypoint_2(Unk80132ED0* arg0)
{
    func_8080011C_chwandglow(func_80106790(arg0), 4);
}
extern ActorData D_80800410_chwandglow;
ActorData* chwandglow_entrypoint_3()
{
    return &D_80800410_chwandglow;
}
