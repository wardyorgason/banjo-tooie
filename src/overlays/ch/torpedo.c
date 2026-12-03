#include "common.h"

void func_800F1A88(f32 *, f32 *);
void* actor_getAdditionalMem(Actor *, u32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_80800000_chtorpedo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_808000B8_chtorpedo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_808001E0_chtorpedo.s")

typedef struct {
    u8 pad[0x2C];
    void (*unk2C)(Unk80132ED0 *, s32, void *);
    void *unk30;
} TorpedoMem;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/torpedo/func_80800720_chtorpedo.s")

extern ActorData D_8080095C_chtorpedo;
ActorData* chtorpedo_entrypoint_1()
{
    return &D_8080095C_chtorpedo;
}
