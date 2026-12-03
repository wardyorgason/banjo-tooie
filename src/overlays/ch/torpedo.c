#include "common.h"

void func_800F1A88(f32 *, f32 *);
void* actor_getAdditionalMem(Actor *, u32);
s32 _fxairbub_entrypoint_1(f32[3], f32, f32, f32);
s32 _fxdlsmoke_entrypoint_0(f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern s32 D_808008F4_chtorpedo[];
extern s32 D_80800918_chtorpedo[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_80800000_chtorpedo.s")
#else
// NONMATCHING: only the float registers differ (f0/f4/f6/f8 vs f0/f2/f4/f6)
void func_80800000_chtorpedo(Actor *arg0, u8 *arg1) {
    f32 lim = *(f32 *)(arg1 + 0x24);
    f32 y = arg0->position[1];

    if (lim > y) {
        func_800BABB8(_fxairbub_entrypoint_1(arg0->position, 5.0f, y + 200.0f, 1.0f),
                      arg0->position, NULL, 1.0f, D_808008F4_chtorpedo);
    } else {
        func_800BABB8(_fxdlsmoke_entrypoint_0(arg0->position), arg0->position,
                      NULL, 1.0f, D_80800918_chtorpedo);
    }
}
#endif

s32 func_800E1610(s32, f32, f32, f32 *);
void func_800EFA98(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
extern s32 D_80800840_chtorpedo[];
extern s32 D_808008B4_chtorpedo[];

typedef struct {
    u8 pad[0x28];
    s32 unk28;
    void (*unk2C)(Unk80132ED0 *, s32, void *);
    void *unk30;
} TorpedoMem;

void func_808000B8_chtorpedo(Actor *arg0) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp38[3];

    if (mem->unk28 == 0) {
        func_800E1610(0, 20.0f, 0.6f, arg0->position);
        func_800EFA98(sp38, (f32 *)&arg0->actorData[4], -70.0f);
        ml_vec3f_add(sp38, arg0->position);
        func_800BABB8(0, sp38, NULL, 1.0f, D_808008B4_chtorpedo);
        func_800EFA98(sp38, (f32 *)&arg0->actorData[4], -50.0f);
        ml_vec3f_add(sp38, arg0->position);
        if (arg0->position[1] < *(f32 *)((u8 *)mem + 0x24)) {
            func_800BABB8(_fxairbub_entrypoint_1(sp38, 100.0f, sp38[1] + 200.0f, 1.0f),
                          sp38, arg0->position, 1.0f, D_80800840_chtorpedo);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_808001E0_chtorpedo.s")

void func_80800350_chtorpedo(Actor *arg0) {
    f32 sp18[2];

    func_800F1A88((f32 *)&arg0->actorData[4], sp18);
    arg0->rotation[0] = -sp18[0];
    arg0->rotation[1] = sp18[1];
}

void func_80800394_chtorpedo(Actor *arg0) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk2C != NULL) {
        mem->unk2C(arg0->unk0, 5, mem->unk30);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_808003DC_chtorpedo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/chtorpedo_entrypoint_0.s")

void actor_mark_delete(Actor *);
void func_80109EEC(Actor *, s32);
void func_808001E0_chtorpedo(Actor *, s32);

s32 func_80800720_chtorpedo(Actor *arg0, s32 arg1, s32 arg2) {
    TorpedoMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x2C:
        mem->unk2C = NULL;
        actor_mark_delete(arg0);
        break;
    case 5:
        func_808001E0_chtorpedo(arg0, 3);
        break;
    case 0x95:
        func_80109EEC(arg0, 0x10);
        break;
    case 0x78:
        if (mem->unk2C != NULL) {
            mem->unk2C(arg0->unk0, 0x78, mem->unk30);
            mem->unk2C = NULL;
        }
        actor_mark_delete(arg0);
        break;
    case 0x98:
        mem->unk28 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_8080095C_chtorpedo;
ActorData* chtorpedo_entrypoint_1()
{
    return &D_8080095C_chtorpedo;
}
