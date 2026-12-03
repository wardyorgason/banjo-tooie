#include "common.h"

extern ActorData D_80800664_chcrystalbaddie;
ActorData* chcrystalbaddie_entrypoint_0()
{
    return &D_80800664_chcrystalbaddie;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);

void func_8080000C_chcrystalbaddie(Actor* arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), &arg0->position[0]);
    *(f32 *)&arg0->actorData[5] = 0.0f;
    *(f32 *)&arg0->actorData[3] = 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crystalbaddie/func_80800054_chcrystalbaddie.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crystalbaddie/func_808002E0_chcrystalbaddie.s")

void func_80800384_chcrystalbaddie(s32 arg0) 
{
}
extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);

void func_8080038C_chcrystalbaddie(Actor* arg0, void* arg1)
{
    func_800DF744(3, 1);
    func_80101870(arg0, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crystalbaddie/func_808003C4_chcrystalbaddie.s")

extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 func_8010C9B0(f32[3], u32);
extern s32 _suchase_entrypoint_1(Actor*);
extern s32 func_8010C500(Actor*);

s32 func_80800424_chcrystalbaddie(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    if (_subaddierouteDll_entrypoint_4(arg0)
        && func_8010C9B0(arg0->position, 0x4B0)
        && _suchase_entrypoint_1(arg0)
        && func_8010C500(arg0)) {
        return 1;
    }
    return 0;
}

void func_808004B4_chcrystalbaddie(s32 arg0)
{
    func_80105230(arg0,0);
}

extern void _subaddiejoy_entrypoint_10(Actor*, f32, f32);
extern void _chexploder_entrypoint_4(Actor*, void*, s32);

void func_808004D4_chcrystalbaddie(Actor* arg0, Actor* arg1)
{
    _subaddiejoy_entrypoint_10(arg0, 1.0f, 0.3f);
    _chexploder_entrypoint_4(arg0, (u8 *)arg1->unk0 + 4, 4);
    arg0->unk64_24 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crystalbaddie/func_8080052C_chcrystalbaddie.s")
