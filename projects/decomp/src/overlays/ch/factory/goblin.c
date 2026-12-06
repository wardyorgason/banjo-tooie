#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1E8DFA0.h"
#include "core2/1EE27C0.h"
#include "su/coaster.h"

extern ActorData D_80800298_chfactorygoblin;
extern s32 D_808002E0_chfactorygoblin;

void func_8080007C_chfactorygoblin(Actor*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

ActorData* chfactorygoblin_entrypoint_0()
{
    return &D_80800298_chfactorygoblin;
}

void func_8080000C_chfactorygoblin(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_8010A3E8(arg0, 0.75f);
}

void func_8080003C_chfactorygoblin(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB6) {
        func_8080007C_chfactorygoblin(arg0);
    }
    _sucoaster_entrypoint_21(arg0, arg1, arg2);
}

void func_8080007C_chfactorygoblin(Actor* arg0)
{
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    s32 count;
    s32 obj;
    s32 i;

    count = rand_iBounded(6, 8);
    ml_vec3f_copy(sp84, arg0->position);
    ml_translateAngleDist(sp84, arg0->rotation[1], arg0->scale * 200.0f);
    ml_vec3f_copy(sp78, sp84);
    sp78[1] -= 5.0f;
    obj = func_800B53A4(count);
    for (i = 0; i < count; i++) {
        ml_vec3f_getVecFromYaw(sp6C, (f32)i * (360.0f / (f32)count), 20.0f);
        ml_vec3f_add(sp6C, sp84);
        func_800BABB8(obj, sp6C, sp78, arg0->scale * 0.5f, &D_808002E0_chfactorygoblin);
    }
}
