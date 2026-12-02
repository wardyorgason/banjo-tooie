#include "common.h"

s32 func_800F5EF8(s32);
s32 func_80110014(s32);
void func_8010FDEC(s32, s32);
void func_801106A0(s32);
void func_801106A8(s32, s32);
void func_80110720(s32, s32);
void func_80110770(s32, s32);
void func_80110790(s32, s32);
void func_8010FDA8(s32, s32, s32);
void func_801108A0(s32);
void func_80110928(s32);
void func_8010FD88(s32);
void func_801110EC(s32, s32, s32);

void plcamera_entrypoint_0(s32 arg0) {
    s32 sp1C = func_800F5EF8(arg0);

    func_801108A0(func_80110014(sp1C));
    func_8010FD88(sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/plcamera_entrypoint_1.s")

void plcamera_entrypoint_2(s32 arg0, s32 arg1) {
    func_801106A8(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_3(s32 arg0, s32 arg1) {
    func_80110720(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_4(s32 arg0, s32 arg1) {
    func_80110770(func_80110014(func_800F5EF8(arg0)), arg1);
}

void plcamera_entrypoint_5(s32 arg0, s32 arg1) {
    func_80110790(func_80110014(func_800F5EF8(arg0)), arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/plcamera_entrypoint_6.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/plcamera_entrypoint_7.s")

void plcamera_entrypoint_8(s32 arg0) {
    s32 sp1C = func_800F5EF8(arg0);

    func_80110928(func_80110014(sp1C));
    func_8010FD88(sp1C);
}

void plcamera_entrypoint_9(s32 arg0, s32 arg1, s32 arg2) {
    func_801110EC(func_80110014(func_800F5EF8(arg0)), arg1, arg2);
}

void plcamera_entrypoint_10(s32 arg0) {
    func_801106A0(func_80110014(func_800F5EF8(arg0)));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/func_80800300_plcamera.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/plcamera_entrypoint_11.s")

void plcamera_entrypoint_12(s32 arg0, s32 arg1, s32 arg2) {
    func_8010FDA8(func_800F5EF8(arg0), arg1, arg2);
}

void plcamera_entrypoint_13(s32 arg0, s32 arg1) {
    func_8010FDEC(func_800F5EF8(arg0), arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/pl/camera/plcamera_entrypoint_14.s")
