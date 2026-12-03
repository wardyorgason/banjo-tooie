#include "common.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void func_80800000_chbosskogsdoor(Actor *arg0)
{
    if (flag_getValue(0x1B8)) {
        arg0->unk58 = arg0->unk74_7 / 10.0f;
        func_80101FDC(arg0, 9);
    } else {
        arg0->unk58 = 0.0f;
    }
    ((f32 *)arg0->actorData)[7] = arg0->position[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bosskogsdoor/func_80800090_chbosskogsdoor.s")

s32 func_80800458_chbosskogsdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x49) {
        if (arg2 == 0x40) {
            _capod_entrypoint_13(arg0->unk0, 0, 1, 0x930);
            func_80101FDC(arg0, 2);
            ml_vec3f_assign_value((f32 *)arg0->actorData, -7472.0f, 2405.0f, -1240.0f);
            ((f32 *)arg0->actorData)[5] = 5.0f;
            return 1;
        }
        return 0;
    }
    return 0;
}

extern ActorData D_80800918_chbosskogsdoor;
ActorData* chbosskogsdoor_entrypoint_0()
{
    return &D_80800918_chbosskogsdoor;
}
void func_808004F4_chbosskogsdoor(Actor *arg0)
{
    if (flag_getValue(0x1B8)) {
        func_80102424(arg0, 4);
        arg0->unk74_30 = 1;
    } else {
        func_80102424(arg0, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bosskogsdoor/func_80800544_chbosskogsdoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bosskogsdoor/func_80800714_chbosskogsdoor.s")

extern ActorData D_808009EC_chbosskogsdoor;
ActorData* chbosskogsdoor_entrypoint_1()
{
    return &D_808009EC_chbosskogsdoor;
}
