#include "core2/1E88E90.h"

s32 func_800AF5A0(ImageStruct *arg0) {
    return arg0->unk0;
}

s32 func_800AF5A8(ImageStruct *arg0) {
    return arg0->unk2;
}

void func_800AF5B0(ImageStruct *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->unk4;
    *arg2 = arg0->unk6;
}

void func_800AF5C4(ImageStruct *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = arg0->unk8;
    *arg2 = arg0->unkA;
}

void *func_800AF5D8(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk12;
}

void *func_800AF5E4(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk14;
}

void *func_800AF5F0(ImageStruct *arg0) {
    return (u8 *)arg0 + arg0->unk18;
}

s16* func_800AF5FC(ImageStruct* arg0, s32 arg1) {
    return arg0->unk1C[arg1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E88E90/func_800AF614.s")
#else
// NONMATCHING: register allocation, scheduling, beqz/beqzl and mask-loop shape differ; every GBI word, call and store the same
void func_800AF614(s32 arg0, ImageStruct *img, s32 frame, s32 tmem, s32 rtile, s32 cms, s32 cmt, s32 *width, s32 *height) {
    Gfx **gfx = (Gfx **)arg0;
    s16 *frameInfo;
    u8 *timg;
    s32 masks;
    s32 maskt;
    s32 n;

    frameInfo = func_800AF5FC(img, frame);
    timg = (u8 *)func_800AF5D8(img) + *(s32 *)(frameInfo + 4);
    *width = img->unk8;
    masks = 0;
    *height = img->unkA;
    maskt = 0;
    if (img->unk2 & 1) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal16((*gfx)++, 0, timg + frameInfo[3]);
    } else if (img->unk2 & 4) {
        gDPSetTextureLUT((*gfx)++, G_TT_RGBA16);
        gDPLoadTLUT_pal256((*gfx)++, timg + frameInfo[3]);
    }
    if (!(*width & 7)) {
        for (masks = 0, n = *width - 1; n != 0; n >>= 1) {
            masks++;
        }
    }
    if (!(*height & 7)) {
        for (maskt = 0, n = *height - 1; n != 0; n >>= 1) {
            maskt++;
        }
    }
    if (img->unk2 & 0x800) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_RGBA, G_IM_SIZ_32b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x400) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_RGBA, G_IM_SIZ_16b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x200) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_IA, G_IM_SIZ_16b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 4) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_CI, G_IM_SIZ_8b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x100) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_IA, G_IM_SIZ_8b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x40) {
        gDPLoadMultiBlock((*gfx)++, timg, tmem, rtile, G_IM_FMT_I, G_IM_SIZ_8b, *width, *height, 0,
                          cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 1) {
        gDPLoadMultiBlock_4b((*gfx)++, timg, tmem, rtile, G_IM_FMT_RGBA, *width, *height, 0,
                             cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x80) {
        gDPLoadMultiBlock_4b((*gfx)++, timg, tmem, rtile, G_IM_FMT_IA, *width, *height, 0,
                             cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    } else if (img->unk2 & 0x20) {
        gDPLoadMultiBlock_4b((*gfx)++, timg, tmem, rtile, G_IM_FMT_I, *width, *height, 0,
                             cms, cmt, masks, maskt, G_TX_NOLOD, G_TX_NOLOD);
    }
}
#endif

s32 func_800B0CFC(ImageStruct *arg0) {
    s32 n;
    if (arg0 == NULL) {
        return 1;
    }
    n = (arg0->unkE < arg0->unkC) ? arg0->unkC : arg0->unkE;
    return (n <= 0) ? 1 : n;
}
