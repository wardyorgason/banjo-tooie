#include "common.h"

/* prototypes for this unit */
s32 _glcutDll_entrypoint_20();
s32 flag_getValue(s32);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void func_808008B4_chdinofamilysmall(Actor*, s32);
void _capod_entrypoint_14(void);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_80101FDC(Actor*, u32);
void _gcdialogcamera_entrypoint_4(f32*);
void _gcdialogcamera_entrypoint_3(f32*, f32);
s32 func_801015D0(Actor*);
s32 func_800DF744(s32, s32);

void func_80800000_chdinofamilysmall(Actor* arg0)
{
    if (_glcutDll_entrypoint_20() != 0) {
        func_808008B4_chdinofamilysmall(arg0, 0xA);
    } else if (flag_getValue(0x15F) == 0) {
        func_808008B4_chdinofamilysmall(arg0, 1);
    } else {
        func_808008B4_chdinofamilysmall(arg0, 9);
    }
    *(f32*)((u8*)arg0 + 0x34) = arg0->position[1];
    ml_vec3f_assign_value((f32*)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800090_chdinofamilysmall.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_808008B4_chdinofamilysmall.s")

typedef struct {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ s32 unk4;
} Dh1DinoTable; /* size 8 */

extern Dh1DinoTable D_80800E94_chdinofamilysmall[];
extern f32 D_80800F10_chdinofamilysmall;

s32 func_80800AF4_chdinofamilysmall(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* a = arg0;

    switch (arg1) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x290, 0x33, 1);
            return 4;
        case 0x4B:
            func_80101FDC(a, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(a->position);
            _gcdialogcamera_entrypoint_3(&D_80800F10_chdinofamilysmall, a->scale);
            return 3;
        case 0x1F:
            func_801015D0(a);
            if (D_80800E94_chdinofamilysmall[a->unk70_10].unk0 == 0x14D) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysmall/func_80800C10_chdinofamilysmall.s")

extern ActorData D_80800F20_chdinofamilysmall;
ActorData* chdinofamilysmall_entrypoint_0()
{
    return &D_80800F20_chdinofamilysmall;
}
