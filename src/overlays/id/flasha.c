#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1ECA640.h"
#include "gl/id.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
} IdFlashA;

typedef struct {
    u8 pad0[0xF];
    u8 unkF;
} IdFlashAVtx;

void func_80800038_idflasha(IdFlashA *arg0, s32 arg1);
extern s32 _idflasha_entrypoint_0[];

void idflasha_entrypoint_0(s32 arg0, IdFlashAVtx *arg1, IdFlashAVtx *arg2, s32 arg3, IdFlashA *arg4) {
    s32 val;
    IdFlashAVtx *end;

    val = arg4->unk0;
    end = arg1 + arg3;
    for (; arg1 < end; arg1++, arg2++) {
        arg2->unkF = val;
    }
}

void func_80800038_idflasha(IdFlashA *arg0, s32 arg1) {
    if (arg1 == 1) {
        arg0->unk0 = 0;
        arg0->unk2 = rand2_iBounded(200, 255);
        arg0->unk4++;
        arg0->unk14 = arg0->unk10 = rand2_fBounded(0.08f, 0.12f);
    }
    if (arg1 == 0) {
        arg0->unk0 = 0;
        if (arg0->unk4 > 0 && arg0->unk4 < arg0->unk8) {
            arg0->unk10 = rand2_fBounded(0.1f, 0.2f);
        } else {
            arg0->unk4 = 0;
            arg0->unk8 = rand2_iBounded(1, 4);
            arg0->unk10 = rand2_fBounded(4.0f, 6.0f);
        }
    }
    arg0->unkC = arg1;
}

s32 idflasha_entrypoint_1(IdFlashA *arg0) {
    return arg0->unk0;
}

void idflasha_entrypoint_2(s32 arg0) 
{
}
void idflasha_entrypoint_3(IdFlashA *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk0 = 0;
    arg0->unk4 = 0;
    arg0->unk8 = 2;
    arg0->unkC = 0;
    func_80800038_idflasha(arg0, 0);
}

void idflasha_entrypoint_4(IdFlashA *arg0, s32 arg1, s32 arg2) {
    f32 sp24;

    sp24 = time_getDelta();
    if (arg0->unkC == 0 && ml_timer_update(&arg0->unk10, sp24)) {
        func_80800038_idflasha(arg0, 1);
    }
    if (arg0->unkC == 1) {
        if (arg0->unk10 <= 0.04f) {
            arg0->unk0 = (arg0->unk10 / 0.04f) * arg0->unk2;
        } else if (arg0->unk10 < arg0->unk14 - 0.04f) {
            arg0->unk0 = arg0->unk2;
        } else {
            arg0->unk0 = ((arg0->unk14 - arg0->unk10) / 0.04f) * arg0->unk2;
        }
        if (ml_timer_update(&arg0->unk10, sp24)) {
            func_80800038_idflasha(arg0, 0);
        }
    }
    _glid_entrypoint_0(arg1, arg2, _idflasha_entrypoint_0, (Unk80132ED0 *)arg0);
}
