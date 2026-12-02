#include "ch/lagoonentrygate.h"
#include "ch/doormake.h"
#include "core2/1EB3750.h"
#include "core2/1EAD6C0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB2840.h"
#include "core2/1E9A960.h"
#include "gl/cutDll.h"
#include "su/jiggy.h"

void _chdoor_entrypoint_0(Actor *);
void _chdoor_entrypoint_1(Actor *, s32, s32);

void func_80800000_chlagoonentrygate(Actor *arg0) {
    s32 flag;

    if (_sujiggy_entrypoint_20(3)) {
        flag_setValueTrue(0x395);
    }
    if (cheat_isActive(0xB) && !_glcutDll_entrypoint_19(0x7D)) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = 0x395;
    }
    _chdoormake_entrypoint_0(arg0, -150.0f, 0, flag);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/entrygate/func_8080008C_chlagoonentrygate.s")

extern ActorData D_80800150_chlagoonentrygate;
ActorData* chlagoonentrygate_entrypoint_0()
{
    return &D_80800150_chlagoonentrygate;
}
