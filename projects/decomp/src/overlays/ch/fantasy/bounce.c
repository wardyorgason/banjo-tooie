#include "common.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void func_80800000_chfantasybounce(Actor *arg0) {
    ml_vec3f_assign_value(arg0->position, -11042.5527f, 8498.5f, -9508.55273f);
}

extern ActorData D_80800060_chfantasybounce;
ActorData* chfantasybounce_entrypoint_0()
{
    return &D_80800060_chfantasybounce;
}
extern ActorData D_808000A8_chfantasybounce;
ActorData* chfantasybounce_entrypoint_1()
{
    return &D_808000A8_chfantasybounce;
}
