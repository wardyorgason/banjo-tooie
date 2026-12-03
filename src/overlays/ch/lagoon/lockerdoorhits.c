#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1E97EF0.h"
#include "core2/1ED8C80.h"
#include "core2/1E9A960.h"
#include "core2/1E93440.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"


void func_808001B0_chlagoonlockerdoorhits(void);
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0);

extern s32 D_808003CC_chlagoonlockerdoorhits[];
extern s32 D_808003A0_chlagoonlockerdoorhits[];

extern s16 D_808003F8_chlagoonlockerdoorhits[];
void func_80103014(Actor *);


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_80800000_chlagoonlockerdoorhits.s")
#else
// NONMATCHING: temp registers of the compare swapped (t9/t1); floats from .rodata, not the R_ late_rodata labels
void func_80800000_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7 - 0x33;
    if (flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) != 0) {
        if (arg0->unk74_7 == flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) + 0x32) {
            actor_mark_delete(arg0);
            return;
        }
    }
    arg0->position[0] = D_808003F8_chlagoonlockerdoorhits[idx * 3] * 100.0f + 8500.0f;
    arg0->position[1] = D_808003F8_chlagoonlockerdoorhits[idx * 3 + 1] * 100.0f + -8000.0f;
    arg0->position[2] = D_808003F8_chlagoonlockerdoorhits[idx * 3 + 2] * 100.0f + -8200.0f;
    func_80103014(arg0);
}
#endif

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


extern s16 D_808003E4_chlagoonlockerdoorhits[];
extern u8 D_80800430_chlagoonlockerdoorhits[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/lockerdoorhits/func_8080022C_chlagoonlockerdoorhits.s")
#else
// NONMATCHING: loop counter registers s1/s2 swapped and the saved idx at sp+0x28 (original sp+0x2C); temps t1/t2/t3 rotated
void func_8080022C_chlagoonlockerdoorhits(Actor* arg0)
{
    s32 val;
    s32 idx;
    u8* p;
    s32 i;
    s32 j;

    idx = arg0->unk74_7 - 0x33;
    val = flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4);
    if (val == 0) {
        while (val == 0 || val >= 0xA) {
            val = rand_i() & 0xF;
            flag_setMultipleValue(FLAG_39F_RANDOMISER_JRL_LOCKER_NAMEPLATES_1, rand_i() & 0x1F, 5);
        }
        flag_setMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, val, 4);
    }
    p = D_80800430_chlagoonlockerdoorhits + flag_getMultipleValue(FLAG_39F_RANDOMISER_JRL_LOCKER_NAMEPLATES_1, 5);
    i = 0xB;
    for (j = 0xC; j != 0x1E; j += 2) {
        func_800BF744(i, 1);
        func_800BF744(j, *p);
        i += 2;
        p++;
    }
    func_808001B0_chlagoonlockerdoorhits();
    if (arg0->unk74_7 == flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) + 0x32) {
        actor_enableCollision(arg0);
    }
    func_80103140(arg0, (u16)D_808003E4_chlagoonlockerdoorhits[idx], 0);
}
#endif

extern ActorData D_8080045C_chlagoonlockerdoorhits;
ActorData* chlagoonlockerdoorhits_entrypoint_0()
{
    return &D_8080045C_chlagoonlockerdoorhits;
}
