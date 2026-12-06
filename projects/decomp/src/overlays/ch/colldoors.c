#include "common.h"

extern s32 flag_getValue(GameFlag);
extern void _gcfrontend_entrypoint_9(s32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern f32 time_getDelta(void);
extern u32 D_80800270_chcolldoors[];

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

void func_808000B8_chcolldoors(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1: {
            s32 flag = 0;

            switch (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) {
                case 0x33:
                    flag = flag_getValue(0x577);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x6E);
                    break;
                case 0x34:
                    flag = flag_getValue(0x368);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x6F);
                    break;
                case 0x35:
                    flag = flag_getValue(0x369);
                    arg0->unk58 = 1.5f;
                    _gcfrontend_entrypoint_9(0x70);
                    break;
            }
            if (flag != 0) {
                *(f32*)((u8*)arg0 + 0x1C) = arg0->position[1] + 250.0f;
                *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 8;
            }
            break;
        }
        case 2:
            if (arg0->unk58 <= 0.0f) {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800270_chcolldoors);
                if (arg0->position[1] < *(f32*)((u8*)arg0 + 0x1C)) {
                    arg0->position[1] += 150.0f * time_getDelta();
                } else {
                    *(u8*)((u8*)arg0 + 0x72) = (*(u8*)((u8*)arg0 + 0x72) & 0xFF03) | 0xC;
                }
            } else {
                arg0->unk58 -= time_getDelta();
            }
            break;
    }
}

extern ActorData D_80800280_chcolldoors;
ActorData* chcolldoors_entrypoint_0()
{
    return &D_80800280_chcolldoors;
}
