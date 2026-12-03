#include "common.h"

extern ActorData D_808001C0_chtemplebossdoor;
ActorData* chtemplebossdoor_entrypoint_0()
{
    return &D_808001C0_chtemplebossdoor;
}
void _capod_entrypoint_14(void);
void func_800FFA88(Unk80132ED0*);
void func_80108BD4(Actor*, s32);
void _chdoor_entrypoint_1(Actor*, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
s32 func_800D035C(s16);

void func_8080000C_chtemplebossdoor(Actor* arg0)
{
    s32 limit;
    s32 var_v1;

    var_v1 = 0;
    switch (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32) {
    case 0:
        limit = 10;
        break;
    case 1:
        limit = 20;
        var_v1 = 2;
        break;
    }
    if (func_800D035C(5) < limit) {
        if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 190.0f, 0x40, -1) != 0) {
            _chdoormake_entrypoint_5(arg0, 1.5f);
            _chdoormake_entrypoint_8(arg0, 5);
            _chdoormake_entrypoint_9(arg0, 0, var_v1, 0x30);
        }
    } else {
        func_800FFA88(arg0->unk0);
    }
}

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
