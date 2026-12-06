#include "common.h"
#include "core2/1ECA640.h"
#include "core2/1ECB9F0.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 pad6[0x1];
    u8 unk7;
    u8 pad8[0x2];
    u8 unkA;
    u8 unkB;
    s16 unkC[3];
    s16 unk12[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x34 - 0x30];
    s16 unk34[3];
    s16 unk3A[3];
    s16 unk40[3];
    s16 unk46[3];
    s16 unk4C[3];
    u8 unk52;
    u8 unk53;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60[3];
    f32 unk6C[3];
    f32 unk78;
    f32 unk7C;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    s16 unk84;
    s16 unk86;
    s32 unk88;
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    u8 padA6[0xA8 - 0xA6];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    s16 unkCE;
} unkStruct800BA198;

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32* unk10;
    u8 pad14[0x8];
    s32 unk1C;
    u8 pad20[0x10];
    s16 unk30;
    u8 pad32[0x7];
    u8 unk39_7 : 1;
    u8 unk39_0 : 7;
} unkStruct800BC5B0Elem;

extern Gfx D_8011A730[];

void func_800BBD60(unkStruct800BA198*, s32);
void func_800BBED8(unkStruct800BA198*, f32, f32*);
void func_800BBFDC(unkStruct800BA198*, s32);
void func_800BC358(unkStruct800BA198*, s32, s32);
void func_800BC474(Gfx** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_800BC5B0(Gfx**, s32, s32, s32, s32);
void func_800E7FCC(s32*);

void *asset_load(s32 a0);
void* func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, s32 arg4);
void func_800DF5D8(u32, u32, u32, s32);
void func_800DF830(s32);

void func_800BBD60(unkStruct800BA198* arg0, s32 arg1) {
    void *loaded;
    f32 pos[3];
    unkStruct800BC5B0Elem *p;

    loaded = asset_load(arg0->unk2);
    for (p = (unkStruct800BC5B0Elem *)arg0->unk8C; p < (unkStruct800BC5B0Elem *)arg0->unk90; p++) {
        pos[0] = arg0->unkC[0] + p->unk6;
        pos[1] = arg0->unkC[1] + p->unk8;
        pos[2] = arg0->unkC[2] + p->unkA;
        func_800DF5D8(arg0->unk80, arg0->unk81, arg0->unk82, (f32)arg0->unk83 * p->unkC);
        func_800DF830(arg0->unk53);
        p->unk39_7 |= func_800DE448(pos, (f32 *)&p->unk10, p->unk30 * 0.00390625f, NULL, (s32)loaded) ? 1 : 0;
    }
}

void func_800BBED8(unkStruct800BA198* arg0, f32 arg1, f32* arg2) {
    f32 temp_f20;
    s32 i;

    temp_f20 = arg0->unk5C * 0.5f;
    for (i = 0; i < 3; i++) {
        if (arg0->unk6C[i] != 0.0f) {
            arg2[i] *= ml_map_f(mlAbsF(ml_remainder_f(arg0->unk60[i] + arg1, arg0->unk5C) - temp_f20), 0.0f, temp_f20, 1.0f - arg0->unk6C[i], arg0->unk6C[i] + 1.0f);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95650/func_800BBFDC.s")
#else
// NONMATCHING: stack offsets of the local vec3 arrays differ by 8
typedef struct {
    u8 pad0[0x6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    u8 pad10[0x8];
    f32 unk18;
    f32 unk1C;
    u8 pad20[0xC];
    s16 unk2C;
    u8 pad2E[0x2];
    s16 unk30;
    u8 pad32[0x7];
    u8 unk39_7 : 1;
    u8 unk39_0 : 7;
} unkStruct800BBFDCElem;

void func_800E2440(s32, s32, s32);
void func_800E24B4(s32);
void func_800E24D8(s32);
void func_800E24F8(s32, s32, s32);
void func_800E2530(f32);
void func_800E2588(u32);
void func_800E2594(u32, void*);
s32 func_800E2720(void*, s32, s32, void*, void*, s32);
s32 func_800E28A4(void*, s32, s32, void*, void*, void*, s32);
void func_800E2A14(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void func_800BBFDC(unkStruct800BA198* arg0, s32 arg1) {
    void *loaded;
    s32 flag;
    unkStruct800BBFDCElem *p;
    f32 pos[3];
    f32 sp6C[3];
    f32 sc[3];

    loaded = asset_load(arg0->unk2);
    flag = (arg0->unk0 & 0x800) ? 1 : 0;
    if (!(arg0->unk0 & 0x20) && !(arg0->unk80 == 0xFF && arg0->unk81 == 0xFF && arg0->unk82 == 0xFF && arg0->unk83 == 0xFF)) {
        func_800E2588(arg0->unk53);
        func_800E24F8(arg0->unk80, arg0->unk81, arg0->unk82);
        func_800E2440(arg0->unk80 < 8 ? 0 : arg0->unk80 - 8, arg0->unk81 < 8 ? 0 : arg0->unk81 - 8, arg0->unk82 < 8 ? 0 : arg0->unk82 - 8);
        func_800E24B4(0);
    } else {
        func_800E2588(arg0->unk53 ? 2 : 0);
    }
    func_800E24D8((arg0->unk0 & 0x200) ? 1 : 0);
    func_800E2594(arg1, loaded);
    if (arg0->unk0 & 1) {
        ml_vec3f_assign_value(sp6C, 90.0f, 0.0f, 0.0f);
    }
    for (p = (unkStruct800BBFDCElem *)arg0->unk8C; (u32)p < (u32)arg0->unk90; p++) {
        pos[0] = arg0->unkC[0] + p->unk6;
        pos[1] = arg0->unkC[1] + p->unk8;
        pos[2] = arg0->unkC[2] + p->unkA;
        sc[2] = sc[1] = sc[0] = p->unk30 * 0.00390625f;
        if (arg0->unk5C != 0.0f) {
            func_800BBED8(arg0, p->unk1C, sc);
        }
        if (arg0->unk0 & 1) {
            p->unk39_7 |= func_800E28A4((void*)arg1, p->unk2C >> 8, flag, pos, sp6C, sc, (s32)((f32)(u32)arg0->unk83 * p->unkC));
        } else {
            func_800E2530(p->unk18);
            p->unk39_7 |= func_800E2720((void*)arg1, p->unk2C >> 8, flag, pos, sc, (s32)((f32)(u32)arg0->unk83 * p->unkC));
        }
    }
    func_800E2A14(arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95650/func_800BC358.s")
#else
// NONMATCHING: bnel operands emitted as (a2,t7), original has (t7,a2)
void func_800BC358(unkStruct800BA198* arg0, s32 arg1, s32 arg2) {
    if (arg2 != ((u16)arg0->unk0 & 4)) {
        return;
    }
    switch (arg0->unkA) {
    case 0:
        func_800BBD60(arg0, arg1);
        break;
    case 7:
        func_800BBFDC(arg0, arg1);
        break;
    }
}
#endif

void func_800BC3B8(unkStruct800BA198* arg0, s32 arg1) {
    func_800BC358(arg0, arg1, 4);
    func_800BC358(arg0, arg1, 0);
}

void* func_800BC3F0(void* arg0) 
{
    return defrag(arg0);
}

void func_800BC410(Gfx** arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp28[4];

    func_800E7FCC(sp28);
    func_800BC474(arg0, sp28[0], sp28[1], sp28[2], sp28[3], arg1, arg2, arg3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E95650/func_800BC474.s")
#else
// NONMATCHING: colour temp goes to t0 instead of t1 (or/ori), all else identical
void func_800BC474(Gfx** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u32 color;

    gSPDisplayList((*arg0)++, OS_K0_TO_PHYSICAL(D_8011A730));
    color = GPACK_RGBA5551(arg5, arg6, arg7, 1);
    gDPSetFillColor((*arg0)++, (color << 16) | color);
    gDPScisFillRectangle((*arg0)++, arg1, arg2, arg1 + arg3 - 1, arg2 + arg4 - 1);
}
#endif

void func_800BC580(Gfx** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_800BC474(arg0, arg1, arg2, arg3, arg4, 0, 0, 0);
}

void func_800BC5B0(Gfx** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    gSPDisplayList((*arg0)++, OS_K0_TO_PHYSICAL(D_8011A730));
    gDPSetFillColor((*arg0)++, 0xFFFCFFFC);
    gDPScisFillRectangle((*arg0)++, arg1, arg2, arg1 + arg3 - 1, arg2 + arg4 - 1);
}
