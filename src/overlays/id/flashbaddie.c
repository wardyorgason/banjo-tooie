#include "common.h"
#include "gl/id.h"

s32 func_80106520(s32);
s32 _idflasha_entrypoint_1(s32);
void _idflashbaddie_entrypoint_0();

void idflashbaddie_entrypoint_0(s32 arg0, Vtx *src, Vtx *dst, s32 count, f32 *arg4)
{
    s32 add;
    s32 c;
    Vtx *end;

    add = *arg4 * 50.0f;
    for (end = src + count; src < end; src++, dst++) {
        c = src->v.cn[0] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[0] = c;
        c = src->v.cn[1] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[1] = c;
        c = src->v.cn[2] + add;
        if (c >= 0x100) {
            c = 0xFF;
        }
        dst->v.cn[2] = c;
    }
}

void idflashbaddie_entrypoint_1(s32 arg0) 
{
}
void idflashbaddie_entrypoint_2(f32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    *arg0 = 0.0f;
}

void idflashbaddie_entrypoint_3(f32 *arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    temp = func_80106520(arg2 - 100);
    if (temp) {
        *arg0 = _idflasha_entrypoint_1(temp) * 0.003921568859f;
    } else {
        *arg0 = 0.0f;
    }
    _glid_entrypoint_0(arg1, arg2, _idflashbaddie_entrypoint_0, (Unk80132ED0 *)arg0);
}
