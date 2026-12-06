#include "common.h"
#include "gl/id.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
} TwinkleAElem1;

typedef struct {
    u8 pad0[0xF];
    u8 unkF;
} TwinkleAElem2;

typedef struct {
    u8 pad0[0x8];
    s16 x;
    s16 y;
    s16 z;
    u8 padE[2];
} TwinkleAElem3;

typedef struct {
    TwinkleAElem3 *start;
    TwinkleAElem3 *end;
} TwinkleARange;

s32 _idworld_entrypoint_2(s32);
void _idtwinkle_entrypoint_6(s32, s32 *, s32 *);
void _idtwinklea_entrypoint_3();

void idtwinklea_entrypoint_0(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0[0] = 0;
    arg0[1] = 0;
}

void idtwinklea_entrypoint_1(s32 arg0) 
{
}
void idtwinklea_entrypoint_2(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = _idworld_entrypoint_2(arg2 - 200);
    if (temp_v0) {
        _idtwinkle_entrypoint_6(temp_v0, arg0, arg0 + 1);
        _glid_entrypoint_0(arg1, arg2, _idtwinklea_entrypoint_3, (Unk80132ED0 *)arg0);
    }
}

void idtwinklea_entrypoint_3(s32 arg0, TwinkleAElem1 *arg1, TwinkleAElem2 *arg2, s32 arg3, TwinkleARange *arg4) {
    TwinkleAElem1 *end;
    TwinkleAElem3 *it;
    f32 f;

    end = arg1 + arg3;
    for (; arg1 < end; arg1++, arg2++) {
        for (it = arg4->start; it < arg4->end; it++) {
            if ((it->x == arg1->x) && (it->y == arg1->y) && (it->z == arg1->z)) {
                break;
            }
        }
        f = (it == arg4->end) ? 0.0f : 1.0f;
        if (1.0f < f) {
            f = 1.0f;
        }
        arg2->unkF = f * 255.0f;
    }
}
