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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_2.s")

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
