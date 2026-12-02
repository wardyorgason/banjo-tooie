#include "common.h"

s32 map_getCurrent(void);
void func_8010A624(Actor *);

void func_80800000_chwitchytents(Actor *arg0)
{
    if (map_getCurrent() == 0x124) {
        func_8010A624(arg0);
    }
}

extern ActorData D_80800050_chwitchytents;
ActorData* chwitchytents_entrypoint_0()
{
    return &D_80800050_chwitchytents;
}
extern ActorData D_80800098_chwitchytents;
ActorData* chwitchytents_entrypoint_1()
{
    return &D_80800098_chwitchytents;
}
