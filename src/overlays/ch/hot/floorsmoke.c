#include "common.h"

extern s32 timer_reachedZero(f32 *);
extern void func_80101FDC(Actor *, u32);
extern void func_808000FC_chhotfloorsmoke(Actor *);

extern ActorData D_808002D0_chhotfloorsmoke;
ActorData* chhotfloorsmoke_entrypoint_0()
{
    return &D_808002D0_chhotfloorsmoke;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/floorsmoke/func_8080000C_chhotfloorsmoke.s")

void func_80800090_chhotfloorsmoke(Actor *arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        func_808000FC_chhotfloorsmoke(arg0);
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/floorsmoke/func_808000FC_chhotfloorsmoke.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hot/floorsmoke/func_808001E8_chhotfloorsmoke.s")
