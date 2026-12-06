#include "common.h"

typedef struct {
    s16 unk0[2];
    s16 unk4;
    s16 unk6;
} LobbyDoorDialog;

extern LobbyDoorDialog D_80800238_chminelobbydoor;
extern struct {
    s16 unk0;
    s16 unk2;
} D_8080023C_chminelobbydoor;

s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
s32 func_800EA090(void);
s32 collectable_isSpawned(s32, s32);
u8 func_8009E958(void);
void func_80101FDC(Actor*, u32);
s32 ability_getValue(s32);
s32 _subaddiedialog_entrypoint_7(Actor*, f32*, s32*);
s32 event_sendToActor(Actor*, s32, s32);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);

extern ActorData D_808001F0_chminelobbydoor;
ActorData* chminelobbydoor_entrypoint_0()
{
    return &D_808001F0_chminelobbydoor;
}
void func_8080000C_chminelobbydoor(Actor *arg0)
{
    if (func_800EA090() == 1)
    {
        if (!collectable_isSpawned(0xF, 1) || (func_8009E958() != 1))
        {
            func_80101FDC(arg0, 1);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0, 90.0f, 200.0f, 8, -1))
    {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 0xE);
    }
}

void func_808000A8_chminelobbydoor(s32 arg0)
{
    func_808000D0_chminelobbydoor();
    _chdoor_entrypoint_0(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/lobbydoor/func_808000D0_chminelobbydoor.s")
#else
// NONMATCHING: original shares one lui at for the stores to D_8080023C/D_8080023E and rematerialises 0xFA1; here each store gets its own lui
extern s16 D_8080023E_chminelobbydoor;

int func_808000D0_chminelobbydoor(arg0)
    Actor *arg0;
{
    s32 var_v1;

    var_v1 = ability_getValue(0x15) ? 1 : 0;
    var_v1 += ability_getValue(0x1A) ? 2 : 0;
    switch (var_v1)
    {
    case 0:
        break;
    case 1:
        D_8080023C_chminelobbydoor.unk0 = 0xF9F;
        D_8080023E_chminelobbydoor = 0xFA0;
        break;
    case 2:
        break;
    case 3:
        D_8080023C_chminelobbydoor.unk0 = 0xFA1;
        D_8080023E_chminelobbydoor = 0xFA1;
        break;
    }
    _subaddiedialog_entrypoint_7(arg0, arg0->position, (s32 *)&D_80800238_chminelobbydoor);
}
#endif

s32 func_8080018C_chminelobbydoor(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x2E)
    {
        if (*(s16 *)&arg2 == 0xFA1)
        {
            event_sendToActor(arg0, 7, 0);
            return 1;
        }
        return 1;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
