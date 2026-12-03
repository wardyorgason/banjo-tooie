#include "common.h"

extern ActorData D_808000F0_chbottlesplantgrill;
ActorData* chbottlesplantgrill_entrypoint_0()
{
    return &D_808000F0_chbottlesplantgrill;
}
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "core2/1EE4020.h"
#include "gl/cutDll.h"
#include "ch/doormake.h"

void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor *, s32, s32);

void func_8080000C_chbottlesplantgrill(Actor *arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 250.0f, 0, -1)) {
        _chdoormake_entrypoint_6(arg0, 1.0f);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_8(arg0, 5);
        _chdoormake_entrypoint_12(arg0, 0, 0x65);
        _chdoormake_entrypoint_9(arg0, 0, 3, 0x2900);
    }
    func_8010A800(arg0, 0);
    if (!_glcutDll_entrypoint_19(0x65)) {
        if (flag_getValue(0x1A5) || flag_getValue(0x3B)) {
            actor_mark_delete(arg0);
        }
    }
}
