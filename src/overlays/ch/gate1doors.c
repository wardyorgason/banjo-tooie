#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gate1doors/func_80800000_chgate1doors.s")

s32 flag_getValue(s32);
s32 actor_disableCollision(Actor*);
void func_80101FDC(Actor*, u32);
Actor* _subaddiefind_entrypoint_0(f32*, s32 propId, s32, s32);

void func_808000A4_chgate1doors(Actor *arg0)
{
    Actor *other;

    if (flag_getValue(0xB1)) {
        arg0->rotation[1] = 90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, 0x129, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gate1doors/func_80800128_chgate1doors.s")

void func_808002B0_chgate1doors(Actor *arg0)
{
    Actor *other;

    if (flag_getValue(0xB1)) {
        arg0->rotation[1] = -90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, 0x128, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gate1doors/func_80800334_chgate1doors.s")

extern ActorData D_808004B8_chgate1doors;
ActorData* chgate1doors_entrypoint_0()
{
    return &D_808004B8_chgate1doors;
}
extern ActorData D_80800500_chgate1doors;
ActorData* chgate1doors_entrypoint_1()
{
    return &D_80800500_chgate1doors;
}
