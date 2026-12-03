#include "common.h"

s32 func_80800000_idflame(u8 *arg0, s16 arg1)
{
    s32 i;

    for (i = 0; i < arg0[0xA]; i++) {
        if (arg1 < ((s16 *)(arg0 + 0xC))[i]) {
            break;
        }
    }
    return i;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_1.s")
#else
// NONMATCHING: register allocation and scheduling in the shift loop only
typedef struct {
    s16 *unk0;
    s16 *unk4;
} IdFlameList;

extern IdFlameList B_80800560_idflame;

void idflame_entrypoint_1(s32 arg0, s16 *arg1, s32 arg2, s32 arg3)
{
    s16 *end;
    s16 *ptr;
    s16 value;
    s16 *src;
    s16 *dst;

    end = B_80800560_idflame.unk4;
    ptr = B_80800560_idflame.unk0;
    value = *arg1;
    src = end - 1;
    for (; ptr < end; ptr++) {
        if (value < *ptr) {
            break;
        }
    }
    if (ptr == end) {
        *ptr = value;
        B_80800560_idflame.unk4++;
        return;
    }
    dst = end;
    while (ptr < dst) {
        *dst = *src;
        dst--;
        src--;
    }
    *ptr = value;
    B_80800560_idflame.unk4++;
}
#endif

void idflame_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_3.s")

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 padB;
    /* 0x0C */ s16 unkC[8];
    /* 0x1C */ f32 unk1C[8];
    /* 0x3C */ f32 unk3C[8];
    /* 0x5C */ f32 unk5C[8];
    /* 0x7C */ f32 unk7C[8];
} IdFlame;

f32 time_getDelta(void);
void _glid_entrypoint_0(s32, s32, void *, Unk80132ED0 *);
void _idflame_entrypoint_0();

void idflame_entrypoint_4(IdFlame *arg0, s32 arg1, s32 arg2)
{
    f32 dt;
    s32 i;
    s32 idx;

    dt = time_getDelta();
    arg0->unk0 += arg0->unk4 * 64.0f * dt;
    idx = (s32)arg0->unk0;
    if (idx >= 0x2001) {
        arg0->unk0 -= 8192.0f;
        idx = (s32)arg0->unk0;
    }
    arg0->unk8 = idx;
    for (i = 0; i <= arg0->unkA; i++) {
        arg0->unk1C[i] += arg0->unk5C[i] * dt;
    }
    _glid_entrypoint_0(arg1, arg2, _idflame_entrypoint_0, (Unk80132ED0 *)arg0);
}
