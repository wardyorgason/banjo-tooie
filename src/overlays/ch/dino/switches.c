#include "common.h"

void func_801032B0(Actor*, s32, s32);
void func_80103140(Actor*, u32, u16);
typedef struct {
    u16 unk0;
    u8 pad[0x12];
} DinoSwitchEntry;

extern DinoSwitchEntry D_80800B28_chdinoswitches[];
extern DinoSwitchEntry D_80800B2C_chdinoswitches[];
extern DinoSwitchEntry D_80800B22_chdinoswitches[];
s32 func_80800108_chdinoswitches(Actor*);
s32 flag_getValue(s32);
void func_80102424(Actor*, s32);
void func_80101EE4(Actor*, f32);
s32 actor_disableCollision(Actor*);
void func_80109EEC(Actor*, s32);

extern ActorData D_80800C30_chdinoswitches;
ActorData* chdinoswitches_entrypoint_0()
{
    return &D_80800C30_chdinoswitches;
}
extern ActorData D_80800C78_chdinoswitches;
ActorData* chdinoswitches_entrypoint_1()
{
    return &D_80800C78_chdinoswitches;
}
extern ActorData D_80800CC0_chdinoswitches;
ActorData* chdinoswitches_entrypoint_2()
{
    return &D_80800CC0_chdinoswitches;
}
extern ActorData D_80800D08_chdinoswitches;
ActorData* chdinoswitches_entrypoint_3()
{
    return &D_80800D08_chdinoswitches;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_80800030_chdinoswitches.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_80800108_chdinoswitches.s")

void func_80800270_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = arg0->actorData[0];
    func_801032B0(arg0, D_80800B28_chdinoswitches[idx].unk0, *(u16*)((u8*)arg0->unk0 + 0x16));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808002B0_chdinoswitches.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808003E8_chdinoswitches.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/chdinoswitches_entrypoint_4.s")

void func_80800714_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = func_80800108_chdinoswitches(arg0);
    arg0->actorData[0] = idx;
    if (flag_getValue(D_80800B22_chdinoswitches[idx].unk0)) {
        func_80102424(arg0, 3);
        func_80101EE4(arg0, 0.3f);
        actor_disableCollision(arg0);
    }
    if (arg0->actorData[0] == 3) {
        func_80109EEC(arg0, 0x44);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808007A0_chdinoswitches.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_80800848_chdinoswitches.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/switches/func_808008F0_chdinoswitches.s")

void func_80800A48_chdinoswitches(Actor* arg0)
{
    s32 idx;

    idx = arg0->actorData[0];
    func_80103140(arg0, D_80800B2C_chdinoswitches[idx].unk0, *(u16*)((u8*)arg0->unk0 + 0x16));
}

s32 _glcutDll_entrypoint_19(u32);
void _glcutDll_entrypoint_17();
s32 _chdoor_entrypoint_1(Actor*, s32, s32);

s32 func_80800A88_chdinoswitches(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            if (arg0->actorData[0] == 4 && arg2 == 0x23) {
                if (_glcutDll_entrypoint_19(0x37)) {
                    _glcutDll_entrypoint_17();
                }
            }
            return 3;
        case 0x95:
            func_80800A48_chdinoswitches(arg0);
            break;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
