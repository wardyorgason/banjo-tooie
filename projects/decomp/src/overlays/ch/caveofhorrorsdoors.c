#include "common.h"
#include "ch/exploder.h"
#include "su/baddiefade.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"

s32 func_808001A4_chcaveofhorrorsdoors(Actor *arg0);
void func_80800144_chcaveofhorrorsdoors(Actor *arg0);
extern s32 D_80800208_chcaveofhorrorsdoors[];

extern ActorData D_808001C0_chcaveofhorrorsdoors;
ActorData* chcaveofhorrorsdoors_entrypoint_0()
{
    return &D_808001C0_chcaveofhorrorsdoors;
}
void func_8080000C_chcaveofhorrorsdoors(Actor *arg0)
{
    if (flag_getValue(func_808001A4_chcaveofhorrorsdoors(arg0)))
    {
        actor_mark_delete(arg0);
    }
    else
    {
        func_80109EEC(arg0, 0x40);
        _subaddiefade_entrypoint_14(arg0);
        func_8010A63C(arg0);
    }
}

s32 func_8080006C_chcaveofhorrorsdoors(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];

    switch (arg1)
    {
    case 0x40:
        ml_vec3f_copy(sp2C, arg0->position);
        sp2C[1] += 150.0f;
        ml_translateAngleDist(sp2C, arg0->rotation[1], -80.0f);
        _chexploder_entrypoint_3(arg0, sp2C, 7);
        if ((s32)arg0->unk74_7 < 0x34)
        {
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
        }
        break;
    case 0x90:
        func_80800144_chcaveofhorrorsdoors(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800144_chcaveofhorrorsdoors(Actor *arg0)
{
    _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x3C);
    func_800C4AF0(arg0->position, D_80800208_chcaveofhorrorsdoors);
    flag_setValueTrue(func_808001A4_chcaveofhorrorsdoors(arg0));
    actor_mark_delete(arg0);
}

s32 func_808001A4_chcaveofhorrorsdoors(Actor *arg0)
{
    return arg0->unk74_7 + 0x65;
}
