#include "common.h"
#include "ch/doormake.h"
#include "su/baddiedialog.h"
#include "core2/1E78170.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"

extern ActorData D_808003A0_chtemplelobbydoor;
void func_808000E4_chtemplelobbydoor();
ActorData* chtemplelobbydoor_entrypoint_0()
{
    return &D_808003A0_chtemplelobbydoor;
}
void func_8080000C_chtemplelobbydoor(Actor *arg0) {
    s32 x;
    s32 y;

    if (func_800EA090() == 1) {
        x = func_800D035C(5) < 0x14;
        y = character_getTransform(0);
        if (x || (y ^ 1)) {
            func_80101FDC(arg0, 1);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 180.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000B4_chtemplelobbydoor(s32 arg0) 
{
}
void func_808000BC_chtemplelobbydoor(s32 arg0)
{
    func_808000E4_chtemplelobbydoor();
    _chdoor_entrypoint_0(arg0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/lobbydoor/func_808000E4_chtemplelobbydoor.s")
#else
// NONMATCHING: lui v0/addiu base + one li for both stores; original shares one `lui at` and builds 0xF39 twice
typedef struct {
    s16 unk0;
    s16 unk2;
} ChtemplelobbydoorUnk808003EC;

extern s32 D_808003E8_chtemplelobbydoor;
extern ChtemplelobbydoorUnk808003EC D_808003EC_chtemplelobbydoor;

void func_808000E4_chtemplelobbydoor(Actor *arg0)
{
    if (ability_getValue(0x15)) {
        D_808003EC_chtemplelobbydoor.unk0 = 0xF39;
        D_808003EC_chtemplelobbydoor.unk2 = 0xF39;
    }
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_808003E8_chtemplelobbydoor);
}
#endif

extern void _bsfirstp_entrypoint_18();
extern u32 character_getActiveIndex(void);
extern void func_800F49D4(s32, void*, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800C9CD0(f32, Unk80132ED0*, u32, u32, f32*, s16);
extern void _capod_entrypoint_14(void);
extern s32 _chdoor_entrypoint_1(Actor*, s32, s32);

void func_80800134_chtemplelobbydoor(Actor *arg0, s32 arg1)
{
    u8 *temp;

    temp = actor_getAdditionalMem(arg0, 0);
    *temp = 0;
    switch (func_800EA090()) {
    case 1:
        if (!ability_getValue(ABILITY_15_BREEGULL_BLASTER)) {
            break;
        }
        if (func_8009E958() != 1) {
            break;
        }
        if (func_800DA9E4(0x6B8, 1)) {
            break;
        }
        *temp = 1;
        _capod_entrypoint_13(arg0->unk0, 0, 3, 0x2020);
        func_800F49D4(character_getActiveIndex(), _bsfirstp_entrypoint_18, 0);
        break;
    case 2:
        if (flag_getValue(0x36F)) {
            break;
        }
        func_800C9CD0(0.8f, arg0->unk0, 0xF50, 2, 0, 0xB2);
        _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2020);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/lobbydoor/func_80800248_chtemplelobbydoor.s")
#else
// NONMATCHING: case-block layout and branch-likely (beql) vs plain beq for the 0x77 case; same calls, constants and arithmetic
s32 func_80800248_chtemplelobbydoor(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *temp;

    temp = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        if (*(s16 *)&arg2 == 0xF39) {
            event_sendToActor(arg0, 7, 0);
            return 1;
        }
        if (*(s16 *)&arg2 == 0xF50) {
            func_800F7B9C(character_getActiveIndex(), 0x73);
            func_800F7F98(character_getActiveIndex(), 0);
            _capod_entrypoint_14();
            func_800F7B9C(character_getActiveIndex(), 0x99);
            return 1;
        }
        break;
    case 0x49:
        func_80800134_chtemplelobbydoor(arg0, arg2);
        return 1;
    case 0x77:
        break;
    default:
        return _chdoor_entrypoint_1(arg0, arg1, arg2);
    }
    if (*temp == 1) {
        *temp = 0;
        func_800F7B9C(arg2, 0x73);
        _capod_entrypoint_14();
        func_800F7B9C(character_getActiveIndex(), 0x99);
        return 1;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}
#endif

