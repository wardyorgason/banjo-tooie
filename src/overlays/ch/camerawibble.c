#include "common.h"
#include "core1/1E2B200.h"

void func_800C4B90(s32, f32, f32);
f32 time_getDelta(void);
void func_8080006C_chcamerawibble();

extern ActorData D_808000E0_chcamerawibble;
ActorData* chcamerawibble_entrypoint_0()
{
    return &D_808000E0_chcamerawibble;
}
void func_8080000C_chcamerawibble(Actor *arg0) {
    *(f32 *)&arg0->actorData[3] = arg0->unk74_7 * 10.0f;
    arg0->unk54 = arg0->scale;
}

void func_8080004C_chcamerawibble()
{
    func_8080006C_chcamerawibble();
}

void func_8080006C_chcamerawibble(Actor *arg0) {
    f32 v;

    v = func_80013970(arg0->unk58) * arg0->unk54;
    func_800C4B90(0, v, -v);
    arg0->unk58 += time_getDelta() * *(f32 *)&arg0->actorData[3];
}
