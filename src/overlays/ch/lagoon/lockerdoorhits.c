#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1E97EF0.h"
#include "core2/1ED8C80.h"
#include "core2/1E9A960.h"
#include "core2/1E93440.h"

void func_808001B0_chlagoonlockerdoorhits(void);
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0);

extern s32 D_808003CC_chlagoonlockerdoorhits[];
extern s32 D_808003A0_chlagoonlockerdoorhits[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_80800000_chlagoonlockerdoorhits.s")

s32 func_8080010C_chlagoonlockerdoorhits(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40) {
        flag_setValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR, 1);
        actor_mark_delete(arg0);
        func_800C4AF0(arg0->position, D_808003CC_chlagoonlockerdoorhits);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808003A0_chlagoonlockerdoorhits);
        func_808001B0_chlagoonlockerdoorhits();
        return 1;
    }
    if (arg1 == 0x95) {
        func_8080022C_chlagoonlockerdoorhits(arg0);
        return 1;
    }
    return 0;
}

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
