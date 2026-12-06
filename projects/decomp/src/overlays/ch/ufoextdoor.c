#include "common.h"
#include "ch/exploder.h"
#include "core2/1E93440.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "su/baddieaudioquick.h"

s32 func_800F52B8(s32, Unk80132ED0*);
extern s32 D_80800100_chufoextdoor[];
extern s32 D_80800114_chufoextdoor[];

s32 func_80800000_chufoextdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    Unk80132ED0* other;
    f32 sp30[3];

    if (arg1 == 0x3E)
    {
        other = *(Unk80132ED0**)&arg2;
        if (other->unk24_22)
        {
            return 0;
        }
        if (func_800F52B8(other->unk18_5, arg0->unk0) != 0x14)
        {
            return 0;
        }
        ml_vec3f_copy(sp30, arg0->position);
        ml_translateAngleDist(sp30, arg0->rotation[1], -100.0f);
        _chexploder_entrypoint_3(arg0, sp30, 0xE);
        func_800BBCB8(arg0->position, sp30, 0.8f, 5, D_80800114_chufoextdoor);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chufoextdoor);
        flag_setValueTrue(0x3AB);
        return 1;
    }
    return 0;
}

extern ActorData D_80800148_chufoextdoor;
ActorData* chufoextdoor_entrypoint_0()
{
    return &D_80800148_chufoextdoor;
}
