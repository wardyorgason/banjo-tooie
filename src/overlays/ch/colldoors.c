#include "common.h"

extern s32 flag_getValue(GameFlag);

void func_80800000_chcolldoors(Actor* arg0)
{
    s32 flag;

    switch (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) {
        case 0x33:
            flag = flag_getValue(0x577);
            break;
        case 0x34:
            flag = flag_getValue(0x368);
            break;
        case 0x35:
            flag = flag_getValue(0x369);
            break;
    }
    if (flag != 0) {
        *(f32*)((u8*)arg0 + 8) += 250.0f;
        *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/colldoors/func_808000B8_chcolldoors.s")

extern ActorData D_80800280_chcolldoors;
ActorData* chcolldoors_entrypoint_0()
{
    return &D_80800280_chcolldoors;
}
