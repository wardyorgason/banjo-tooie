#include "common.h"

s32 _gcmapsects_entrypoint_10(s32);
void _gcmapsects_entrypoint_0(s32, s32, s32, s32, s32, f32);
void _gcmapsects_entrypoint_3(s16, s16);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_entrypoint_12(void*);
void _gcmapsects_entrypoint_14(s32);
void func_800E39A8(s32, s32);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
s32 func_800E3E8C(s32, f32);
void gcmapsects_lagoonbot_entrypoint_1(Actor *);
extern u8 _gcmapsects_lagoonbot_entrypoint_1[];

extern s32 D_80800230_gcmapsects_lagoonbot;
extern s32 D_8080023C_gcmapsects_lagoonbot;
extern s32 D_80800248_gcmapsects_lagoonbot;
extern s32 D_808002F8_gcmapsects_lagoonbot;
extern s32 D_808002E0_gcmapsects_lagoonbot;
extern s32 D_808002EC_gcmapsects_lagoonbot;
extern s32 D_808002F4_gcmapsects_lagoonbot;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
} LagoonBotSect;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoonbot/gcmapsects_lagoonbot_entrypoint_0.s")
#else
// NONMATCHING: q and a get s2/s3 swapped; store/sw scheduling differs (same operations).
// The callback passed to _gcmapsects_entrypoint_12 is the core2 stub _gcmapsects_lagoonbot_entrypoint_1.
void gcmapsects_lagoonbot_entrypoint_0(void)
{
    LagoonBotSect* p;
    LagoonBotSect* q;
    s32* a;
    s32* b;
    s32 i;

    _gcmapsects_entrypoint_10(4);
    p = (LagoonBotSect*)&D_80800230_gcmapsects_lagoonbot;
    q = (LagoonBotSect*)&D_8080023C_gcmapsects_lagoonbot;
    a = &D_80800248_gcmapsects_lagoonbot;
    b = &D_808002F8_gcmapsects_lagoonbot;
    do {
        _gcmapsects_entrypoint_0(p->unk26, p->unk28, (s32)p, (s32)q, (s32)a, (f32)p->unk24);
        a += 11;
        p = (LagoonBotSect*)((u8*)p + 0x2C);
        q = (LagoonBotSect*)((u8*)q + 0x2C);
    } while (a < b);
    p = (LagoonBotSect*)&D_808002E0_gcmapsects_lagoonbot;
    for (i = 0; i < 3; i++) {
        _gcmapsects_entrypoint_3(*(s16*)((u8*)p + 0), *(s16*)((u8*)p + 2));
        p = (LagoonBotSect*)((u8*)p + 4);
    }
    a = &D_808002EC_gcmapsects_lagoonbot;
    b = &D_808002F4_gcmapsects_lagoonbot;
    do {
        _gcmapsects_entrypoint_1(*(s16*)a, 0);
        _gcmapsects_entrypoint_2(*(s16*)a, 0);
        a = (s32*)((u8*)a + 2);
    } while (a != b);
    _gcmapsects_entrypoint_12(_gcmapsects_lagoonbot_entrypoint_1);
    _gcmapsects_entrypoint_14(2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoonbot/gcmapsects_lagoonbot_entrypoint_1.s")
#else
// NONMATCHING: second if re-reads the byte in the original (andi v0,zero,0xff); ours reuses the local (move v1,zero); 8000.0f in .rodata
void gcmapsects_lagoonbot_entrypoint_1(Actor* arg0)
{
    f32 sp2C[3];
    f32 sp20[3];
    u8 flag;

    func_800E39A8(sp2C, sp20);
    sp20[0] = ml_absNormalizeAngle_f(sp20[0]);
    sp20[1] = ml_normalizeAngle_f(sp20[1]);
    flag = *(u8*)((u8*)arg0 + 0x7E);
    if (flag != 0) {
        if ((sp2C[1] < 8000.0f && sp20[0] < -20.0f) || (sp2C[1] < 6000.0f && sp20[0] < 0.0f)) {
            flag = 0;
            *(u8*)((u8*)arg0 + 0x7E) = 0;
        }
    }
    if (flag != 0) {
        if (sp2C[1] < 4000.0f && 0.0f <= sp20[0]) {
            *(u8*)((u8*)arg0 + 0x7E) = func_800E3E8C((s32)&D_808002F4_gcmapsects_lagoonbot, 982.0f);
        }
    }
}
#endif
