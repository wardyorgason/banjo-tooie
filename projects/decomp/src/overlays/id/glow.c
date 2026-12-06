#include "common.h"
#include "gl/id.h"

typedef struct {
    f32 unk0;
    f32 unk4;
} IdGlow;

f32 time_getDelta(void);
void _idglow_entrypoint_0();

void idglow_entrypoint_0(s32 arg0, Vtx *src, Vtx *dst, s32 count, IdGlow *arg4)
{
    Vtx *end;
    f32 alpha;

    alpha = arg4->unk0;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] * alpha;
        dst->v.cn[1] = src->v.cn[1] * alpha;
        dst->v.cn[2] = src->v.cn[2] * alpha;
    }
}

void idglow_entrypoint_1(s32 arg0)
{
}
void idglow_entrypoint_2(IdGlow *arg0, s32 arg1, f32 arg2, f32 arg3)
{
    arg0->unk0 = 0.5f;
    arg0->unk4 = (arg1 + 1.0f) * 0.01f;
}

void idglow_entrypoint_3(IdGlow *arg0, s32 arg1, s32 arg2)
{
    f32 dt;

    dt = time_getDelta();
    arg0->unk0 += arg0->unk4 * dt;
    if (1.0f <= arg0->unk0) {
        arg0->unk0 = 1.0f;
        arg0->unk4 = -arg0->unk4;
    } else if (arg0->unk0 < 0.3f) {
        arg0->unk0 = 0.3f;
        arg0->unk4 = -arg0->unk4;
    }
    _glid_entrypoint_0(arg1, arg2, _idglow_entrypoint_0, (Unk80132ED0 *)arg0);
}
