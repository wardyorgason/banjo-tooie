#include "common.h"

void func_800FFA88(Unk80132ED0*);
s32 flag_getValue(s32 index);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
s32 timer_reachedValueInc(f32*, f32);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_reachedZero_dupe(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_remainder_f(f32, f32);
f32 time_getDelta(void);
f32 rand_fBounded(f32, f32);
void func_800C4208(s32, f32, s32, f32*, f32, f32);
void _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
s32 func_801065A4();
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
u32 func_8010A654(Actor*, s32);
void func_808003B4_chlinkpipefan(Actor*, s32);
extern s32 D_80800910_chlinkpipefan[];
extern s32 _chlinkpipefan_entrypoint_0;

void func_80800000_chlinkpipefan(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7;
    if ((idx < 0x33) || (idx >= 0x3A)) {
        func_800FFA88(arg0->unk0);
        idx = arg0->unk74_7;
    }
    if (flag_getValue(idx + 0x15C)) {
        func_800FFA88(arg0->unk0);
    }
    *(f32*)((u8*)arg0 + 0x34) = 1.5f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_80800080_chlinkpipefan.s")
#else
// NONMATCHING: registers, frame size/stack slots, instruction order and float reloc spelling
void func_80800080_chlinkpipefan(Actor* arg0)
{
    f32 sp30;
    f32 sp2C;

    switch (arg0->unk70_10) {
    case 1:
        *(f32*)((u8*)arg0 + 0x4C) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x4C), 0.0f, 0.1f, 0.1f, 3.0f);
        break;
    case 2:
        if (timer_reachedValueInc((f32*)((u8*)arg0 + 0x34), 1.5f)) {
            *(f32*)((u8*)arg0 + 0x54) = 450.0f;
        } else {
            *(f32*)((u8*)arg0 + 0x54) = ml_map_f(*(f32*)((u8*)arg0 + 0x34), 1.5f, 0.0f, 450.0f, 0.0f);
        }
        break;
    case 3:
        if (timer_reachedValueDec((f32*)((u8*)arg0 + 0x34), 0.75f)) {
            if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x58))) {
                func_808003B4_chlinkpipefan(arg0, 2);
            }
        } else {
            *(f32*)((u8*)arg0 + 0x54) = ml_map_f(*(f32*)((u8*)arg0 + 0x34), 1.5f, 0.0f, 450.0f, 0.0f);
        }
        break;
    case 4:
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x34))) {
            *(f32*)((u8*)arg0 + 0x54) = 0.0f;
            if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x58))) {
                func_808003B4_chlinkpipefan(arg0, 2);
            }
        } else {
            *(f32*)((u8*)arg0 + 0x54) = ml_map_f(*(f32*)((u8*)arg0 + 0x34), 1.5f, 0.0f, 450.0f, 0.0f);
        }
        break;
    }

    *(f32*)((u8*)arg0 + 0x24) = *(f32*)((u8*)arg0 + 0x4C);
    *(f32*)((u8*)arg0 + 0x4C) = ml_normalizeAngle_f(time_getDelta() * *(f32*)((u8*)arg0 + 0x54) + *(f32*)((u8*)arg0 + 0x4C));
    sp30 = ml_remainder_f(*(f32*)((u8*)arg0 + 0x24), 90.0f);
    if (ml_remainder_f(*(f32*)((u8*)arg0 + 0x4C), 90.0f) < sp30) {
        if (*(f32*)((u8*)arg0 + 0x54) > 225.0f) {
            sp2C = ml_map_f(*(f32*)((u8*)arg0 + 0x54), 225.0f, 450.0f, 0.3f, 0.6f);
            func_800C4208(0x3FF, sp2C + rand_fBounded(-0.05f, 0.05f), 0x4A38, arg0->position, 200.0f, 1500.0f);
        }
    }
    if (*(f32*)((u8*)arg0 + 0x54) != 0.0f) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)&D_80800910_chlinkpipefan);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(*(f32*)((u8*)arg0 + 0x54), 225.0f, 450.0f, 0.4f, 0.8f));
    }
    if (arg0->unk6C_0 != 0) {
        arg0->unk6C_0--;
    }
    if (func_801065A4(arg0) != 0) {
        _glid_entrypoint_0(func_801065A4(arg0), 1, &_chlinkpipefan_entrypoint_0, arg0->unk0);
    }
    func_8010A654(arg0, arg0->unk70_10 == 4);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_808003B4_chlinkpipefan.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/chlinkpipefan_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/linkpipefan/func_80800638_chlinkpipefan.s")

extern ActorData D_808009C8_chlinkpipefan;
ActorData* chlinkpipefan_entrypoint_1()
{
    return &D_808009C8_chlinkpipefan;
}
