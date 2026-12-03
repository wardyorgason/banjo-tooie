#include "ch/crusher.h"
#include "core2/1EC8070.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800000_chcrusher.s")

extern ActorData D_80800B98_chcrusher;
ActorData* chcrusher_entrypoint_0()
{
    return &D_80800B98_chcrusher;
}
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern s32 D_80800BF0_chcrusher[];
void func_80101870(Actor*, void*);
s32 func_80104130();
void func_800DBEFC(void*, s32, f32*);

void func_80800068_chcrusher(Actor* arg0, void* arg1)
{
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        func_800DBEFC((void*)func_80104130(), 6, (f32*)((u8*)arg0 + 0x18));
        func_800DBEFC((void*)func_80104130(), 4, (f32*)((u8*)arg0 + 0x28));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808000D4_chcrusher.s")

void func_80800394_chcrusher(Actor* arg0)
{
    func_800BABB8(0, (f32*)((u8*)arg0 + 0x28), NULL, 1.0f, D_80800BF0_chcrusher);
    *(f32*)((u8*)arg0 + 0x24) = 0.3f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808003E4_chcrusher.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800508_chcrusher.s")

void func_808005C0_chcrusher(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808005C8_chcrusher.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800684_chcrusher.s")

extern ActorData D_80800C40_chcrusher;
ActorData* chcrusher_entrypoint_1()
{
    return &D_80800C40_chcrusher;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800734_chcrusher.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_80800838_chcrusher.s")

extern ActorData D_80800CC8_chcrusher;
ActorData* chcrusher_entrypoint_2()
{
    return &D_80800CC8_chcrusher;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusher/func_808008FC_chcrusher.s")

void func_80800A98_chcrusher(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 0.0f, -10.0f, 0.0f);
}

void func_80800ACC_chcrusher(s32 arg0) 
{
}
void func_80800AD4_chcrusher(s32 arg0)
{
    _chswitch_entrypoint_14(arg0,FLAG_4FB_UNK);
}

extern ActorData D_80800D20_chcrusher;
ActorData* chcrusher_entrypoint_3()
{
    return &D_80800D20_chcrusher;
}
extern ActorData D_80800D68_chcrusher;
ActorData* chcrusher_entrypoint_4()
{
    return &D_80800D68_chcrusher;
}
