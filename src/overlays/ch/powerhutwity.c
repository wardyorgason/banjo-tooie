#include "common.h"

extern ActorData D_80800B28_chpowerhutwitchy;
extern s32 D_80800B00_chpowerhutwitchy;
extern s32 D_80800B14_chpowerhutwitchy;

void _chpowerhut_entrypoint_0(Actor*, s32*);
void* actor_getAdditionalMem(Actor*, u32);
s32 map_getCurrent(void);
s32 func_800BEA88(s32);
void _idworldmake_entrypoint_1(s32, s32, s32, s32);

ActorData* chpowerhutwitchy_entrypoint_0()
{
    return &D_80800B28_chpowerhutwitchy;
}
extern ActorData D_80800B70_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_1()
{
    return &D_80800B70_chpowerhutwitchy;
}
extern ActorData D_80800BB8_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_2()
{
    return &D_80800BB8_chpowerhutwitchy;
}
extern ActorData D_80800C00_chpowerhutwitchy;
ActorData* chpowerhutwitchy_entrypoint_3()
{
    return &D_80800C00_chpowerhutwitchy;
}
void func_80800030_chpowerhutwitchy(Actor* arg0)
{
    _chpowerhut_entrypoint_0(arg0, &D_80800B00_chpowerhutwitchy);
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800068_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800168_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_8080024C_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/chpowerhutwitchy_entrypoint_4.s")

void func_808005C8_chpowerhutwitchy(Actor* arg0)
{
    _chpowerhut_entrypoint_0(arg0, &D_80800B14_chpowerhutwitchy);
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18) = 0;
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x19) = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800610_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_8080073C_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800890_chpowerhutwitchy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/chpowerhutwitchy_entrypoint_5.s")

void func_808009FC_chpowerhutwitchy(Actor* arg0)
{
    s32 temp;

    if (map_getCurrent() == 0xD6)
    {
        temp = func_800BEA88(0);
        _idworldmake_entrypoint_1(temp, 0x89D, 4, 1);
    }
    *(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x19) = 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhutwity/func_80800A58_chpowerhutwitchy.s")
