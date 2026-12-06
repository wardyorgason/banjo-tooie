#include "common.h"
#include "core2/1EA0690.h"
#include "core2/1ED8C80.h"
#include "su/deflect.h"

void func_80800000_chdeflect(Actor *this)
{
    if (ability_getValue(0x14)) {
        actor_mark_delete(this);
    }
}

void func_80800034_chdeflect(Actor *this)
{
    _sudeflect_entrypoint_0(this->position, 0.0f, this->scale * 100.0f, 2);
}

extern ActorData D_80800090_chdeflect;
ActorData* chdeflect_entrypoint_0()
{
    return &D_80800090_chdeflect;
}
