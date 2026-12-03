#include "common.h"

s32 flag_getValue(s32);
void func_800FFA88(Unk80132ED0 *);

void func_80800000_chbeanstalkseed(Actor *arg0) {
    if (flag_getValue(arg0->unk74_7 + 0x33D)) {
        func_800FFA88(arg0->unk0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_8080003C_chbeanstalkseed.s")

void flag_setValueTrue(s32);
void func_800FC6B0(u32);
void inventory_incrementValue(s32);
u32 character_getActiveIndex(void);
s32 character_getTransform(s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);

s32 func_8080026C_chbeanstalkseed(Actor *arg0, s32 arg1, f32 arg2) {
    if (arg1 == 0x3E) {
        flag_setValueTrue(arg0->unk74_7 + 0x33D);
        func_800FC6B0(0);
        inventory_incrementValue(0x50);
        if (!flag_getValue(0x6BE)) {
            if (character_getTransform(character_getActiveIndex()) == 1) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1430, 6, arg0->position, 0xC);
                flag_setValueTrue(0x6BE);
            }
        }
        func_800FFA88(arg0->unk0);
        return 1;
    }
    return 0;
}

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
