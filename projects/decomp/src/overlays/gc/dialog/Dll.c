#include "common.h"

void ml_vec3f_clear(f32 *);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ Vec3f vec;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} GcDialogElem;

typedef struct {
    /* 0x00 */ u8 unk6 : 2;
    /* 0x00 */ u8 unk4 : 2;
    /* 0x00 */ u8 unk0 : 4;
} GcDialogBits2x4;

typedef struct {
    /* 0x00 */ u8 unk7 : 1;
    /* 0x00 */ u8 unk6 : 1;
    /* 0x00 */ u8 unk5 : 1;
    /* 0x00 */ u8 unk4 : 1;
    /* 0x00 */ u8 unk3 : 1;
    /* 0x00 */ u8 unk0 : 3;
} GcDialogBits15E;

typedef struct {
    /* 0x00 */ u8 unk7 : 2;
    /* 0x00 */ u8 unk5 : 2;
    /* 0x00 */ u8 unk3 : 2;
    /* 0x00 */ u8 unk1 : 2;
} GcDialogBits15F;

typedef struct {
    /* 0x000 */ u8 pad0[0x100];
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 unk104[2];
    /* 0x10C */ s32 unk10C[2];
    /* 0x114 */ u8 unk114[2];
    /* 0x116 */ u8 unk116[2];
    /* 0x118 */ s16 unk118[2];
    /* 0x11C */ GcDialogBits2x4 unk11C[2];
    /* 0x11E */ u8 pad11E[2];
    /* 0x120 */ s32 unk120[2];
    /* 0x128 */ u8 pad128[0x30];
    /* 0x158 */ s8 unk158;
    /* 0x159 */ u8 unk159;
    /* 0x15A */ s16 unk15A;
    /* 0x15C */ u8 unk15C;
    /* 0x15D */ u8 unk15D;
    /* 0x15E */ GcDialogBits15E unk15E;
    /* 0x15F */ GcDialogBits15F unk15F;
    /* 0x160 */ u8 unk160;
    /* 0x161 */ u8 unk161;
    /* 0x162 */ s16 unk162;
    /* 0x164 */ s16 unk164;
    /* 0x166 */ u8 unk166;
    /* 0x167 */ u8 pad167;
    /* 0x168 */ s32 unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
    /* 0x17C */ s32 unk17C;
    /* 0x180 */ u8 unk180;
    /* 0x181 */ u8 pad181[3];
    /* 0x184 */ GcDialogElem unk184[4];
} GcDialogDll;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/Dll/gcdialogDll_entrypoint_0.s")
#else
// NONMATCHING: store scheduling relative to loads of the same word, bit 13 of 0x15C built as
// (w >> 13) & 1 instead of (w << 18) >> 31, sra vs srl on a zero-extended lhu, 0xFF reloaded as li 255;
// same stores, same offsets, same masks
void gcdialogDll_entrypoint_0(GcDialogDll *p) {
    s32 i;
    u32 w;

    p->unk100 = 0;
    for (i = 0; i < 2; i++) {
        p->unk104[i] = 0;
        p->unk114[i] = 0;
        p->unk120[i] = 0;
        p->unk116[i] = 0;
        p->unk118[i] = -1;
        p->unk10C[i] = 0;
        p->unk11C[i].unk6 = 0;
        p->unk11C[i].unk4 = 0;
    }
    for (i = 0; i < 4; i++) {
        p->unk184[i].unk0 = -1;
        p->unk184[i].unk2 = 0;
        p->unk184[i].unk10 = 0;
        p->unk184[i].unk14 = 0;
        p->unk184[i].unk18 = 0;
        p->unk184[i].unk1C = 0;
        p->unk184[i].unk20 = 0;
        p->unk184[i].unk24 = 0;
        ml_vec3f_clear(p->unk184[i].vec.f);
    }
    p->unk15C = 0;
    p->unk15E.unk5 = 0;
    p->unk15F.unk1 = 0;
    p->unk15A = (*(u32 *)&p->unk15C >> 13) & 1;
    w = *(u32 *)&p->unk15C;
    p->unk15F.unk3 = w & 3;
    p->unk15F.unk5 = w & 3;
    p->unk15F.unk7 = w & 3;
    p->unk15E.unk7 = 0;
    p->unk15D = *(u16 *)&p->unk15E >> 15;
    p->unk160 = -1;
    p->unk161 &= ~0xF;
    p->unk15E.unk6 = 1;
    p->unk161 = (*(u16 *)&p->unk160 << 4) | (p->unk161 & 0xF);
    p->unk162 = -1;
    p->unk164 = -1;
    p->unk168 = 0;
    p->unk170 = 0;
    p->unk174 = 0;
    p->unk178 = 0;
    p->unk166 = 0xC;
    p->unk159 = 0;
    p->unk158 = -1;
    p->unk15E.unk3 = 1;
    p->unk180 = 1;
}
#endif

