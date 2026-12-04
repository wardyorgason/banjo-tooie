#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ f32 unk2C;
} IdWave;

void idwave_entrypoint_0(s32, Vtx *, Vtx *, s32, IdWave *);
void idwave_entrypoint_2(IdWave *, s32, s32, s32);
void idwave_entrypoint_3(IdWave *, s32, s32);
void _glid_entrypoint_0(s32, s32, void *, IdWave *);
void _glidmake_entrypoint_2(s32, s32, s16 *, s16 *);
void _idwave_entrypoint_0();
f32 time_getDelta(void);
f32 func_800136D0(f32);
f32 func_800138BC(f32);
f32 func_800138D0(f32);
f32 func_8001395C(f32);
f32 func_80013970(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wave/idwave_entrypoint_0.s")
#else
// NONMATCHING: registers/stack slots/call order only (arg4 not kept in s3, extra spill, 138BC before 1395C)
void idwave_entrypoint_0(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, IdWave *arg4)
{
    Vtx *end;
    f32 c4;
    f32 c8;
    f32 c10;
    f32 c14;
    f32 c1C;
    f32 c20;
    f32 c24;
    s16 tx;
    s16 ty;
    f32 w0;
    f32 w1;
    f32 w;
    s32 alpha;

    end = arg1 + arg3;
    c4 = arg4->unk4;
    c8 = arg4->unk8;
    c10 = arg4->unk10;
    c14 = arg4->unk14;
    c1C = arg4->unkC;
    c20 = arg4->unk20;
    c24 = arg4->unk24;
    tx = arg4->unk28;
    ty = arg4->unk2A;
    for (; arg1 < end; arg1++, arg2++) {
        w0 = func_800136D0(((f32)arg2->v.ob[0] - c10) * 200.0f + c4);
        w1 = func_800136D0(((f32)arg2->v.ob[2] - c14) * 200.0f + c8);
        w = (func_800138BC(w1) + func_8001395C(w0)) * c20;
        arg2->v.ob[1] = c1C + w;
        alpha = (s32)(w / c24 * 50.0f + 205.0f);
        arg2->v.cn[0] = arg1->v.cn[0] * alpha / 255;
        arg2->v.cn[1] = arg1->v.cn[1] * alpha / 255;
        arg2->v.cn[2] = arg1->v.cn[2] * alpha / 255;
        arg2->v.tc[0] = arg1->v.tc[0] + tx;
        arg2->v.tc[1] = arg1->v.tc[1] + ty;
    }
}
#endif

void idwave_entrypoint_1(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wave/idwave_entrypoint_2.s")
#else
// NONMATCHING: registers/scheduling only; 0.1f is .rodata (earlier float user in this file is a pragma)
void idwave_entrypoint_2(IdWave *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s16 max[3];
    s16 min[3];

    _glidmake_entrypoint_2(arg2, arg3, max, min);
    arg0->unk0 = 1.0f;
    arg0->unk4 = 0.0f;
    arg0->unk8 = 0.0f;
    arg0->unkC = (min[1] - max[1]) * 0.5f + max[1];
    arg0->unk10 = max[0];
    arg0->unk14 = max[2];
    arg0->unk28 = 0;
    arg0->unk2A = 0;
    arg0->unk2C = 0.0f;
    arg0->unk20 = (min[1] - max[1]) * 0.25f;
    arg0->unk24 = arg0->unk20 * 2.0f;
    if (arg1 >= 0 && arg1 < 11) {
        arg0->unk0 = arg1 * 0.1f;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wave/idwave_entrypoint_3.s")
#else
// NONMATCHING: registers/stack slots/scheduling only; float constants are .rodata (earlier float user in this file is a pragma)
void idwave_entrypoint_3(IdWave *arg0, s32 arg1, s32 arg2)
{
    f32 delta;
    f32 sp20;
    f32 sp24;
    f32 sp28;

    delta = time_getDelta();
    arg0->unk2C = arg0->unk2C + delta;
    arg0->unk4 = arg0->unk4 + delta * arg0->unk0 * 3.0f;
    arg0->unk8 = arg0->unk8 + delta * (arg0->unk0 + 0.01f) * 3.0f;

    sp20 = func_800138D0(arg0->unk2C * 0.2f * 180.0f);
    sp24 = (func_80013970(arg0->unk2C * 0.08f * 180.0f) * 100.0f + sp20 * 150.0f) * 0.8f;

    sp20 = func_80013970(arg0->unk2C * 0.5f * 180.0f);
    sp28 = (func_800138D0(arg0->unk2C * 0.22f * 180.0f) * 100.0f + sp20 * 50.0f) * 0.8f;

    if (sp24 >= 0.0f) {
        arg0->unk28 = sp24 + 0.5f;
    } else {
        arg0->unk28 = sp24 - 0.5f;
    }
    if (sp28 >= 0.0f) {
        arg0->unk2A = sp28 + 0.5f;
    } else {
        arg0->unk2A = sp28 - 0.5f;
    }

    _glid_entrypoint_0(arg1, arg2, _idwave_entrypoint_0, arg0);
}
#endif
