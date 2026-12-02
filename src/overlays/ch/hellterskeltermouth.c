#include "common.h"

extern ActorData D_80800330_chhellterskeltermouth;
extern u32 D_80800384_chhellterskeltermouth[];

s32 flag_getValue(s32 index);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_80101FDC(Actor*, u32);
void func_80102FE8(Actor*, s32);
void func_80103110(Actor*, u32);
s32 actor_enableCollision(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
ActorData* chhellterskeltermouth_entrypoint_0()
{
    return &D_80800330_chhellterskeltermouth;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskeltermouth/func_8080000C_chhellterskeltermouth.s")

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10[3];
} chhellterskeltermouthData;

void func_808001BC_chhellterskeltermouth(Actor* arg0)
{
    ml_vec3f_copy(((chhellterskeltermouthData*)arg0->actorData)->unk0, arg0->position);
    ml_vec3f_copy(((chhellterskeltermouthData*)arg0->actorData)->unk10, arg0->position);
    ((chhellterskeltermouthData*)arg0->actorData)->unk10[1] -= 350.0f;
    if (flag_getValue(0xA4))
    {
        actor_enableCollision(arg0);
        func_80102FE8(arg0, 0);
        func_80101FDC(arg0, 4);
        arg0->unk58 = 2.5f;
    }
    else
    {
        func_80103110(arg0, 0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskeltermouth/func_80800258_chhellterskeltermouth.s")

void func_808002E4_chhellterskeltermouth(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800384_chhellterskeltermouth);
}
