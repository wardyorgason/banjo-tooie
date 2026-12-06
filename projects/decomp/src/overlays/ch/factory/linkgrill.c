#include "ch/factory/linkgrill.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "ch/skeletonexplode.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"

s32 _gccubesearch_entrypoint_10(s32, s32);
extern s32 D_80800200_chfactorylinkgrill[];
extern s32 D_80800244_chfactorylinkgrill[];

void func_80800000_chfactorylinkgrill(Actor *arg0)
{
    arg0->unk79_4 = _gccubesearch_entrypoint_10(1000, arg0->unk6C_21);
    if (flag_getValue(arg0->unk79_4 + 0x1C0))
    {
        actor_mark_delete(arg0);
    }
}

s32 func_8080006C_chfactorylinkgrill(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x40:
        flag_setValueTrue(arg0->unk79_4 + 0x1C0);
        _chskeletonexplode_entrypoint_7(arg0, arg0->position);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800244_chfactorylinkgrill);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 5, D_80800200_chfactorylinkgrill);
        return 1;
    case 0xF:
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}

extern ActorData D_80800250_chfactorylinkgrill;
ActorData* chfactorylinkgrill_entrypoint_0()
{
    return &D_80800250_chfactorylinkgrill;
}
void func_80800124_chfactorylinkgrill(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_1D9_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800150_chfactorylinkgrill(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7)
    {
        event_sendToActorsOfType(0x3FA, 7, 0);
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800298_chfactorylinkgrill;
ActorData* chfactorylinkgrill_entrypoint_1()
{
    return &D_80800298_chfactorylinkgrill;
}
void func_808001B0_chfactorylinkgrill(Actor *arg0)
{
    _chdoormake_entrypoint_0(arg0, -90.0f, 0, 0x1D9);
    _chdoormake_entrypoint_5(arg0, 1.5f);
    _chdoormake_entrypoint_8(arg0, 2);
}

extern ActorData D_808002E0_chfactorylinkgrill;
ActorData* chfactorylinkgrill_entrypoint_2()
{
    return &D_808002E0_chfactorylinkgrill;
}
