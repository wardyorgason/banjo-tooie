#include "common.h"

/* prototypes for this unit */
s32 func_800B53A4(s32);
void func_800EEC30(f32*, f32, f32, f32);
void func_800BA930(s32, s32, s32, s32, s32, s32, s32);
void func_800BA450(s32, s32, s32, s32, s32, s32, s32);
void func_800BA22C(s32, s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void ml_vec3f_apply_scale(f32*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familyfx/chdinofamilyfx_entrypoint_0.s")
#else
// NONMATCHING: stack layout/frame size (176 vs 168), delay-slot scheduling and .rodata vs R_ labels differ
s32 func_801022E4(Actor*);
s32 func_80101E14(Actor*, f32);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
s32 map_getCurrent(void);
f32 rand_fBounded(f32, f32);
void func_800C4140(u32, f32*, u32);
void func_80800A28_chdinofamilyfx(f32*, f32, s32, s32*);

typedef struct {
    s32 w[4];
} FamilyFxBlk;

extern FamilyFxBlk D_80800BC0_chdinofamilyfx;
extern s32 D_80800BD0_chdinofamilyfx[];
extern s32 D_80800BF8_chdinofamilyfx[];
extern s32 D_80800C20_chdinofamilyfx[];

void chdinofamilyfx_entrypoint_0(Actor *arg0)
{
    f32 sp9C[3];
    f32 sp90[3];
    s32 sp8C;
    FamilyFxBlk sp7C;
    s32 sp78;
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    s32 sp40;
    s32 sp3C;
    f32 sp30[3];
    s32 sp2C;
    s32 sp28;
    s32 sp20;

    switch (func_801022E4(arg0)) {
    case 0x3F7:
        if (func_80101E14(arg0, 0.04f)) {
            func_800C4140(0x7FEDAD02, &arg0->position[0], 0x7D0012C);
        } else {
            if (func_80101E14(arg0, 0.17f)) {
                func_800C4140(0x930DAD02, &arg0->position[0], 0x7D0012C);
            }
        }
        if (func_80101E14(arg0, 0.37f)) {
            sp20 = (s32)&arg0->position[0];
            _subaddieskeleton_entrypoint_0(arg0, 0x2B, sp9C);
            func_80800A28_chdinofamilyfx(sp9C, arg0->rotation[1], 2, D_80800BD0_chdinofamilyfx);
            func_800C4140(0xA62FA503, (f32*)sp20, 0x7D0012C);
        }
        if (func_80101E14(arg0, 0.4f)) {
            sp20 = (s32)&arg0->position[0];
            sp8C =(map_getCurrent() == 0x118);
            _subaddieskeleton_entrypoint_0(arg0, 0x10, sp90);
            func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 45.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 45.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 6, sp90);
            func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 135.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 135.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 0x14, sp90);
            func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 225.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 225.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 0x1E, sp90);
            func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 315.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                func_80800A28_chdinofamilyfx(sp90, arg0->rotation[1] + 315.0f, 1, D_80800C20_chdinofamilyfx);
            }
            func_800C4140(0x7FF38C4A, (f32*)sp20, 0x7D0012C);
        }
        break;
    case 0x14D:
        sp7C = D_80800BC0_chdinofamilyfx;
        if (func_80101E14(arg0, 0.34f) || func_80101E14(arg0, 0.64f)) {
            func_800C4140(0x99738D51, &arg0->position[0], 0x7D0012C);
        } else if (func_80101E14(arg0, 0.76f)) {
            func_800C4140(((u32)(rand_fBounded(1.0f, 1.1f) * 1023.0f) << 21) + 0xDAD33, &arg0->position[0], 0x7D0012C);
        }
        break;
    case 0x14C:
        sp78 = (map_getCurrent() == 0x118);
        sp28 = (map_getCurrent() == 0x114) || sp78;
        if (func_80101E14(arg0, 0.49f)) {
            sp20 = (sp78 != 0);
            _subaddieskeleton_entrypoint_0(arg0, 0x1E, sp68);
            if (sp28) {
                func_80800A28_chdinofamilyfx(sp68, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
            }
            if (sp20) {
                func_80800A28_chdinofamilyfx(sp68, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
            }
            func_800C4140(0x7FF38C4B, sp68, 0x7D0012C);
        } else if (func_80101E14(arg0, 0.72f)) {
            sp20 = (sp78 != 0);
            _subaddieskeleton_entrypoint_0(arg0, 0x14, sp5C);
            if (sp28) {
                func_80800A28_chdinofamilyfx(sp5C, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
            }
            if (sp20) {
                func_80800A28_chdinofamilyfx(sp5C, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
            }
            func_800C4140(0x7FF38C4B, sp5C, 0x7D0012C);
        } else if (func_80101E14(arg0, 0.55f)) {
            sp20 = (sp78 != 0);
            _subaddieskeleton_entrypoint_0(arg0, 0x10, sp50);
            if (sp28) {
                func_80800A28_chdinofamilyfx(sp50, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
            }
            if (sp20) {
                func_80800A28_chdinofamilyfx(sp50, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
            }
        } else if (func_80101E14(arg0, 0.6f)) {
            sp20 = (sp78 != 0);
            _subaddieskeleton_entrypoint_0(arg0, 6, sp44);
            if (sp28) {
                func_80800A28_chdinofamilyfx(sp44, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
            }
            if (sp20) {
                func_80800A28_chdinofamilyfx(sp44, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
            }
        }
        break;
    case 0x3F8:
        if (func_80101E14(arg0, 0.19f) || func_80101E14(arg0, 0.46f)) {
            sp40 = 0x44B;
            sp3C = 1;
        } else if (func_80101E14(arg0, 0.8f)) {
            sp40 = 0x44A;
            sp3C = 2;
        } else {
            sp40 = 0;
        }
        if (sp40 != 0) {
            sp2C = (map_getCurrent() == 0x118);
            _subaddieskeleton_entrypoint_0(arg0, 0x10, sp30);
            func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 45.0f, sp3C, D_80800BF8_chdinofamilyfx);
            if (sp2C) {
                func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 45.0f, 3, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 6, sp30);
            func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 135.0f, sp3C, D_80800BF8_chdinofamilyfx);
            if (sp2C) {
                func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 135.0f, 3, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 0x14, sp30);
            func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 225.0f, sp3C, D_80800BF8_chdinofamilyfx);
            if (sp2C) {
                func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 225.0f, 3, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_entrypoint_0(arg0, 0x1E, sp30);
            func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 315.0f, sp3C, D_80800BF8_chdinofamilyfx);
            if (sp2C) {
                func_80800A28_chdinofamilyfx(sp30, arg0->rotation[1] + 315.0f, 3, D_80800C20_chdinofamilyfx);
            }
            func_800C4140((sp40 & 0x7FF) + 0x7FF38800, &arg0->position[0], 0x7D0012C);
        }
        if (func_80101E14(arg0, 0.65f)) {
            func_800C4140(0x7FEDAE1F, &arg0->position[0], 0x7D0012C);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familyfx/func_80800A28_chdinofamilyfx.s")
#else
// NONMATCHING: only stack slot offsets (locals 4 bytes higher) and the lwc1 order differ
void func_80800A28_chdinofamilyfx(f32 *arg0, f32 arg1, s32 arg2, s32 *arg3)
{
    f32 sp40[3];
    f32 sp34[3];
    s32 handle;

    handle = func_800B53A4(arg2);
    func_800EEC30(sp40, 10.0f, arg1, 200.0f);
    func_800EEC30(sp34, 25.0f, arg1, 300.0f);
    func_800BA930(handle, (s16)(s32)sp40[0], (s16)(s32)sp40[1], (s16)(s32)sp40[2],
                  (s32)sp34[0], (s32)sp34[1], (s32)sp34[2]);
    ml_vec3f_apply_scale(sp40, -0.5f);
    ml_vec3f_apply_scale(sp34, -0.5f);
    func_800BA450(handle, (s16)(s32)sp40[0], -200, (s16)(s32)sp40[2],
                  (s32)sp34[0], -400, (s32)sp34[2]);
    func_800BABB8(handle, arg0, NULL, 1.0f, arg3);
    func_800BA22C(handle, arg2);
}
#endif
