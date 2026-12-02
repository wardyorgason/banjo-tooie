#include "core2/1E7BAB0.h"

typedef struct {
    s8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Local1E7BAB0_B4;

typedef struct {
    u8 pad0[0xB4];
    Local1E7BAB0_B4* unkB4;
} LocalPlayerState1E7BAB0;

s32 func_800B38E8(s32);
void func_800B38A8(s32, s32*);
void func_800C87B8(s32*);
void func_800A22C8(s32*, u32*);
void func_800A1F0C(PlayerState*, s32*);
void func_800DF5D8(u32, u32, u32, s32);
void func_800DF660(s32, s32, s32, s32);
s32 func_800B3310(s32);
void func_800B3370(s32);
void func_800A235C(PlayerState*);
void func_800A25DC(PlayerState*, s32);
s32 func_800C8C18(void);
s32 map_getCurrent(void);

typedef struct {
    s16 map;
    u8 unk2;
    u8 unk3;
} Local1E7BAB0_Map;

extern Local1E7BAB0_Map D_80119270[];

s32 func_800A21C0() 
{
    return 0x14;
}

void func_800A21C8(PlayerState* arg0) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; D_80119270[i].map != -1; i++) {
        if (map == D_80119270[i].map) {
            break;
        }
    }
    ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0 = D_80119270[i].unk2;
    ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk1 = D_80119270[i].unk3;
    if (D_80119270[i].map == -1) {
        if (func_800C8C18() > 0) {
            ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0 = 2;
            ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk1 = 0;
        }
    }
    if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0 >= 3) {
        ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0 = 2;
    }
    func_800A25DC(arg0, ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0);
}

void func_800A22A8(PlayerState* arg0)
{
    func_800A25DC(arg0,0);
}

void func_800A22C8(s32* arg0, u32* arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = (s32)(arg0[i] * arg1[i]) / 256;
    }
}

void func_800A2314(PlayerState* arg0, u32* arg1) {
    s32 sp1C[3];

    func_800C87B8(sp1C);
    func_800A22C8(sp1C, arg1);
    func_800B38A8(((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4, sp1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7BAB0/func_800A235C.s")

void func_800A2534(PlayerState* arg0) {
    ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk3 = 0;
}

void func_800A2540(PlayerState* arg0, s32 arg1) {
    s32 sp1C[3];

    if (func_800A25D0(arg0) == 0) {
        func_800A1F0C(arg0, sp1C);
        func_800DF5D8(sp1C[0], sp1C[1], sp1C[2], arg1);
    } else {
        if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk3 == 0) {
            func_800A235C(arg0);
            ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk3 = 1;
        }
        func_800DF660(1, 0, ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4, arg1);
    }
}

s32 func_800A25D0(PlayerState* arg0) {
    return ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk2;
}

void func_800A25DC(PlayerState* arg0, s32 arg1) {
    if (arg1) {
        ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk2 = 1;
    } else {
        ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk2 = 0;
    }
    if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk2) {
        if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 == 0) {
            ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 = func_800B3310(((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk0);
        }
    } else {
        if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 != 0) {
            func_800B3370(((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4);
            ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 = 0;
        }
    }
}

void func_800A266C(PlayerState* arg0) {
    if (((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 != 0) {
        ((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4 = func_800B38E8(((LocalPlayerState1E7BAB0*)arg0)->unkB4->unk4);
    }
}
