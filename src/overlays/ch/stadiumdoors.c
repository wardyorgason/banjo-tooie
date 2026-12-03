#include "common.h"

s32 flag_getValue(s32);
void _gcfrontend_entrypoint_9(s32);
void _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
s32 func_80102CF4(Actor*, f32);
void func_80102B2C(Actor*, f32);
void func_800C4140(u32, f32*, u32);
extern s32 D_80800270_chstadiumdoors;

void func_80800000_chstadiumdoors(Actor* arg0)
{
    switch ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) {
    case 0x33:
        if (flag_getValue(0x576) != 0) {
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
            arg0->rotation[1] = -85.0f;
            _gcfrontend_entrypoint_9(0x60);
        }
        break;
    case 0x34:
        if (flag_getValue(0x5E) != 0) {
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
            arg0->rotation[1] = -85.0f;
            _gcfrontend_entrypoint_9(0x61);
        }
        break;
    case 0x35:
        if (flag_getValue(0x5F) != 0) {
            *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
            arg0->rotation[1] = -85.0f;
            _gcfrontend_entrypoint_9(0x62);
        }
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stadiumdoors/func_808000FC_chstadiumdoors.s")

extern ActorData D_80800280_chstadiumdoors;
ActorData* chstadiumdoors_entrypoint_0()
{
    return &D_80800280_chstadiumdoors;
}
