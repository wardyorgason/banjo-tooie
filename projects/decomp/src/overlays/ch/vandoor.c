#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE4020.h"
#include "core2/1EE5DF0.h"
#include "core2/1EC9740.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefind.h"

void func_8080000C_chvandoor(Actor*);
void func_80800104_chvandoor(Actor*);
s32 func_80800280_chvandoor(Actor*, s32, s32);
void func_80800388_chvandoor(Actor*, s32);
s32 func_8080044C_chvandoor(Actor*);

void _subaddieDll_entrypoint_0(Actor*);

extern ActorData D_80800640_chvandoor;
extern u32 D_80800688_chvandoor;
extern Actor* B_80800690_chvandoor[];
extern Actor* B_80800694_chvandoor[];
ActorData* chvandoor_entrypoint_0()
{
    return &D_80800640_chvandoor;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/vandoor/func_8080000C_chvandoor.s")
#else
// NONMATCHING: frame 8 bytes too big and stack slots shifted (same instructions)
void func_8080000C_chvandoor(Actor* arg0)
{
    f32* pos;
    s32 flag;

    pos = arg0->position;
    flag = (s32)(((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) + 0xA08);
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), pos);
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), pos);
    *(f32*)((u8*)arg0 + 0x2C) = *(f32*)((u8*)arg0 + 0x38) * 300.0f + *(f32*)((u8*)arg0 + 0x2C);
    *(s32*)((u8*)arg0 + 0x50) = flag;
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x8000)) {
        flag_setValueFalse(flag);
    }
    if (flag_getValue(flag)) {
        func_80800388_chvandoor(arg0, 3);
        ml_vec3f_copy(pos, (f32*)((u8*)arg0 + 0x28));
    } else {
        func_80800388_chvandoor(arg0, 1);
    }
    func_8010A800(arg0, 0);
    if (map_getCurrent() == 0xE7) {
        _subaddieDll_entrypoint_0(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/vandoor/func_80800104_chvandoor.s")
#else
// NONMATCHING: spill slots shifted (frame size correct, same instructions)
void func_80800104_chvandoor(Actor* arg0)
{
    f32* dst;
    s32 ret;
    s32 arg2v;

    dst = (f32*)((u8*)arg0 + 0x04);
    arg2v = 0;
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        break;
    case 2:
        ret = timer_reachedZero((f32*)((u8*)arg0 + 0x58));
        func_800EFE50(dst, (f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 0x28),
            ml_map_f(*(f32*)((u8*)arg0 + 0x58), 0.0f, 2.0f, 1.0f, 0.0f));
        if (ret) {
            func_80800388_chvandoor(arg0, 3);
        }
        arg2v = (u32)ret < 1;
        break;
    case 3:
        if (func_8080044C_chvandoor(arg0)) {
            event_sendToActorsOfType(0x3CC, 8, (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7));
        }
        break;
    case 4:
        ret = timer_reachedZero((f32*)((u8*)arg0 + 0x58));
        func_800EFE50(dst, (f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 0x28),
            ml_map_f(*(f32*)((u8*)arg0 + 0x58), 0.0f, 2.0f, 0.0f, 1.0f));
        if (ret) {
            func_80800388_chvandoor(arg0, 1);
        }
        arg2v = (u32)ret < 1;
        break;
    }
    _subaddieaudioloop_entrypoint_4(arg0, dst, arg2v, &D_80800688_chvandoor);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/vandoor/func_80800280_chvandoor.s")
#else
// NONMATCHING: actor pointer in a3 (orig) vs a0 (mine); branch-likely differs
s32 func_80800280_chvandoor(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];
    s32 idx;

    if (arg1 == 7) {
        idx = (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7);
        if (arg2 != idx) {
            return 0;
        }
        func_80800388_chvandoor(arg0, 2);
    } else if (arg1 == 8) {
        idx = (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7);
        if (arg2 != idx) {
            return 0;
        }
        func_80800388_chvandoor(arg0, 4);
    } else if (arg1 == 0x19) {
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1) {
            character_getCoords(arg2, sp1C);
            if (ml_vec3f_distance_sq(sp1C, arg0->position) < 250000.0f) {
                event_sendToActorsOfType(0x3CC, 7, (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7));
            }
        }
    } else {
        return 0;
    }
    return 1;
}
#endif

void func_80800388_chvandoor(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 1:
        func_80103110(arg0, 0);
        flag_setValueFalse(*(u32*)((u8*)arg0 + 0x50));
        break;
    case 2:
        func_80103110(arg0, 1);
        arg0->unk58 = 2.0f;
        flag_setValueTrue(*(u32*)((u8*)arg0 + 0x50));
        break;
    case 3:
        func_80103110(arg0, 1);
        break;
    case 4:
        arg0->unk58 = 2.0f;
        break;
    }
}

s32 func_8080044C_chvandoor(Actor* arg0);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/vandoor/func_8080044C_chvandoor.s")
#else
// NONMATCHING: frame 8 bytes bigger, one delay-slot reorder, bound symbol B_80800690+4 vs B_80800694, .rodata vs R_ label
s32 func_8080044C_chvandoor(Actor* arg0)
{
    f32 sp64[3];
    f32 sp5C[3];
    s32 count;
    s32 i;
    s32 j;
    Actor* cur;
    Actor* tmp;
    s32 idx;

    count = 0;
    idx = func_8010D290(0x10000);
    if (idx == -1) {
        return 0;
    }
    character_getCoords(idx, sp64);
    cur = _subaddiefind_entrypoint_2(0x3CC, sp5C);
    if (cur != 0) {
        do {
            if ((s32)((u32)*(u16*)((u8*)cur + 0x76) >> 7) ==
                (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7)) {
                B_80800690_chvandoor[count] = cur;
                count++;
            }
            cur = _subaddiefind_entrypoint_3(0x3CC, sp5C);
        } while (cur != 0);
    }
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && ml_vec3f_distance_sq(B_80800690_chvandoor[j]->position, sp64) <
                                 ml_vec3f_distance_sq(B_80800690_chvandoor[j - 1]->position, sp64);
             j--) {
            tmp = B_80800690_chvandoor[j];
            B_80800690_chvandoor[j] = B_80800690_chvandoor[j - 1];
            B_80800690_chvandoor[j - 1] = tmp;
        }
    }
    if (arg0 != B_80800690_chvandoor[0]) {
        return 0;
    }
    return 2250000.0f < ml_vec3f_distance_sq(B_80800690_chvandoor[0]->position, sp64);
}
#endif

