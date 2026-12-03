#include "common.h"

extern ActorData D_80800C14_chflowerbaddie;
ActorData* chflowerbaddie_entrypoint_0()
{
    return &D_80800C14_chflowerbaddie;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);

void func_8080000C_chflowerbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    *(f32 *)&arg0->actorData[3] = 600.0f;
    arg0->unk64_20 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_8080005C_chflowerbaddie.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_80800380_chflowerbaddie.s")

extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_80800610_chflowerbaddie(Actor* arg0, void* arg1)
{
    func_800DF744(3, arg0->unk64_20 ? 1 : 0);
    func_800DF744(4, arg0->unk64_20 ? 2 : 1);
    func_800DF744(5, 1);
    func_800DF744(6, 0);
    func_80101870(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_808006A0_chflowerbaddie.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_808007F0_chflowerbaddie.s")

extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 func_8010C9FC(void*, s32, s32, s32);
extern s32 func_8010C668(Actor*, f32*, f32, f32);
extern Unk80132ED0* _suchase_entrypoint_0();

s32 func_808008D4_chflowerbaddie(Actor* arg0)
{
    if (arg0->unk64_29) {
        return 0;
    }
    if (!_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    if (!func_8010C9FC(arg0->position, 0x3E8, 0x1F4, -0x32)) {
        return 1;
    }
    if (!func_8010C668(arg0, arg0->position, 1000.0f, -200.0f)) {
        return 1;
    }
    return _suchase_entrypoint_0() != (Unk80132ED0*)arg0->unk0;
}

extern s32 func_80101E4C(Actor*, f32*);
extern u8 _subaddieaudioquick_entrypoint_1(Actor*, f32*);
extern u8 func_800C4350(u8, f32*, s16*);
extern void func_800C3BDC(u8 id);
extern s16 D_80800D28_chflowerbaddie[];

void func_80800980_chflowerbaddie(Actor* arg0, f32* arg1)
{
    if (func_80101E4C(arg0, arg1)) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C4350(arg0->unk5F, arg0->position, D_80800D28_chflowerbaddie);
        }
        func_800C3BDC(arg0->unk5F);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flowerbaddie/func_808009F0_chflowerbaddie.s")
