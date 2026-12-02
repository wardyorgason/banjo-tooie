#include "common.h"

typedef struct {
    /* 0x00 */ u32 w0;
    /* 0x04 */ u32 pad4_7 : 25;
    /* 0x04 */ u32 unk4_1 : 6;
    /* 0x04 */ u32 unk4_0 : 1;
    /* 0x08 */ u32 pad8_13 : 19;
    /* 0x08 */ u32 unk8_11 : 2;
    /* 0x08 */ u32 pad8_0 : 11;
    /* 0x0C */ u32 wC;
    /* 0x10 */ u32 pad10_3 : 29;
    /* 0x10 */ u32 unk10_0 : 3;
} PropBits;

extern s16 D_80800140_gspropctrl[];

s32 gspropctrl_entrypoint_0(Prop *arg0) {
    return ((u8 *)arg0)[0xA];
}

s32 gspropctrl_entrypoint_1(Prop *arg0, s32 arg1[3]) {
    arg1[0] = arg0->position[0];
    arg1[1] = arg0->position[1];
    arg1[2] = arg0->position[2];
    return arg0->unk6_7;
}

s32 gspropctrl_entrypoint_2(Prop *arg0) {
    return ((PropBits *)arg0)->unk4_1;
}

s32 gspropctrl_entrypoint_3(Prop *arg0) {
    return ((PropBits *)arg0)->wC;
}

s32 gspropctrl_entrypoint_4(Prop *arg0) {
    return arg0->PropID;
}

void gspropctrl_entrypoint_5(Prop *arg0, s32 arg1) {
    ((PropBits *)arg0)->wC = arg1;
}

s32 gspropctrl_entrypoint_6(Prop *arg0) {
    return ((PropBits *)arg0)->unk8_11 + ((PropBits *)arg0)->unk10_0 * 4;
}

s32 gspropctrl_entrypoint_7(s32 arg0) {
    return D_80800140_gspropctrl[arg0];
}

s32 gspropctrl_entrypoint_8(Prop *arg0) {
    return arg0->unk6_7;
}

void gspropctrl_entrypoint_9(Prop *arg0, s32 arg1[3]) {
    arg1[0] = arg0->position[0];
    arg1[1] = arg0->position[1];
    arg1[2] = arg0->position[2];
}

void gspropctrl_entrypoint_10(Prop *arg0, s16 arg1[3]) {
    arg1[0] = arg0->position[0];
    arg1[1] = arg0->position[1];
    arg1[2] = arg0->position[2];
}

void gspropctrl_entrypoint_11(Prop *arg0, f32 arg1[3]) {
    arg1[0] = arg0->position[0];
    arg1[1] = arg0->position[1];
    arg1[2] = arg0->position[2];
}

s32 gspropctrl_entrypoint_12(Prop *arg0) {
    return arg0->FlagOrRotation;
}

s32 gspropctrl_entrypoint_13(Prop *arg0) {
    return arg0->unkC_0;
}
