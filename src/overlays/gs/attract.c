#include "common.h"

typedef struct {
    s32 unk0;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    f32 unk8;
} GsAttractState;

typedef struct {
    s16 unk0;
    s8 unk2;
    u8 pad3;
    u8 unk4;
    u8 pad5;
} GsAttractShot;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    GsAttractShot *unk4;
    u8 pad8[4];
} GsAttractScene;

typedef struct {
    u8 unk0;
    u8 unk1;
} GsAttractSel;

extern GsAttractState D_8013546C;
extern GsAttractSel D_80135470;
#define gsAttractSel D_80135470
extern GsAttractScene D_80800490_gsattract[];
extern s16 widescreen_enabled;

void func_800A791C(s32, s32, s32);
int func_800A8264();
void func_800A9B84(void);
void func_800A9B8C(s32, s32);
void func_800A9BA0(s32, s32, s32);
void func_800D3A14(s32);
void func_800FE4E4(void);
void func_80800274_gsattract(s32 arg0);
void func_808002A4_gsattract(s32 arg0);

void gsattract_entrypoint_0(void) {
    D_8013546C.unk8 = 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/attract/gsattract_entrypoint_1.s")

void gsattract_entrypoint_2(s32 arg0) 
{
}
void gsattract_entrypoint_3(void) {
    s32 n;

    if (!func_800A8264()) {
        n = gsAttractSel.unk1 + 1;
        if (n >= D_80800490_gsattract[gsAttractSel.unk0].unk3) {
            n = 0;
        }
        func_808002A4_gsattract(n);
    }
}

void gsattract_entrypoint_4(void) {
    D_8013546C.unk4 = 2;
}

void func_80800274_gsattract(s32 arg0) {
    gsAttractSel.unk0 = arg0;
    gsAttractSel.unk1 = D_80800490_gsattract[gsAttractSel.unk0].unk3;
}

void func_808002A4_gsattract(s32 arg0) {
    GsAttractShot *shot;

    gsAttractSel.unk1 = arg0;
    shot = &D_80800490_gsattract[gsAttractSel.unk0].unk4[arg0];
    if (shot->unk2 < 0) {
        func_800A791C(shot->unk0, 1, 1);
    } else {
        func_800D3A14(shot->unk4);
        func_800A9BA0(2, shot->unk0, shot->unk2);
    }
}

void gsattract_entrypoint_5(s32 arg0) {
    if (!func_800A8264()) {
        if (widescreen_enabled) {
            arg0 = 1;
        }
        if (arg0 != gsAttractSel.unk0) {
            func_80800274_gsattract(arg0);
        }
        func_800FE4E4();
        func_800A9B84();
        func_800A9B8C(D_80800490_gsattract[gsAttractSel.unk0].unk0, D_80800490_gsattract[gsAttractSel.unk0].unk2);
        gsattract_entrypoint_3();
    }
}
