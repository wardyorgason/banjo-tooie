#include "common.h"

typedef struct {
    f32 pos[3];
} ChChuffyGlowVec3f;

typedef struct AnimCtrl AnimCtrl;

extern Actor* func_80106790(Unk80132ED0*);
extern Actor* func_801084B0(s32, Actor**);
extern void _subaddiefade_entrypoint_1(Actor*, s32);
extern void func_800DF830(s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern void func_800DF410(s32);
extern void func_800DF41C(s32);
extern AnimCtrl* func_80104248(Actor*);
extern void func_8008B304(AnimCtrl*);
extern s32 func_8008B4D4(AnimCtrl*);
extern void func_800DFFA0(s32, s32, f32*);
extern void func_800DFF2C(s32, s32, f32*);
extern void func_800D93A0(f32*, f32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_80102780(Actor*, f32*);
extern s32 func_8010347C(Unk80132ED0*);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);
extern void _chchuffy_entrypoint_1(s32, f32*, f32*);
extern f32 time_getDelta(void);
extern void actor_mark_delete(Actor*);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern void ml_vec3f_subtract(f32*, f32*);
extern void func_800E3980(f32*);
extern void func_800EF4E4(f32*, f32, f32, f32, f32);
extern void func_800F18FC(f32*, f32*, f32*);

extern f32 D_80800550_chchuffyglow[3];
extern f32 D_8080055C_chchuffyglow[3];
extern f32 D_80800568_chchuffyglow[17];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffyglow/func_80800000_chchuffyglow.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffyglow/func_80800180_chchuffyglow.s")

void func_80800484_chchuffyglow(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffyglow/func_8080048C_chchuffyglow.s")
#else
// NONMATCHING: only temp register numbering differs (t6/t7 vs t7/t8)
void func_8080048C_chchuffyglow(Actor* arg0)
{
    _subaddiefade_entrypoint_1(arg0, 0);
    arg0->unk58 = 5.0f;
    *(u8*)((u8*)arg0 + 0x65) |= 0x10;
}
#endif

s32 chchuffyglow_entrypoint_0(Actor* arg0)
{
    Actor* sp24;
    Actor** tmp = &arg0;

    sp24 = func_80106790(arg0);
    func_801084B0(0x30E, &sp24)->unk3C = sp24->unk0;
}

extern ActorData D_808005B0_chchuffyglow;
ActorData* chchuffyglow_entrypoint_1()
{
    return &D_808005B0_chchuffyglow;
}
