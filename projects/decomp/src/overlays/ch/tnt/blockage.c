#include "common.h"
#include "ch/exploder.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"

s32 func_808000A8_chtntblockage(Actor *arg0);
void func_80800184_chtntblockage(Actor *arg0);
void _chtntdetonator_entrypoint_1(Actor *, s32);
extern s32 D_80800288_chtntblockage[];
extern s32 D_8080029C_chtntblockage[];

extern ActorData D_80800240_chtntblockage;
ActorData* chtntblockage_entrypoint_0()
{
    return &D_80800240_chtntblockage;
}
void func_8080000C_chtntblockage(Actor *arg0)
{
    if (arg0->unk70_10 == 2)
    {
        arg0->unk58 += time_getDelta();
        if (0.5f < arg0->unk58)
        {
            func_800C4AF0(arg0->position, D_80800288_chtntblockage);
            actor_mark_delete(arg0);
        }
    }
}

void func_80800088_chtntblockage(Actor *arg0)
{
    _subaddiefade_entrypoint_14(arg0);
}

s32 func_808000A8_chtntblockage(Actor *arg0)
{
    return arg0->unk74_7 + 0x4C;
}

s32 func_808000B8_chtntblockage(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];

    switch (arg1)
    {
    case 5:
        ml_vec3f_copy(sp24, arg0->position);
        ml_translateAngleDist(sp24, arg0->rotation[1], -300.0f);
        sp24[1] -= 110.0f;
        _chexploder_entrypoint_3(arg0, sp24, 0);
        break;
    case 0x90:
        func_80800184_chtntblockage(arg0);
        break;
    case 0x95:
        _chtntdetonator_entrypoint_1(arg0, func_808000A8_chtntblockage(arg0));
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800184_chtntblockage(Actor *arg0)
{
    Actor *s0;

    s0 = func_80106790(func_80101080());
    _chexploder_entrypoint_12(s0, 0x32);
    _chexploder_entrypoint_6(s0, 1200.0f, 1400.0f);
    _chexploder_entrypoint_13((s32)s0, 4);
    _chexploder_entrypoint_15((s32)s0, 1, 1.2f);
    func_800BABB8(0, arg0->position, (f32 *)s0->actorData, arg0->scale, D_8080029C_chtntblockage);
    flag_setValueTrue(func_808000A8_chtntblockage(arg0));
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
}
