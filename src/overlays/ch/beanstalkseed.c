#include "common.h"

s32 flag_getValue(s32);
void func_800FFA88(Unk80132ED0 *);

void func_80800000_chbeanstalkseed(Actor *arg0) {
    if (flag_getValue(arg0->unk74_7 + 0x33D)) {
        func_800FFA88(arg0->unk0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_8080003C_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_8080026C_chbeanstalkseed.s")

extern ActorData D_80800C00_chbeanstalkseed;
ActorData* chbeanstalkseed_entrypoint_0()
{
    return &D_80800C00_chbeanstalkseed;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800328_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_808003D8_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800804_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800950_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800A0C_chbeanstalkseed.s")

extern ActorData D_80800C54_chbeanstalkseed;
ActorData* chbeanstalkseed_entrypoint_1()
{
    return &D_80800C54_chbeanstalkseed;
}
