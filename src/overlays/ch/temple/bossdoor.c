#include "common.h"

extern ActorData D_808001C0_chtemplebossdoor;
ActorData* chtemplebossdoor_entrypoint_0()
{
    return &D_808001C0_chtemplebossdoor;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/bossdoor/func_8080000C_chtemplebossdoor.s")

void _chdoor_entrypoint_1(Actor*, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _capod_entrypoint_14(void);
void func_800FFA88(Unk80132ED0*);
void func_80108BD4(Actor*, s32);

s32 func_808000E8_chtemplebossdoor(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 val;
    s32 mode;

    switch (arg1) {
    case 7:
        val = ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32;
        if (arg2 != val) {
            return 0;
        }
        if (val != 0) {
            mode = 0xF3B;
        } else {
            mode = 0xF3A;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, mode, 0x106, arg0->position, 0xB2);
        break;
    case 0x2E:
        func_80108BD4(arg0, 0);
        return 1;
    case 0x59:
        _capod_entrypoint_14();
        func_800FFA88(arg0->unk0);
        return 1;
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}
