#include "core2/1EE92B0.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ PlayerState *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
} Struct1EE92B0;

void func_800CA628(f32 *, s32 *, s32 *);
void func_800CA8B4(s32, s32, s32);
void func_80114C9C(s32, s32, s32);
void func_80114CB0(s32, f32);
void func_80114CC0(s32, f32);
s32 func_801150F0(s32);
s32 _ncpod_entrypoint_2(s16);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010F9C0.s")

s32 func_8010FAE4(s32 arg0) {
    return ((Struct1EE92B0 *)arg0)->unk16;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010FAEC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010FB34.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010FBD4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010FC38.s")

void func_8010FD08(arg0)
    Struct1EE92B0 *arg0;
{
    arg0->unk19 = 1;
    func_8010FC38((s32)arg0);
    arg0->unk19 = 0;
}

void func_8010FD38(Struct1EE92B0 *arg0, f32 arg1) {
    func_80114CB0(arg0->unk10, arg1);
}

void func_8010FD60(Struct1EE92B0 *arg0, f32 arg1) {
    func_80114CC0(arg0->unk10, arg1);
}

void func_8010FD88()
{
    func_8010FD08();
}

void func_8010FDA8(Struct1EE92B0 *arg0, f32 arg1[3], f32 arg2[3]) {
    arg0->unk20 = 0x28;
    ml_vec3f_copy(arg0->unk24, arg1);
    ml_vec3f_copy(arg0->unk30, arg2);
}

void func_8010FDEC(Struct1EE92B0 *arg0, f32 arg1) {
    arg0->unk20 = 0x29;
    arg0->unk3C = arg1;
}

void func_8010FE00(s32 arg0, s32 arg1, s32 arg2) {
    ((Struct1EE92B0 *)arg0)->unk18 = (arg2 == 2);
}

void func_8010FE14(Struct1EE92B0 *arg0, s32 *arg1, s32 *arg2) {
    func_800CA628((f32 *)arg0->unk0, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_8010FE34.s")

s32 func_8010FF80(s32* arg0) {
    return *arg0;
}

void func_8010FF88(Struct1EE92B0 *arg0, s32 arg1, s32 arg2) {
    func_80114C9C(arg0->unk10, arg1, arg2);
}

s32 func_8010FFA8(Struct1EE92B0 *arg0) {
    return arg0->unk16;
}

void func_8010FFB0(s32 arg0, s32 arg1, s32 arg2) {
    func_800CA8B4(((Struct1EE92B0 *)arg0)->unk0, arg1, arg2);
}

s32 func_8010FFD0(Struct1EE92B0 *arg0) {
    return arg0->unk19;
}

s32 func_8010FFD8(Struct1EE92B0 *arg0) {
    s32 ret;

    if (arg0->unkC) {
        ret = func_801150F0(arg0->unkC);
    } else {
        ret = 0;
    }
    return ret;
}

PlayerState *func_80110014(s32 arg0) {
    return ((Struct1EE92B0 *)arg0)->unk4;
}

s32 func_8011001C(Struct1EE92B0 *arg0) {
    return arg0->unk8;
}

s32 func_80110024(Struct1EE92B0 *arg0) {
    if (arg0->unk14) {
        return _ncpod_entrypoint_2(arg0->unk14);
    }
    return 0;
}

s32 func_80110060(Struct1EE92B0 *arg0) {
    return arg0->unk10;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_80110068.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_801100E4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE92B0/func_80110164.s")
