#include "ch/boggy/girl.h"
#include "su/expression.h"

extern ActorData D_80800CF0_chboggygirl;
ActorData* chboggygirl_entrypoint_0()
{
    return &D_80800CF0_chboggygirl;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_8080000C_chboggygirl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_808000A8_chboggygirl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_80800508_chboggygirl.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_80800708_chboggygirl.s")

void func_8080091C_chboggygirl(Actor* arg0)
{
    func_80800B28_chboggygirl(arg0);
}

void func_8080093C_chboggygirl(Actor* arg0)
{
    s16* mem;
    f32 sp18[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem[3] = _glsplinefind_entrypoint_0(0x3A1, sp18);
    ml_vec3f_to_vec3s(mem, sp18);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/girl/func_8080097C_chboggygirl.s")

typedef struct {
    u8 pad0[0x16];
    u8 unk16_7 : 1;
    u8 unk16_6 : 1;
    u8 unk16_rest : 6;
} GirlMem;

void func_80800A4C_chboggygirl(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (func_800DA980(0x8C, 3) == 3) ? 0x1099 : 0x1098, 0xF, arg0->position, 0x3C);
    ((GirlMem*)actor_getAdditionalMem(arg0, 0))->unk16_6 = 1;
}

void func_80800ABC_chboggygirl(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) == NULL)
    {
        _suexpression_entrypoint_7(arg0, 1, 0x3C);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800B28_chboggygirl(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_800F640C(s32, s32);

s32 func_80800B5C_chboggygirl(s32 arg0)
{
    s32 idx;

    idx = character_getActiveIndex();
    if (!character_includedInTransformMask(idx, 0x201))
    {
        return 0;
    }
    return func_800F640C(idx, arg0) > 0;
}
