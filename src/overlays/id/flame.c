#include "common.h"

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

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} IdFlameVtx;

f32 time_getDelta(void);
f32 func_8001395C(f32);
void _glid_entrypoint_0(s32, s32, void *, Unk80132ED0 *);
void _idflame_entrypoint_0();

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_0.s")
#else
// NONMATCHING: $s4/$s5 roles swapped and one mul.s operand order only
void idflame_entrypoint_0(s32 arg0, IdFlameVtx *arg1, IdFlameVtx *arg2, s32 arg3, IdFlame *arg4)
{
    IdFlameVtx *end;
    s32 idx;
    s16 base;

    end = arg1 + arg3;
    base = arg4->unk8;
    for (; arg1 < end; arg1++, arg2++) {
        arg2->unkA = arg1->unkA + base;
        idx = func_80800000_idflame((u8 *)arg4, arg1->unk0);
        arg2->unk0 = (s16)(func_8001395C(arg4->unk3C[idx] * (arg4->unk1C[idx] - (f32)arg1->unk2)) * arg4->unk7C[idx] + (f32)arg1->unk0);
    }
}
#endif

typedef struct {
    s16 *unk0;
    s16 *unk4;
    s16 *unk8;
} IdFlameList;

extern IdFlameList B_80800560_idflame;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_1.s")
#else
// NONMATCHING: register allocation and scheduling in the shift loop only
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
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/flame/idflame_entrypoint_3.s")
#else
// NONMATCHING: frame 0xA0 vs 0xA8 and stack slots/registers/scheduling shifted; .rodata vs R_ float labels
s32 _glidmake_entrypoint_3(s32, s32);
void _glidmake_entrypoint_2(s32, s32, void *, void *);
void _glid_entrypoint_2(s32, s32, void *, IdFlame *);
void _idflame_entrypoint_1(void);
void *heap_alloc(s32);
void heap_free(void *);
f32 rand2_fBounded(f32, f32);

void idflame_entrypoint_3(IdFlame *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 count;
    s16 sp8C[4];
    s16 sp84[4];
    f32 thr;
    f32 w;
    f32 f14;
    s16 *ptr;
    s32 i;

    count = _glidmake_entrypoint_3(arg2, arg3);
    arg0->unk0 = 0;
    arg0->unk4 = (f32)arg1;
    _glidmake_entrypoint_2(arg2, arg3, sp8C, sp84);
    B_80800560_idflame.unk0 = heap_alloc(count * 2);
    B_80800560_idflame.unk4 = B_80800560_idflame.unk0;
    B_80800560_idflame.unk8 = B_80800560_idflame.unk0 + count;
    _glid_entrypoint_2(arg2, arg3, _idflame_entrypoint_1, arg0);
    thr = (f32)(sp84[0] - sp8C[0]) * 0.1099999994f;
    arg0->unkA = 0;
    for (ptr = B_80800560_idflame.unk0 + 1; ptr < B_80800560_idflame.unk4; ptr++) {
        if ((f32)(ptr[0] - ptr[-1]) <= thr) {
            continue;
        }
        if (arg0->unkA < 8) {
            arg0->unkC[arg0->unkA] = ptr[0];
            arg0->unkA++;
        }
    }
    heap_free(B_80800560_idflame.unk0);
    B_80800560_idflame.unk8 = 0;
    B_80800560_idflame.unk4 = 0;
    B_80800560_idflame.unk0 = 0;
    w = (f32)(sp84[0] - sp8C[0]) * 0.01250000019f;
    f14 = (f32)(sp84[1] - sp8C[1]);
    for (i = 0; i <= arg0->unkA; i++) {
        arg0->unk1C[i] = 0.0f;
        arg0->unk3C[i] = 6.2831855f / rand2_fBounded(f14 * 0.5f, f14);
        arg0->unk5C[i] = rand2_fBounded(((f32)arg1 * f14 * 0.03125f) * 0.5f, (f32)arg1 * f14 * 0.03125f);
        arg0->unk7C[i] = rand2_fBounded(w + w, w * 5.0f);
    }
}
#endif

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
