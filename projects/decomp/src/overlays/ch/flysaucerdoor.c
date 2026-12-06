#include "ch/flysaucerdoor.h"

extern ActorData D_80800160_chflysaucerdoor;
ActorData* chflysaucerdoor_entrypoint_0()
{
    return &D_80800160_chflysaucerdoor;
}
extern ActorData D_808001A8_chflysaucerdoor;
ActorData* chflysaucerdoor_entrypoint_1()
{
    return &D_808001A8_chflysaucerdoor;
}
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_14(void);
void _glcutDll_entrypoint_6(u32, u32);
void _glcutDll_entrypoint_17();
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 event_sendToActorsOfType(s32 propId, s32 eventId, s32);

void func_80800018_chflysaucerdoor(Actor *arg0)
{
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, 300.0f, 0x45, 8);
    _chdoormake_entrypoint_5(arg0, 3.5f);
    _chdoormake_entrypoint_8(arg0, 0x10);
}

s32 func_8080006C_chflysaucerdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 7:
        if (!func_800DA9E4(0xB3, 1))
        {
            _glcutDll_entrypoint_6(0xD6, 0x25);
            _capod_entrypoint_13(arg0->unk0, NULL, 3, 0x830);
            _subaddieDll_entrypoint_4(arg0, 1);
        }
        return event_sendToActorsOfType(0x30C, arg1, arg2);
    case 0xB:
        _glcutDll_entrypoint_17();
        if (flag_getValue(0x91))
        {
            _glcutDll_entrypoint_6(0xCA, 0x16);
            return 3;
        }
        _capod_entrypoint_14();
        return 4;
    }
    return 0;
}

void func_80800140_chflysaucerdoor(s32 arg0)
{
    _chswitch_entrypoint_14(arg0,FLAG0_008_UNK);
}

