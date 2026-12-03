#include "common.h"

extern s32 timer_reachedZero(f32 *);
extern void func_80101FDC(Actor *, u32);
extern void func_808000FC_chhotfloorsmoke(Actor *);
extern s32 map_getCurrent(void);

extern ActorData D_808002D0_chhotfloorsmoke;
ActorData* chhotfloorsmoke_entrypoint_0()
{
    return &D_808002D0_chhotfloorsmoke;
}

void func_8080000C_chhotfloorsmoke(Actor *arg0)
{
    s32 map;

    arg0->unk64_20 = 1;
    map = map_getCurrent();
    if (map != 0xD1) {
        if (map != 0x12B) {
            arg0->unk6C_0 = 0;
        } else {
            arg0->unk64_20 = 0;
            arg0->unk6C_0 = 2;
        }
    } else {
        arg0->unk6C_0 = 1;
    }
}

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
