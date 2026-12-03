#include "common.h"

extern ActorData D_80800708_chboxingglove;
ActorData* chboxingglove_entrypoint_0()
{
    return &D_80800708_chboxingglove;
}
extern ActorData D_80800750_chboxingglove;
ActorData* chboxingglove_entrypoint_1()
{
    return &D_80800750_chboxingglove;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800018_chboxingglove.s")

#include "su/baddiefind.h"

void func_80800168_chboxingglove(Actor* arg0)
{
    Actor* other;
    s32 sp18;

    arg0->unk58 = 1.0f;
    *(f32*)((u8*)arg0 + 0x28) = arg0->position[1];
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    other = _subaddiefind_entrypoint_2(0x36E, (s32)&sp18);
    arg0->unk3C = other->unk0;
    other->unk3C = arg0->unk0;
    func_80800630_chboxingglove(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808001CC_chboxingglove.s")

void func_808002AC_chboxingglove(Actor* arg0)
{
    f32 y = arg0->position[1];

    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    arg0->position[1] = y - 70.0f;
    *(f32*)((u8*)arg0 + 0x28) = y;
    arg0->unk58 = 1.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_808002E0_chboxingglove.s")

#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"

s32 func_808004F8_chboxingglove(Actor* arg0)
{
    if (flag_getValue(0)) {
        actor_mark_delete(arg0);
        func_800FFA88(arg0->unk3C);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800544_chboxingglove.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boxingglove/func_80800630_chboxingglove.s")
