#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ u8 unk8[0x20];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ void* unk2C;
    /* 0x30 */ void* unk30;
} Unk8002C230Fb;

typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ Unk8002C230Fb* unk44;
} Unk8002C230Ent;

typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ u32* (*unk4)(u8*, u32*, s32);
} Unk8002C230Fns;

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ Unk8002C230Fns* unk30;
    /* 0x34 */ Unk8002C230Ent* unk34;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
} Unk8002C230Game;

extern Unk8002C230Game* D_800411F4;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];

u32 osVirtualToPhysical(void* addr);
void func_80028C04(Unk8002C230Fb*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E43D60/func_8002C230.s")
#else
// NONMATCHING: original is -O0 (ptr kept in sp+0x44 and reloaded per use, i in sp+0x40, frame 72 with each
// command address spilled; build keeps ptr/i in s-registers with s6=72*i strength reduction, one and instead
// of the original's duplicated 0xFFFFFF mask, and drops the dead `b; nop` tail); calls identical
u32* func_8002C230(u8* arg0, u32* arg1)
{
    u32* ptr;
    u32* cmd;
    Unk8002C230Fb* fb;
    s32 i;

    ptr = arg1;
    cmd = ptr;
    ptr += 2;
    cmd[0] = 0x020004E0;
    cmd[1] = 0x2E0;
    for (i = 0; i < D_800411F4->unk3C; i++) {
        ptr = D_800411F4->unk30->unk4(arg0, ptr, i);
        if (D_8007EA33[i] != 0) {
            if (D_8007EA34[i] != 0) {
                cmd = ptr;
                ptr += 2;
                cmd[0] = 0xC008000;
                cmd[1] = 0x7C004E0;
            } else {
                cmd = ptr;
                ptr += 2;
                cmd[0] = 0xC007FFF;
                cmd[1] = 0x7C00650;
            }
        } else {
            if (D_8007EA34[i] != 0) {
                cmd = ptr;
                ptr += 2;
                cmd[0] = 0xC008000;
                cmd[1] = 0x7C00650;
            } else {
                cmd = ptr;
                ptr += 2;
                cmd[0] = 0xC007FFF;
                cmd[1] = 0x7C00650;
            }
            cmd = ptr;
            ptr += 2;
            cmd[0] = 0xC007FFF;
            cmd[1] = 0x7C004E0;
        }
        fb = D_800411F4->unk34[i].unk44;
        if (fb->unk2 > 0) {
            if (fb->unk28 != 0) {
                func_80028C04(fb, (f32)D_800411F4->unk40);
            }
            cmd = ptr;
            ptr += 2;
            cmd[0] = 0x0B000020;
            cmd[1] = osVirtualToPhysical(fb->unk8);
            cmd = ptr;
            ptr += 2;
            cmd[0] = 0x0E0004E0;
            cmd[1] = osVirtualToPhysical(fb->unk2C) & 0xFFFFFF;
            cmd = ptr;
            ptr += 2;
            cmd[0] = 0x0E000650;
            cmd[1] = osVirtualToPhysical(fb->unk30) & 0xFFFFFF;
            fb->unk28 = 0;
        }
    }
    return ptr;
}
#endif
