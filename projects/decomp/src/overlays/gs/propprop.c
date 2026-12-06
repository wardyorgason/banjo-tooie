#include "common.h"

s32 _gsproplookup_entrypoint_0(Prop *);
s32 _gsproplookup_entrypoint_1(Prop *);
s32 func_800BFC34(s32);
s32 func_800BFC94(s32);
s32 func_800B0CFC(s32);
s32 func_800B2840(void *);
f32 func_800B2354(s32);

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ s16 pos[3];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u32 unkC;
} PropPos;

void gspropprop_entrypoint_0(PropPos *arg0, s32 *arg1) {
    arg1[0] = arg0->pos[0];
    arg1[1] = arg0->pos[1];
    arg1[2] = arg0->pos[2];
}

f32 func_8080001C_gspropprop(PropPos *arg0) {
    return func_800B0CFC(func_800BFC94(_gsproplookup_entrypoint_1(arg0)));
}

f32 func_80800050_gspropprop(PropPos *arg0) {
    return func_800B2354(func_800B2840((void *)func_800BFC34(_gsproplookup_entrypoint_0(arg0))));
}

typedef struct {
    u8 pad[8];
    u32 unk8;
} PropFlags;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_1.s")
#else
// NONMATCHING: temporary registers one lower (t7 for t8) and the 0.01f constants land in .rodata instead of R_808006A0/4
f32 gspropprop_entrypoint_1(PropPos *arg0) {
    if ((s32)((PropFlags *)arg0)->unk8 << 30 < 0) {
        return func_80800050_gspropprop(arg0) * 0.5f * (f32)(u32)arg0->unkA * 0.01f;
    }
    return func_8080001C_gspropprop(arg0) * 0.5f * (f32)(u32)((arg0->unk0 << 22) >> 24) * 0.01f;
}
#endif

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s8 pad2[0xE];
    /* 0x10 */ u32 unk10;
} PropImg;

typedef struct {
    /* 0x00 */ u16 pad0[5];
    /* 0x0A */ u16 unkA_11 : 5;
    /* 0x0A */ u16 unkA_6 : 5;
    /* 0x0A */ u16 unkA_0 : 6;
} PropBitsA16;

typedef struct {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ u8 unk3_2 : 6;
    /* 0x03 */ u8 unk3_1 : 1;
    /* 0x03 */ u8 unk3_0 : 1;
    /* 0x04 */ u8 pad4[6];
    /* 0x0A */ u8 unkA_3 : 5;
    /* 0x0A */ u8 unkA_0 : 3;
    /* 0x0B */ u8 unkB_6 : 2;
    /* 0x0B */ u8 unkB_5 : 1;
    /* 0x0B */ u8 unkB_0 : 5;
} PropBits8;

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ u16 pad4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u32 unk8;
} PropWord;

PropImg *func_800EC3E8(void *);
s32 func_8001211C(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_2.s")
#else
// NONMATCHING: frame 112 vs 80 and different register allocation / scheduling; same calls (800EC3E8, lookup_1, 800BFC94, 8001211C) and same stores
void gspropprop_entrypoint_2(Prop *arg0) {
    u32 B;
    u32 A;
    u32 C;
    u32 D;
    s32 t4;
    s32 a0v;
    s32 a1v;
    s32 tmp;
    s32 t3;
    s32 t2;
    s32 t5;
    s32 a3;
    s32 d;
    s32 v;
    PropImg *img;
    u32 v1;

    if (((u16 *)arg0)[5] & 1) {
        img = func_800EC3E8(((PropWord *)arg0)->unk0);
    } else {
        img = (PropImg *)func_800BFC94(_gsproplookup_entrypoint_1(arg0));
    }
    if (img == NULL) {
        return;
    }
    v1 = img->unk10;
    A = (v1 << 4) >> 29;
    B = v1 >> 28;
    if (A == 0) {
        return;
    }
    C = (v1 << 7) >> 30;
    D = (v1 << 9) >> 30;
    t3 = (A == 1);
    t4 = img->unk0;
    a0v = t3;
    if (t3 == 0) {
        a0v = (A == 2);
    }
    if (A == 3) {
        a1v = t4;
    } else {
        a1v = (t4 - a0v) * 2;
    }
    tmp = (s32)(((PropBitsA16 *)arg0)->unkA_6 * a1v) / 32;
    v = (((s32)func_8001211C() % (s32)(a1v * B)) / (s32)B + tmp) % a1v;
    if (C == 1) {
        a3 = 0;
        if (((PropBitsA16 *)arg0)->unkA_6 & 2) {
            a3 = 1;
        }
    } else if (C == 2) {
        a3 = 1;
    } else if (C == 3) {
        a3 = ((u32)((u16 *)arg0)[1] << 30) >> 31;
    } else {
        a3 = 0;
    }
    t5 = 0;
    if (A == 1) {
        t2 = (v >= t4);
    } else if (A == 4) {
        t5 = (v >= t4);
        t2 = (v >= t4);
    } else {
        if (A == 2) {
            t5 = (v >= t4);
        }
        if (D == 1) {
            if (((PropBitsA16 *)arg0)->unkA_6 & 1) {
                t2 = 1;
            } else {
                t2 = 0;
            }
        } else if (D == 2) {
            t2 = 1;
        } else if (((u16 *)arg0)[5] & 1) {
            t2 = (((PropWord *)arg0)->unk8 << 26) >> 31;
        } else {
            t2 = ((u32)((u16 *)arg0)[1] << 30) >> 31;
        }
    }
    if ((t2 ^ a3 ^ t5) != 0) {
        v = a1v - v;
    }
    d = -a3;
    if (a0v != 0) {
        d = a3;
    }
    v = v + d;
    if (v < 0) {
        v = v + t4;
    } else {
        v = v % t4;
    }
    ((PropBits8 *)arg0)->unkA_3 = v;
    if (((u16 *)arg0)[5] & 1) {
        ((PropBits8 *)arg0)->unkB_5 = t2;
    } else {
        ((PropBits8 *)arg0)->unk3_1 = t2;
    }
}
#endif

void func_800BFAD0(s32, f32 *, f32 *, f32, s32);
void func_800BFB58(s32, f32 *, f32, s32, s32, s32, s32, s32, s32);
void ml_vec3s_to_vec3f(f32 *, s16 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_3.s")
#else
// NONMATCHING: temporaries one register lower, lookup call ordered before the sp48 stores, and the 0.01f constants land in .rodata instead of R_808006A8/AC
void gspropprop_entrypoint_3(PropPos *arg0, GraphicsBuffers *arg1) {
    f32 sp54[3];
    f32 sp48[3];
    s32 v;
    s32 x;

    ml_vec3s_to_vec3f(sp54, arg0->pos);
    if ((s32)((PropFlags *)arg0)->unk8 << 30 < 0) {
        sp48[0] = 0.0f;
        sp48[1] = (f32)(u32)((u8 *)arg0)[2] * 2.0f;
        sp48[2] = (f32)(u32)((u8 *)arg0)[3] * 2.0f;
        func_800BFAD0((s32)arg1, sp54, sp48, (f32)(u32)((u8 *)arg0)[0xA] * 0.01f,
                      _gsproplookup_entrypoint_0(arg0));
    } else {
        x = _gsproplookup_entrypoint_1(arg0);
        v = arg0->unk0;
        func_800BFB58((s32)arg1, sp54, (f32)(u32)(((u32)v << 22) >> 24) * 0.01f,
                      x, (u32)*(u16 *)((u8 *)arg0) & 7,
                      ((u32)*(u16 *)((u8 *)arg0 + 2)) >> 13,
                      ((u32)v << 19) >> 29, ((u32)v << 30) >> 31,
                      ((u32)*(u16 *)((u8 *)arg0 + 0xA)) >> 11);
    }
}
#endif
