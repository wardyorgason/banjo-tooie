#include "common.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"

extern s32 D_80800148_chfactorysmoke;

void func_808000A8_chfactorysmoke(Actor *arg0);

extern ActorData D_80800100_chfactorysmoke;
ActorData* chfactorysmoke_entrypoint_0()
{
    return &D_80800100_chfactorysmoke;
}
void func_8080000C_chfactorysmoke(Actor *arg0)
{
    arg0->unk58 = rand_fBounded(0.55f, 0.65f);
}

void func_80800044_chfactorysmoke(Actor *arg0)
{
    if (arg0->unk70_10 == 1) {
        if (timer_reachedZero(&arg0->unk58)) {
            func_808000A8_chfactorysmoke(arg0);
            arg0->unk58 = rand_fBounded(0.55f, 0.65f);
        }
    }
}

void func_808000A8_chfactorysmoke(Actor *arg0)
{
    func_800BBCB8(arg0->position, NULL, 1.0f, 4, &D_80800148_chfactorysmoke);
}
