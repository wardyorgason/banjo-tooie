#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1E97EF0.h"

void func_808001B0_chlagoonlockerdoorhits(void);
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_80800000_chlagoonlockerdoorhits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_8080010C_chlagoonlockerdoorhits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_808001B0_chlagoonlockerdoorhits.s")
#else
// NONMATCHING: the `b` temp is at sp+0x18, original at sp+0x1C (one stack slot)
void func_808001B0_chlagoonlockerdoorhits(void)
{
    s32 val;
    s32 b;
    s32 idx;

    val = flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4);
    if (flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) != 0) {
        b = 0;
    } else {
        b = 1;
    }
    idx = val * 2;
    func_800BF744(idx + 9, b);
    if (flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) != 0) {
        b = 0;
    } else {
        b = 0xF;
    }
    func_800BF744(idx + 0xA, b);
}
#endif


#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_8080022C_chlagoonlockerdoorhits.s")

extern ActorData D_8080045C_chlagoonlockerdoorhits;
ActorData* chlagoonlockerdoorhits_entrypoint_0()
{
    return &D_8080045C_chlagoonlockerdoorhits;
}
