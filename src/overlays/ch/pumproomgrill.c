#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"

extern s32 D_80800128_chpumproomgrill[];

void func_808000AC_chpumproomgrill(Actor *arg0);

extern ActorData D_808000E0_chpumproomgrill;
ActorData* chpumproomgrill_entrypoint_0()
{
    return &D_808000E0_chpumproomgrill;
}
void func_8080000C_chpumproomgrill(s32 arg0) 
{
}

s32 func_80800014_chpumproomgrill(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    switch (arg1) {
        case 0x40:
            ml_vec3f_copy(sp1C, arg0->position);
            ml_translateAngleDist(sp1C, arg0->rotation[1], -400.0f);
            _chexploder_entrypoint_3(arg0, sp1C, 15);
            break;
        case 0x90:
            func_808000AC_chpumproomgrill(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808000AC_chpumproomgrill(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800128_chpumproomgrill);
    flag_setValueTrue(0x162);
}
