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

typedef struct {
    /* 0x00 */ u32 w0;
    /* 0x04 */ u32 w1;
} GfxCmd;

extern Unk8002C230Game* D_800411F4;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];

u32 osVirtualToPhysical(void* addr);
void func_80028C04(Unk8002C230Fb*, f32);

u32* func_8002C230(u8* arg0, u32* arg1)
{
    GfxCmd* ptr;
    s32 i;
    GfxCmd* c0;
    GfxCmd* c1;
    GfxCmd* c2;
    GfxCmd* c3;
    GfxCmd* c4;
    GfxCmd* c5;
    Unk8002C230Fb* fb;
    GfxCmd* c6;
    GfxCmd* c7;
    GfxCmd* c8;

    ptr = (GfxCmd*)arg1;
    c0 = ptr++;
    c0->w0 = 0x020004E0;
    c0->w1 = 0x2E0;
    for (i = 0; i < D_800411F4->unk3C; i++) {
        ptr = (GfxCmd*)D_800411F4->unk30->unk4(arg0, (u32*)ptr, i);
        if (D_8007EA33[i] != 0) {
            if (D_8007EA34[i] != 0) {
                do {
                    c1 = ptr++;
                    c1->w0 = 0xC008000;
                    c1->w1 = 0x7C004E0;
                } while (0);
            } else {
                do {
                    c2 = ptr++;
                    c2->w0 = 0xC007FFF;
                    c2->w1 = 0x7C00650;
                } while (0);
            }
        } else {
            if (D_8007EA34[i] != 0) {
                do {
                    c3 = ptr++;
                    c3->w0 = 0xC008000;
                    c3->w1 = 0x7C00650;
                } while (0);
            } else {
                do {
                    c4 = ptr++;
                    c4->w0 = 0xC007FFF;
                    c4->w1 = 0x7C00650;
                } while (0);
            }
            c5 = ptr++;
            c5->w0 = 0xC007FFF;
            c5->w1 = 0x7C004E0;
        }
        if (D_800411F4->unk34[i].unk44->unk2 > 0) {
            fb = D_800411F4->unk34[i].unk44;
            if (fb->unk28 != 0) {
                func_80028C04(fb, (f32)D_800411F4->unk40);
            }
            c6 = ptr++;
            c6->w0 = 0x0B000020;
            c6->w1 = osVirtualToPhysical(fb->unk8);
            c7 = ptr++;
            c7->w0 = 0x0E0004E0;
            c7->w1 = osVirtualToPhysical(fb->unk2C) & 0xFFFFFF & 0xFFFFFF;
            c8 = ptr++;
            c8->w0 = 0x0E000650;
            c8->w1 = osVirtualToPhysical(fb->unk30) & 0xFFFFFF & 0xFFFFFF;
            fb->unk28 = 0;
        }
    }
    return (u32*)ptr;
}
