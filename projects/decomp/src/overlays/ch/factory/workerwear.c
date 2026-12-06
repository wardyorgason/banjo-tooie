#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE4020.h"

extern ActorData D_80800438_chfactoryworkerwear;
ActorData* chfactoryworkerwear_entrypoint_0()
{
    return &D_80800438_chfactoryworkerwear;
}
typedef struct {
    f32 unk0;
    f32 unk4[3];
    f32 unk10[3];
    f32 unk1C;
    f32 unk20;
    u8 unk24;
} WorkerWearMem;

extern s32 D_80800480_chfactoryworkerwear[];

void func_8080000C_chfactoryworkerwear(Actor *arg0, s32 arg1)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 2:
        mem->unk0 = arg0->scale;
        ml_vec3f_copy(mem->unk4, arg0->position);
        func_8010A800(arg0, 1);
        break;
    case 3:
        ml_vec3f_copy(arg0->position, mem->unk10);
        arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f);
        arg0->scale = 1.0f;
        break;
    case 4:
        arg0->rotation[2] = 0.0f;
        arg0->scale = 0.4f;
        func_801032B0(arg0, 0x83C, arg0->unk0->unk16);
        break;
    }
    func_80102424(arg0, arg1);
}

void func_80800100_chfactoryworkerwear(Actor *arg0)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk24 = 0;
}

void func_80800124_chfactoryworkerwear(s32 arg0) 
{
}
void func_8080012C_chfactoryworkerwear(Actor *arg0)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        func_800EFE50(arg0->position, mem->unk4, mem->unk10, mem->unk1C);
        arg0->scale = ml_mapNormal_f(mem->unk1C, mem->unk0, 0.4f);
        break;
    case 3:
        arg0->rotation[2] += mem->unk20 * time_getDelta();
        break;
    case 4:
        func_800BBCB8(arg0->position, 0, 1.0f, 5, D_80800480_chfactoryworkerwear);
        func_800EFE50(arg0->position, mem->unk4, mem->unk10, mem->unk1C);
        arg0->position[1] += func_80013970(mem->unk1C * 180.0f) * 30.0f;
        arg0->scale = ml_mapNormal_f(mem->unk1C, mem->unk0, 0.4f);
        break;
    }
}

void func_80800260_chfactoryworkerwear(Actor *arg0, s32 arg1)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk24 = arg1;
    switch (arg1) {
    case 1:
        func_8080000C_chfactoryworkerwear(arg0, 2);
        break;
    case 2:
        func_8080000C_chfactoryworkerwear(arg0, 3);
        break;
    case 3:
        func_8080000C_chfactoryworkerwear(arg0, 4);
        break;
    }
}

void func_808002E4_chfactoryworkerwear(Actor *arg0)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80101038(mem->unk10);
    mem->unk1C = func_80101068();
}

void func_80800320_chfactoryworkerwear(Actor *arg0)
{
    WorkerWearMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk20 = func_80101068();
}

s32 func_80800350_chfactoryworkerwear(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x21:
        switch (*(s16 *)&arg2) {
        case 1:
            func_80800260_chfactoryworkerwear(arg0, *((s16 *)&arg2 + 1));
            break;
        case 2:
            func_80800320_chfactoryworkerwear(arg0);
            break;
        case 3:
            func_808002E4_chfactoryworkerwear(arg0);
            break;
        }
        break;
    case 0x2C:
        func_800FFA88(arg0->unk0);
        break;
    }
    return 0;
}
