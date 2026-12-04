#include "common.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"

extern ActorData D_80800664_chcrystalbaddie;
extern ActorData D_808006BC_chcrystalbaddie;
extern s32 D_808006CC_chcrystalbaddie;

extern void* func_80101080(void);
extern Actor* func_80106790(Unk80132ED0 *);
extern s32 func_80107070(Actor *, s32);
extern void actor_mark_delete(Actor *);
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);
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

s32 _subaddieDll_entrypoint_3(Actor *);
s32 func_80107070(Actor *, s32);
void _subaddierouteDll_entrypoint_1(Actor *);
void func_8080052C_chcrystalbaddie(Actor *);
void func_808004D4_chcrystalbaddie(Actor *, Actor *);

s32 func_808002E0_chcrystalbaddie(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x90:
        func_8080052C_chcrystalbaddie(arg0);
        break;
    case 0x40:
        func_808004D4_chcrystalbaddie(arg0, *(Actor **)&arg2);
        break;
    case 2:
        if (!_subaddieDll_entrypoint_3(arg0)) {
            func_80107070(arg0, 1);
        }
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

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

void func_80102424(Actor *, s32);
f32 rand_fBounded(f32, f32);

void func_808003C4_chcrystalbaddie(Actor *arg0, s32 arg1) {
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 1:
        break;
    case 3:
        *(f32 *)&arg0->actorData[5] = rand_fBounded(400.0f, 450.0f);
        *(f32 *)&arg0->actorData[3] = 0.0f;
        break;
    }
}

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

void func_8080052C_chcrystalbaddie(Actor *arg0) {
    Actor *temp;

    temp = func_80106790((Unk80132ED0 *)func_80101080());
    _chexploder_entrypoint_12(temp, 0x14);
    _chexploder_entrypoint_14(temp, 3);
    _chexploder_entrypoint_9(temp, 2, 0);
    _chexploder_entrypoint_9(temp, 3, 2);
    _chexploder_entrypoint_15((s32)temp, 2, 0.5f);
    func_800BBCB8((f32 *)&temp->actorData[0], (f32 *)&temp->actorData[0], 1.0f, 4,
        &D_808006CC_chcrystalbaddie);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808006BC_chcrystalbaddie);
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}