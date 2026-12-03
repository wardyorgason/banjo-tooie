#include "common.h"
#include "su/expression.h"

extern ActorData D_808010E8_chnastycavemen;
ActorData* chnastycavemen_entrypoint_0()
{
    return &D_808010E8_chnastycavemen;
}
extern s32 activePlayer_includedInTransformMask(s32);
extern s32 _character_findCharOfTransform(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_8080000C_chnastycavemen.s")
#else
// NONMATCHING: register choice (a0/v1 vs t6/t7/v0) and branch-likely vs plain branch differ
s32 func_8080000C_chnastycavemen(void)
{
    return activePlayer_includedInTransformMask(0x10000) && _character_findCharOfTransform(1) == -1 && _character_findCharOfTransform(0xB) == -1;
}
#endif

extern s32 func_8008FE14(void);
extern u32 character_getActiveIndex(void);
extern s32 func_800F640C(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800060_chnastycavemen.s")
#else
// NONMATCHING: register choice (v1/a0 vs t6/v0/t7) and one instruction order differ
s32 func_80800060_chnastycavemen(void)
{
    return func_8008FE14() == 0x1D9 || func_800F640C(character_getActiveIndex(), 0x1D9);
}
#endif

s32 func_808000AC_chnastycavemen(s32 arg0, s32* arg1, s32* arg2)
{
    switch (arg0) {
    case 1:
    default:
        *arg1 = 0xC5;
        *arg2 = 3;
        break;
    case 2:
        *arg1 = 0x112;
        *arg2 = 5;
        break;
    case 5:
        *arg1 = 0x112;
        *arg2 = 0xD;
        break;
    }
    return 1;
}

typedef struct {
    u8 pad[0x436];
    s16 unk436;
} Unk80127194_chnastycavemen;
extern Unk80127194_chnastycavemen D_80127194;
extern void func_800900D0(s32);
extern void func_800904C8(s32);
extern s32 activePlayer_getTransformation(void);
extern u32 _gcgoto_entrypoint_1(u32, u32);
s32 func_8080010C_chnastycavemen(Actor* arg0)
{
    s32 a;
    s32 b;

    if (func_80800060_chnastycavemen()) {
        func_800900D0(0x1D9);
    }
    switch (activePlayer_getTransformation()) {
    case 0xA:
    case 0xB:
        func_800904C8(0x97);
        break;
    case 0x11:
        break;
    default:
        func_808000AC_chnastycavemen(D_80127194.unk436, &a, &b);
        _gcgoto_entrypoint_1(a, b);
        break;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800194_chnastycavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800268_chnastycavemen.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808003FC_chnastycavemen.s")
#else
// NONMATCHING: frame size 0x30 vs 0x38 and stack slot offsets differ
extern void ml_vec3f_copy(f32*, f32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_80105BAC(Actor*);
extern void func_80105230(Actor*, s32);
extern void func_80105834(Actor*);
extern s32 func_80105A5C(Actor*);
extern void func_80800268_chnastycavemen(Actor*, s32, s32);
extern void _glcutDll_entrypoint_17();
void func_808003FC_chnastycavemen(Actor* arg0)
{
    f32* mem;
    f32* rot;

    mem = actor_getAdditionalMem(arg0, 0);
    rot = arg0->rotation;
    ml_vec3f_copy(arg0->position, mem + 6);
    ml_vec3f_copy(rot, mem + 9);
    func_80105BAC(arg0);
    func_80105230(arg0, 0);
    func_80105834(arg0);
    ml_vec3f_copy(mem + 6, arg0->position);
    ml_vec3f_copy(mem + 9, rot);
    ml_vec3f_copy(arg0->position, mem);
    ml_vec3f_copy(rot, mem + 3);
    if (func_80105A5C(arg0)) {
        func_80800268_chnastycavemen(arg0, 6, 1);
        _glcutDll_entrypoint_17();
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808004C4_chnastycavemen.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_8080067C_chnastycavemen.s")

extern s32 func_800EA090(void);
extern s32 activePlayer_includedInTransformMask(s32);
void func_80800968_chnastycavemen(void)
{
    s32 val = func_800EA090();

    if (D_80127194.unk436 == 0 || (val != 0 && activePlayer_includedInTransformMask(0x10000) == 0)) {
        D_80127194.unk436 = val;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808009BC_chnastycavemen.s")

extern void func_800DF3E0();
extern void func_800DF440(s32);
extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);
void func_80800B10_chnastycavemen(Actor* arg0, void* arg1)
{
    func_800DF3E0();
    func_800DF744(5, 2);
    func_800DF744(6, 2);
    func_800DF744(8, 1);
    func_800DF744(4, arg0->unk64_20 ? 0 : 2);
    func_800DF744(7, arg0->unk64_20 ? 2 : 0);
    if (arg0->unk70_10 == 5) {
        func_800DF440(0);
    }
    func_80101870(arg0, arg1);
}

extern ActorData D_808011BC_chnastycavemen;
ActorData* chnastycavemen_entrypoint_1()
{
    return &D_808011BC_chnastycavemen;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800BE0_chnastycavemen.s")

extern s32 func_801017D0(Actor*);
extern void func_80101808(Actor*, s32 (*)(Actor*));
void func_80800E68_chnastycavemen(Actor* arg0, s32 arg1)
{
    func_80101808(arg0, func_801017D0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800E90_chnastycavemen.s")

void func_8080103C_chnastycavemen(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}
