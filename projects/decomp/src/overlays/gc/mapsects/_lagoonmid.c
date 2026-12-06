#include "common.h"

s32 _gcmapsects_entrypoint_10(s32);
void _gcmapsects_entrypoint_0(s32, s32, s32, s32, s32, f32);
void _gcmapsects_entrypoint_3(s16, s16);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_entrypoint_12(void*);
void _gcmapsects_entrypoint_14(s32);

extern s32 D_80800230_gcmapsects_lagoonmid;
extern s32 D_8080023C_gcmapsects_lagoonmid;
extern s32 D_80800248_gcmapsects_lagoonmid;
extern s32 D_808002F8_gcmapsects_lagoonmid;
extern s32 D_808002E0_gcmapsects_lagoonmid;
extern s32 D_808002EC_gcmapsects_lagoonmid;

typedef struct {
    u8 pad0[0x7E];
    /* 0x7E */ u8 unk7E;
} LagoonMidActor;

extern s16 D_808002F4_gcmapsects_lagoonmid[];
extern u8 _gcmapsects_lagoonmid_entrypoint_1[];

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
} LagoonMidSect;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoonmid/gcmapsects_lagoonmid_entrypoint_0.s")
#else
// NONMATCHING: s2/s3 swapped for the D_808002F8 vs D_8080023C pointers, load scheduling;
// the 3-iteration loop uses li 3 + bne where the original has move 0 + sltiu 3
void gcmapsects_lagoonmid_entrypoint_0(void)
{
    LagoonMidSect* p;
    LagoonMidSect* q;
    s32* a;
    s32* b;
    u32 i;

    _gcmapsects_entrypoint_10(4);
    p = (LagoonMidSect*)&D_80800230_gcmapsects_lagoonmid;
    q = (LagoonMidSect*)&D_8080023C_gcmapsects_lagoonmid;
    a = &D_80800248_gcmapsects_lagoonmid;
    b = &D_808002F8_gcmapsects_lagoonmid;
    do {
        _gcmapsects_entrypoint_0(p->unk26, p->unk28, (s32)p, (s32)q, (s32)a, (f32)p->unk24);
        a += 11;
        p = (LagoonMidSect*)((u8*)p + 0x2C);
        q = (LagoonMidSect*)((u8*)q + 0x2C);
    } while (a < b);
    p = (LagoonMidSect*)&D_808002E0_gcmapsects_lagoonmid;
    for (i = 0; i < 3; i++) {
        _gcmapsects_entrypoint_3(*(s16*)((u8*)p + 0), *(s16*)((u8*)p + 2));
        p = (LagoonMidSect*)((u8*)p + 4);
    }
    a = &D_808002EC_gcmapsects_lagoonmid;
    b = &D_808002F4_gcmapsects_lagoonmid;
    do {
        _gcmapsects_entrypoint_1(*(s16*)a, 0);
        _gcmapsects_entrypoint_2(*(s16*)a, 0);
        a = (s32*)((u8*)a + 2);
    } while (a != b);
    _gcmapsects_entrypoint_12(_gcmapsects_lagoonmid_entrypoint_1);
    _gcmapsects_entrypoint_14(2);
}
#endif

void func_800E39A8(f32 *, f32 *);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
s32 func_800E3E8C(void *, f32);

void gcmapsects_lagoonmid_entrypoint_1(LagoonMidActor *arg0) {
    f32 sp2C[3];
    f32 sp20[3];

    func_800E39A8(sp2C, sp20);
    sp20[0] = ml_absNormalizeAngle_f(sp20[0]);
    sp20[1] = ml_normalizeAngle_f(sp20[1]);
    if (arg0->unk7E != 0) {
        if ((sp2C[1] < 8000.0f && sp20[0] < -20.0f) ||
            (sp2C[1] < 6000.0f && sp20[0] < 0.0f)) {
            arg0->unk7E = 0;
        }
    }
    if (arg0->unk7E != 0) {
        if (sp2C[1] < 4000.0f && 0.0f <= sp20[0]) {
            arg0->unk7E = func_800E3E8C(&D_808002F4_gcmapsects_lagoonmid, 982.0f);
        }
    }
}