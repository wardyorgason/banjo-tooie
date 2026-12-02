#include <ultra64.h>
#include "gfx.h"
#include "core2/1E99980.h"

extern s32 D_801288B0;
extern s32 D_80128AF4;
extern void* D_80128AF0;
extern s16 D_80128A12;
extern struct {
    u32 pad0_31 : 21;
    u32 unk0_10 : 1;
    u32 pad0_9 : 10;
} D_80128A0C;

typedef struct {
    u8 pad0[0x118];
    s16 unk118[2];
    u8 pad11C[0x42];
    u8 pad15E_4 : 4;
    u8 unk15E_3 : 1;
    u8 pad15E_0 : 3;
} Unk801288B0_A;

typedef struct {
    u8 pad0[0x118];
    s16 unk118[2];
    u8 pad11C[0x42];
    u16 unk15E_15 : 1;
    u16 pad15E_0 : 15;
} Unk801288B0_B;

void _gcdialogcamera_entrypoint_10(s32 *, s32, s32);
void *_gcnewpause_entrypoint_0(s32);
void _gcnewpause_entrypoint_1(void *);
void func_800EA34C(s32);

s32 func_800C0090(Unk80132ED0 *arg0, s32 arg1) {
    s32 ret;

    if (arg1 == -1) {
        ret = 0;
    } else {
        ret = arg1 == arg0->unk12_1;
    }
    return ret;
}

void func_800C00BC()
{
    _gcdialogDll_entrypoint_0(&D_801288B0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C00E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0130.s")

void func_800C01A8(s16 arg0, s32 arg1) {
    _gcdialogcamera_entrypoint_10(&D_801288B0, arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C01D8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0208.s")

s16 func_800C0258(void) {
    Unk801288B0_B *d = (Unk801288B0_B *)&D_801288B0;

    return d->unk118[d->unk15E_15] + 0xC;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0284.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0308.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0438.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C04C8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0534.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C05B8.s")

s32 func_800C0638(void) {
    return D_80128A12 != -1;
}

s32 func_800C064C(void) {
    return D_80128A12;
}

void func_800C0658()
{
    _gcdialogexec_entrypoint_2(&D_801288B0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C067C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C06C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0710.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C075C.s")

s32 func_800C07F4(void) {
    return D_80128A0C.unk0_10;
}

void func_800C0808()
{
    _gcdialogexec_entrypoint_8(&D_801288B0);
}

void func_800C082C(s32 arg0) {
    ((Unk801288B0_A *)&D_801288B0)->unk15E_3 = arg0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0850.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0890.s")

void func_800C08C0(void) {
    if (D_80128AF0 != 0) {
        D_80128AF0 = defrag(D_80128AF0);
    }
}

void func_800C08F8(void) {
    D_80128AF0 = _gcnewpause_entrypoint_0(D_80128AF4);
}

void func_800C0920(void) {
    _gcnewpause_entrypoint_1(D_80128AF0);
    D_80128AF0 = NULL;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0948.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0984.s")

void func_800C0A2C(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0A34.s")

s32 func_800C0BB4()
{
    return D_80128AF4;
}

// Probably a file split here based on bk decomp and bss (D_80128AF4)

extern Gfx D_8011A7E0[];
extern Gfx D_8011A840[];

#define ROUND_UP_DIVIDE(x, y) (((x) + (y) - 1) / (y))

#if 0
// Scratch: https://decomp.me/scratch/iFD8T
// Much higher percent scratch with expanded macros: https://decomp.me/scratch/cyGKA

// copy_framebuffer
void func_800C0BC0(Gfx** gfx, void* destination, void* source) {
    s32 row;
    s32 col;
    Gfx* cur_gfx = *gfx;
    
    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A7E0));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(destination));
    
    for (row = 0; row < ROUND_UP_DIVIDE(SCREEN_HEIGHT, 32); row++) {
        for (col = 0; col < ROUND_UP_DIVIDE(SCREEN_WIDTH, 32); col++) {
            gDPLoadTextureTile(cur_gfx++, osVirtualToPhysical(source), G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, SCREEN_HEIGHT,
                (col * 32), (row * 32), ((col + 1) * 32 - 1), ((row + 1) * 32 - 1), 0,
                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(cur_gfx++,
                (col * 32) * 4, (row * 32) * 4,
                ((col + 1) * 32) * 4, ((row + 1) * 32) * 4,
                0,
                (col * 32) << 5, (row * 32) << 5,
                1 << 10, 1 << 10);
        }
    }
    
    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A840));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(func_80014F00()));
    
    *gfx = cur_gfx;
}
#else
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0BC0.s")
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0F8C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0FD8.s")

void func_800C1044(s32 arg0) {
    func_800EA34C(1);
}
