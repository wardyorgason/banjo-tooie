#include "common.h"

/* prototypes for this unit */
s32 func_8010BA80(Actor*, s32, s32);
s32 func_800CC338(f32*, s32, s32);
void* func_800CC63C(s32, s32);
s32 func_8001210C(s32);
f32 _subaddiejoy_entrypoint_3(Actor*);
void _subaddiefade_entrypoint_1(Actor*, s32);
void _subaddiefade_entrypoint_3(Actor*);
s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
void func_80102BAC(Actor*, f32, f32, f32);
f32 ml_absNormalizeAngle_f(f32);
f32 mlAbsF(f32);
f32 ml_vec3f_distance_sq(f32*, f32*);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
void* actor_getAdditionalMem(Actor*, u32);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800BEF00(f32*, f32*, f32*, s32);
void func_800EFE50(f32*, f32*, f32*, f32);
void func_800F5A2C(s32, s32, f32*);
f32 func_800F5F24(u32);
void func_80102424(Actor*, s32);
s32 func_80107070(Actor*, s32);
void func_80101010(f32*);
void func_80101074(void*);
void func_800CF494(void);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32*);
s32 character_getTransform(s32);
s32 character_includedInTransformMask(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad[0x04];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[0x06];
    /* 0x0E */ s16 unkE;
} ToxicCloudGround;

void func_80800A34_chfactorytoxiccloud(Actor*, void*);
void func_80800FCC_chfactorytoxiccloud(Actor*, f32*);
s32 func_80800BF8_chfactorytoxiccloud(Actor*, f32*);

extern u32 D_80801434_chfactorytoxiccloud;
extern f32 D_8080155C_chfactorytoxiccloud;
extern s32 D_80801518_chfactorytoxiccloud;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800000_chfactorytoxiccloud.s")

s32 func_808000F0_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    s32 sp2C;

    if (func_800CC338(arg1, arg0->unk70_25 - 1, arg0->unk70_4 - 1) == -1) {
        return 0;
    }
    if (!func_80800BF8_chfactorytoxiccloud(arg0, arg1)) {
        return 0;
    }
    sp2C = arg0->unk70_10;
    if (sp2C == 5) {
        return 0;
    }
    if (sp2C == 1) {
        return 0;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x1601)) {
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_808001B8_chfactorytoxiccloud.s")

void func_80800A34_chfactorytoxiccloud(Actor* arg0, void* arg1)
{
    f32* p = arg1;

    p[0] = rand_fBounded(0.5f, 1.0f);
    p[1] = 0.0f;
    p[3] = rand_fBounded(0.4f, 0.5f) + 0.2f;
    p[4] = rand_fBounded(0.7f, 0.9f) + 0.2f;
    ((s32*)arg1)[2] = rand_iBounded(0, 0x10);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800AD8_chfactorytoxiccloud.s")

s32 func_80800BF8_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    f32 limit;

    limit = (arg0->unk64_29 ? 6.0f : 2.0f) * 25.0f;
    return ml_vec3f_distance_sq(arg1, (f32*)arg0->actorData) < limit * limit;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800C7C_chfactorytoxiccloud.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_80800FCC_chfactorytoxiccloud.s")
#else
// NONMATCHING: every stack slot 4 bytes high (one extra 4-byte local slot)
void func_80800FCC_chfactorytoxiccloud(Actor* arg0, f32* arg1)
{
    f32 sp44[3];
    f32 sp34[3];
    f32 sp28[3];
    ToxicCloudGround* g;

    if (func_8001210C(3) && arg1 == NULL) {
        return;
    }
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += 400.0f;
    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] -= 1000.0f;
    if (func_800BEF00(sp44, sp34, sp28, 0)) {
        *(f32*)&arg0->actorData[7] = sp34[1];
    } else {
        *(f32*)&arg0->actorData[7] = arg0->position[1];
    }
    g = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    *(f32*)&arg0->actorData[4] = g->unk4 + (f32)g->unkE - 25.0f;
}
#endif

void func_808010B8_chfactorytoxiccloud(Actor* arg0)
{
    f32 temp;

    temp = _subaddiejoy_entrypoint_3(arg0) * 650.0f;
    func_80102BAC(arg0, 1.5f, 1.0f, 25.0f);
    if (mlAbsF(ml_absNormalizeAngle_f(arg0->unk54 - arg0->rotation[1])) < 90.0f) {
        *(f32*)&arg0->actorData[3] = temp;
    } else {
        *(f32*)&arg0->actorData[3] = temp / 10.0f;
    }
    func_8010BA80(arg0, 0x200026, 0x20);
}

void func_80801164_chfactorytoxiccloud(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 temp;

    temp = arg0->rotation[1];
    arg0->rotation[1] = arg0->unk54;
    func_8010BA80(arg0, arg1, arg2);
    arg0->rotation[1] = temp;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_808011A0_chfactorytoxiccloud.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/toxiccloud/func_808012C4_chfactorytoxiccloud.s")

extern ActorData D_80801568_chfactorytoxiccloud;
ActorData* chfactorytoxiccloud_entrypoint_0()
{
    return &D_80801568_chfactorytoxiccloud;
}
