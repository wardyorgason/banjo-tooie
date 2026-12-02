#include "common.h"

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 pad6;
    f32 unk8;
} IdScroll;

extern void _idscroll_entrypoint_0();
void _glid_entrypoint_0(s32, s32, void *, IdScroll *);
f32 time_getDelta(void);

void idscroll_entrypoint_0(s32 arg0, Vtx *src, Vtx *dst, s32 count, IdScroll *arg4) {
    Vtx *end;
    s16 off;

    off = arg4->unk4;
    for (end = src + count; src < end; src++, dst++) {
        arg0 = src->v.tc[1] + off - 0x2000;
        dst->v.tc[1] = arg0;
    }
}

void idscroll_entrypoint_1(s32 arg0) 
{
}
void idscroll_entrypoint_2(IdScroll *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk0 = 0.0f;
    arg0->unk8 = arg1;
}

void idscroll_entrypoint_3(IdScroll *arg0, s32 arg1, s32 arg2) {
    s32 v;

    arg0->unk0 += arg0->unk8 * 64.0f * time_getDelta();
    v = arg0->unk0;
    if (v > 0x2000) {
        arg0->unk0 -= 8192.0f;
        v = arg0->unk0;
    }
    arg0->unk4 = v;
    _glid_entrypoint_0(arg1, arg2, _idscroll_entrypoint_0, arg0);
}
