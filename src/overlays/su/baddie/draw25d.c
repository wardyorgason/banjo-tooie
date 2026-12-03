#include "common.h"

extern void func_800E24C0(s32);
extern void func_800E249C(s32);
extern s32 func_800D2F20(void);
extern ActorData* actor_getActorData(Actor*);

void subaddiedraw25d_entrypoint_0(Actor* arg0)
{
    arg0->unk7C_12 = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/draw25d/subaddiedraw25d_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/draw25d/subaddiedraw25d_entrypoint_2.s")

void subaddiedraw25d_entrypoint_3(Actor* arg0)
{
    u16 temp_v0;

    func_800E24C0((*(u32*)((u8*)arg0 + 0x70) << 11) >> 31);
    temp_v0 = actor_getActorData(arg0)->unk1A;
    if (temp_v0 != 0) {
        func_800E249C(temp_v0);
    } else if (!(*(u32*)((u8*)arg0->unk0 + 0x10) & 1)) {
        func_800E249C(func_800D2F20());
    }
}
