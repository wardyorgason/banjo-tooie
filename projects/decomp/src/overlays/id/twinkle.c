#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    s8 unkF;
} TwinkleElem;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u32 unk14;
    s16 unk18;
    s16 unk1A;
    f32 unk1C;
    f32 unk20;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[2];
    TwinkleElem *unk2C;
} Twinkle;

void _idtwinkle_entrypoint_0();
void _idtwinkle_entrypoint_1(s16 *, s16 *, s32, Twinkle *);
void _idtwinkle_entrypoint_2(s32, s32, s32, s32, s32);
void _idtwinkle_entrypoint_6(s32, s32 *, s32 *);
void _glid_entrypoint_0(s32, s32, void *, Twinkle *);
void _glid_entrypoint_2(s32, s32, void *, Twinkle *);
void _glidmake_entrypoint_2(s32, s32, s16 *, s16 *);
s16 _glidmake_entrypoint_3(s32, s32);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);
f32 time_getDelta(void);
f32 sqrtf(f32);
void *heap_alloc(s32);
void heap_free(void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_0.s")
#else
// NONMATCHING: register numbers only (squared d[] loads in v1/a0/a2 instead of t9/t1/t4, later temps shifted)
void idtwinkle_entrypoint_0(s32 arg0, s16 *arg1, s32 arg2, Twinkle *arg3)
{
    s32 i;
    s32 sum;
    s32 d[3];

    for (i = 0; i < 3; i++) {
        d[i] = arg1[i] - ((s16 *)arg3)[i + 7];
    }

    sum = (u32)d[0] * (u32)d[0] + (u32)d[1] * (u32)d[1] + (u32)d[2] * (u32)d[2];
    if ((s32)arg3->unk14 >= sum) {
        for (i = 0; i < arg3->unk28; i++) {
            if (arg3->unk2C[i].unk8 == arg1[0] && arg3->unk2C[i].unkA == arg1[1] &&
                arg3->unk2C[i].unkC == arg1[2]) {
                break;
            }
        }
        if (i == arg3->unk28 && arg3->unk28 < 10) {
            arg3->unk2C[arg3->unk28].unk8 = arg1[0];
            arg3->unk2C[arg3->unk28].unkA = arg1[1];
            arg3->unk2C[arg3->unk28].unkC = arg1[2];
            arg3->unk28 = arg3->unk28 + 1;
        }
    }
}
#endif

void idtwinkle_entrypoint_1(s32 arg0, s16 *arg1, s32 arg2, Twinkle *arg3)
{
    if (arg3->unk24 == arg3->unk26) {
        arg3->unkE = arg1[0];
        arg3->unk10 = arg1[1];
        arg3->unk12 = arg1[2];
    }
    arg3->unk24 = arg3->unk24 + 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_2.s")
#else
// NONMATCHING: register numbers only (2nd/3rd colour byte in a2, original a3/t0; untried: three separate u8 locals)
void idtwinkle_entrypoint_2(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, Twinkle *arg4)
{
    Vtx *end;
    f32 t;
    s32 i;
    u8 a;

    end = arg1 + arg3;
    for (; arg1 < end; arg1++, arg2++) {
        for (i = 0; i < arg4->unk28; i++) {
            if (arg1->v.ob[0] == arg4->unk2C[i].unk8 && arg1->v.ob[1] == arg4->unk2C[i].unkA &&
                arg1->v.ob[2] == arg4->unk2C[i].unkC) {
                break;
            }
        }
        if (i != arg4->unk28) {
            t = arg4->unk2C[i].unk0;
            a = arg1->v.cn[0];
            arg2->v.cn[0] = (0xFF - a) * t + a;
            a = arg1->v.cn[1];
            arg2->v.cn[1] = (0xFF - a) * t + a;
            a = arg1->v.cn[2];
            arg2->v.cn[2] = (0xFF - a) * t + a;
        }
    }
}
#endif

void func_80800478_idtwinkle(Twinkle *arg0, s32 arg1, s32 arg2)
{
    s32 i;
    s32 r;

    r = rand2_iBounded(0, arg0->unkC);
    arg0->unk26 = r;
    arg0->unk24 = 0;
    _glid_entrypoint_2(arg1, arg2, _idtwinkle_entrypoint_1, arg0);
    r = rand2_iBounded(arg0->unk18, arg0->unk1A);
    arg0->unk28 = 0;
    arg0->unk14 = (u32)r * (u32)r;
    _glid_entrypoint_2(arg1, arg2, _idtwinkle_entrypoint_0, arg0);
    for (i = 0; i < arg0->unk28; i++) {
        arg0->unk2C[i].unk0 = 0.0f;
        arg0->unk2C[i].unkF = 10;
        arg0->unk2C[i].unkE = 0;
        arg0->unk2C[i].unk4 = rand2_fBounded(0.0f, 1.0f);
    }
}

void idtwinkle_entrypoint_3(Twinkle *arg0)
{
    heap_free(arg0->unk2C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_4.s")
#else
// NONMATCHING: min/max array spill slots swapped and `sum` 4 bytes late; 0.1f still .rodata (earlier float user in this file is pragma)
void idtwinkle_entrypoint_4(Twinkle *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s16 max[3];
    s16 min[3];
    s16 d[3];
    s32 sum;
    s32 i;
    s32 v;

    sum = 0;
    _glidmake_entrypoint_2(arg2, arg3, max, min);
    arg0->unkC = _glidmake_entrypoint_3(arg2, arg3);
    for (i = 0; i < 3; i++) {
        d[i] = min[i] - max[i];
        v = d[i];
        sum += (u32)v * (u32)v;
    }
    v = (s32)sqrtf((f32)sum);
    arg0->unk1A = v * 0.25f;
    arg0->unk18 = arg0->unk1A * 0.5f;
    arg0->unk20 = (f32)arg1 * 0.1f + 1.0f;
    arg0->unk1C = rand2_fBounded(0.0f, arg0->unk20);
    arg0->unk2C = heap_alloc(0xA0);
    arg0->unk28 = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/twinkle/idtwinkle_entrypoint_5.s")
#else
// NONMATCHING: frame 0x28 vs 0x20 (one more spilled local), stack slots and float temp registers rotated
void idtwinkle_entrypoint_5(Twinkle *arg0, s32 arg1, s32 arg2)
{
    f32 delta;
    s32 live;
    s32 i;

    delta = time_getDelta();
    live = 0;
    if (0.0f < arg0->unk1C) {
        arg0->unk1C = arg0->unk1C - delta;
        if (arg0->unk1C <= 0.0f) {
            func_80800478_idtwinkle(arg0, arg1, arg2);
            return;
        }
    } else {
        for (i = 0; i < arg0->unk28; i++) {
            if (0.0f < arg0->unk2C[i].unk4) {
                arg0->unk2C[i].unk4 = arg0->unk2C[i].unk4 - delta;
            } else if (arg0->unk2C[i].unkE == 0) {
                arg0->unk2C[i].unk0 = arg0->unk2C[i].unk0 + (f32)arg0->unk2C[i].unkF * delta;
                if (1.0f <= arg0->unk2C[i].unk0) {
                    arg0->unk2C[i].unk0 = 1.0f;
                    arg0->unk2C[i].unkF = -arg0->unk2C[i].unkF;
                } else if (arg0->unk2C[i].unk0 < 0.0f) {
                    arg0->unk2C[i].unk0 = 0.0f;
                    arg0->unk2C[i].unkE = 1;
                }
            } else {
                live++;
            }
        }
        _glid_entrypoint_0(arg1, arg2, _idtwinkle_entrypoint_2, arg0);
        if (live == arg0->unk28) {
            arg0->unk1C = rand2_fBounded(0.0f, arg0->unk20);
        }
    }
}
#endif

void idtwinkle_entrypoint_6(Twinkle *arg0, TwinkleElem **arg1, TwinkleElem **arg2)
{
    *arg1 = arg0->unk2C;
    *arg2 = &arg0->unk2C[arg0->unk28];
}
