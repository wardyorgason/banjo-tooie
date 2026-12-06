#include "common.h"
#include "core2/1EA1DA0.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDED00.h"

extern ActorData D_80800140_chlightdemon;
ActorData* chlightdemon_entrypoint_0()
{
    return &D_80800140_chlightdemon;
}
void func_8080000C_chlightdemon(Actor *arg0)
{
    func_80105834(arg0);
    func_800C8CB8(arg0->actorData[4], arg0->position);
}

void func_8080003C_chlightdemon(Actor *arg0)
{
    func_80105A9C(arg0, 650.0f);
}

extern f32 D_80800194_chlightdemon[];
extern u32 D_80800188_chlightdemon[];

s32 func_80800060_chlightdemon(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    if (arg1 == 0x95)
    {
        temp_v0 = func_800C8A98();
        arg0->actorData[4] = temp_v0;
        func_800C8D4C(temp_v0, D_80800194_chlightdemon);
        func_800C8CB8(arg0->actorData[4], arg0->position);
        func_800C8E84(arg0->actorData[4], D_80800188_chlightdemon);
        return 1;
    }
    return 0;
}

void func_800F796C(s32, s32);

void func_808000D8_chlightdemon(Actor *arg0)
{
    s32 temp_v0;

    temp_v0 = character_getActiveIndex();
    if (func_800F581C(temp_v0) & 0x08000000)
    {
        func_800F796C(temp_v0, 3);
    }
}

extern ActorData D_8080019C_chlightdemon;
ActorData* chlightdemon_entrypoint_1()
{
    return &D_8080019C_chlightdemon;
}
