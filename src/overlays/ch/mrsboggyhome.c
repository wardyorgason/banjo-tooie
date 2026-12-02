#include "common.h"
#include "su/expression.h"
#include "su/deflect.h"
#include "su/baddiedialog.h"
#include "gl/cutDll.h"
#include "core2/1EDB4D0.h"

extern ActorData D_808001F0_chmrsboggyhome;
extern s32 D_808001B0_chmrsboggyhome;
extern s32 D_80800238_chmrsboggyhome;

void func_80800174_chmrsboggyhome(Actor *arg0);
ActorData* chmrsboggyhome_entrypoint_0()
{
    return &D_808001F0_chmrsboggyhome;
}
void func_8080000C_chmrsboggyhome(Actor *arg0)
{
    if (_glcutDll_entrypoint_20())
    {
        func_80102424(arg0, 3);
    }
    else if (!flag_getValue(0x1CD))
    {
        actor_mark_delete(arg0);
    }
}

void func_8080005C_chmrsboggyhome(Actor *arg0)
{
    _sudeflect_entrypoint_1(arg0->position, 200.0f, 0.0f, 100.0f, 0xA);
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    if (arg0->unk70_10 == 1)
    {
        func_80800174_chmrsboggyhome(arg0);
    }
}

void func_808000D0_chmrsboggyhome(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_808000F0_chmrsboggyhome(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 sp1C;

    switch (arg1)
    {
    case 0x2E:
        func_80102424(arg0, 1);
        break;
    case 0x95:
        sp1C = _suexpression_entrypoint_7(arg0, 1, 0x3E);
        _suexpression_entrypoint_12(sp1C, 60.0f, 20.0f);
        _suexpression_entrypoint_17(sp1C, 1000);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800174_chmrsboggyhome(Actor *arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800238_chmrsboggyhome, &D_808001B0_chmrsboggyhome, 4);
}
