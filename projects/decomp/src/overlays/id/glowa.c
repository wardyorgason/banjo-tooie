#include "common.h"
#include "gl/id.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} IdGlowa;

f32 time_getDelta(void);
int ml_timer_update(f32 *timer, f32 delta);
void _idglowa_entrypoint_0();
void func_808000E8_idglowa(IdGlowa *arg0, s32 arg1);

void idglowa_entrypoint_0(s32 arg0, Vtx *src, Vtx *dst, s32 count, IdGlowa *arg4)
{
    Vtx *end;
    f32 alpha;

    alpha = arg4->unk4;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[3] = src->v.cn[3] * alpha;
    }
}

f32 idglowa_entrypoint_1(IdGlowa *arg0)
{
    return arg0->unk4;
}

void func_808000E8_idglowa(IdGlowa *arg0, s32 arg1)
{
    if (arg1 == 2) {
        arg0->unkC = 1.0f;
    }
    arg0->unk0 = arg1;
}

void idglowa_entrypoint_2(s32 arg0) 
{
}
void idglowa_entrypoint_3(IdGlowa *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    arg0->unk0 = 0;
    arg0->unk4 = 0.5f;
    arg0->unk8 = (arg1 + 1) * 0.01f;
    func_808000E8_idglowa(arg0, 1);
}

void idglowa_entrypoint_4(IdGlowa *arg0, s32 arg1, s32 arg2)
{
    f32 dt;

    dt = time_getDelta();
    if (arg0->unk0 == 1) {
        arg0->unk4 += arg0->unk8 * dt;
        if (1.0f <= arg0->unk4) {
            arg0->unk4 = 1.0f;
            arg0->unk8 = -arg0->unk8;
        } else if (arg0->unk4 < 0.0f) {
            arg0->unk4 = 0.0f;
            arg0->unk8 = -arg0->unk8;
            func_808000E8_idglowa(arg0, 2);
            return;
        }
    }
    if (arg0->unk0 == 2) {
        if (ml_timer_update(&arg0->unkC, dt)) {
            func_808000E8_idglowa(arg0, 1);
        }
    }
    _glid_entrypoint_0(arg1, arg2, _idglowa_entrypoint_0, (Unk80132ED0 *)arg0);
}
