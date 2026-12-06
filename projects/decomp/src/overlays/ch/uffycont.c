#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EC4CC0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EE4020.h"
#include "gc/newoption.h"
#include "gc/sectionDll.h"
#include "su/baddieaudioloop.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} ChchuffycontEntry;

extern ChchuffycontEntry D_80800B20_chchuffycont[];
extern ChchuffycontEntry D_80800B66_chchuffycont[];
extern s32 D_80800B68_chchuffycont;
extern s32 D_80800B78_chchuffycont;
extern u8 D_8012762C;
extern void _glcutDll_entrypoint_22(u32);

void func_80800000_chchuffycont(Actor*, s32);
s32 func_808001F8_chchuffycont(Actor*, s32, s32);
void func_808002C4_chchuffycont(Actor*);
void func_80800494_chchuffycont(Actor*, OptionState*);
void func_80800540_chchuffycont(Actor*, s32);
void func_80800620_chchuffycont(Actor*, s32);
s32 func_808006A4_chchuffycont(s32);
s32 func_8080070C_chchuffycont(Actor*);
void func_80800A7C_chchuffycont(Actor*);
void func_8080046C_chchuffycont(Actor*, OptionState*);

void func_80800000_chchuffycont(Actor* arg0, s32 arg1)
{
    s32 count;
    OptionState* mem;

    if (arg0->unk70_10 == 5) {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 1);
        func_80090708(0);
        func_8010A828(arg0, 2);
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
    case 2:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xF96, 0xE, arg0->position, 0x42);
        return;
    case 3:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xD80, 0xE, arg0->position, 0x42);
        return;
    case 6:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x12C5, 0xE, arg0->position, 0x42);
        return;
    case 5:
        break;
    default:
        return;
    }
    count = func_8080070C_chchuffycont(arg0);
    _gcnewoption_entrypoint_4(arg0, 1, (u32*)_gcnewoption_entrypoint_35, 0, 0x184B);
    mem = actor_getAdditionalMem(arg0, 1);
    func_80090708(2);
    _gcnewoption_entrypoint_8(mem, (count > 5) ? 5 : count);
    _gcnewoption_entrypoint_9(mem, count);
    _gcnewoption_entrypoint_10(mem, 0);
    func_8080046C_chchuffycont(arg0, mem);
    _gcnewoption_entrypoint_14(mem, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_40(mem, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(mem, 0.1f);
    _gcnewoption_entrypoint_11(mem);
    func_8010A828(arg0, 0xA);
}

void* func_80101080(void);

s32 func_808001F8_chchuffycont(Actor* arg0, s32 arg1, s32 arg2)
{
    OptionState* state;

    switch (arg1) {
    case 0x91:
        arg0->unk64_19 = 1;
        break;
    case 0x20:
        state = func_80101080();
        switch (((s16*)&arg2)[1]) {
        case 3:
            func_80800620_chchuffycont(arg0, ((s16*)&arg2)[0]);
            func_80800000_chchuffycont(arg0, 1);
            return 1;
        case 0:
            func_80800494_chchuffycont(arg0, state);
            return 1;
        case 2:
            func_80800000_chchuffycont(arg0, 1);
            return 1;
        }
        break;
    case 0x2E:
        func_80800000_chchuffycont(arg0, 1);
        return 1;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808002C4_chchuffycont.s")
#else
// NONMATCHING: instruction order of the two if-chain tails and temp registers
void func_808002C4_chchuffycont(Actor* arg0)
{
    func_80800A7C_chchuffycont(arg0);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0x66D) == 0) {
            if (flag_getValue(0x86) == 0) {
                if (func_8010CAC0(arg0->position, 0xFA)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0xFAC, 0xE, (f32*)0, 0x42);
                    flag_setValueTrue(0x66D);
                }
            }
        }
        if (arg0->unk64_19 != 0) {
            if (_subaddiedialog_entrypoint_4(arg0->position, 0x64, 0) != 0) {
                if (flag_getValue(0x86) == 0) {
                    *(u8*)((u8*)arg0 + 0x74) &= ~0x40;
                    func_80800000_chchuffycont(arg0, 2);
                } else if (func_8080070C_chchuffycont(arg0) > 0) {
                    func_80800000_chchuffycont(arg0, 5);
                } else {
                    *(u8*)((u8*)arg0 + 0x74) &= ~0x40;
                    func_80800000_chchuffycont(arg0, 3);
                }
            }
        }
        break;
    case 5:
        _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 1));
        break;
    }
    if (arg0->unk64_19 != 0) {
        *(u8*)((u8*)arg0 + 0x65) &= ~0x8;
    }
}
#endif

void func_80800440_chchuffycont(Actor* arg0)
{
    arg0->scale = 0.5f;
    func_8010A828(arg0, 2);
}

void func_8080046C_chchuffycont(Actor* arg0, OptionState* arg1)
{
    _gcnewoption_entrypoint_32(arg1, 0x42);
}

void func_80800494_chchuffycont(Actor* arg0, OptionState* arg1)
{
    s32 i;
    s32 idx = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            _gcnewoption_entrypoint_12(arg1, idx, i + 0xA);
            _gcnewoption_entrypoint_31(arg1, idx, D_80800B20_chchuffycont[i].unk8);
            idx++;
        }
    }
}

void _glcutDll_entrypoint_0(void);
void _glcutDll_entrypoint_7(u32 arg0);
void _glcutDll_entrypoint_10(u32 arg0);
void _glcutDll_entrypoint_16(void);

void func_80800540_chchuffycont(Actor* arg0, s32 arg1)
{
    ChchuffycontEntry* p;
    s32 i;

    p = &D_80800B20_chchuffycont[arg1];
    if (p->unk0 == 0x12A && flag_getValue(0x171) == 0) {
        func_80800000_chchuffycont(arg0, 6);
        return;
    }
    flag_setValueTrue(p->unk4);
    for (i = 0; i < 7; i++) {
        if (flag_getValue(D_80800B20_chchuffycont[i].unk2) != 0) {
            break;
        }
    }
    if (D_80800B20_chchuffycont[i].unk0 == 0xEC) {
        flag_setValueTrue(0x6E7);
    }
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(D_80800B20_chchuffycont[i].unk0);
    _glcutDll_entrypoint_10(0xD0);
    _glcutDll_entrypoint_22(0x6F);
    _glcutDll_entrypoint_16();
}

void func_80800620_chchuffycont(Actor* arg0, s32 arg1)
{
    s32 i;
    s32 idx = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            if (idx == arg1) {
                func_80800540_chchuffycont(arg0, i);
                break;
            }
            idx++;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/func_808006A4_chchuffycont.s")
#else
// NONMATCHING: register choice, frame size (40 vs 32) and final move v0 placement
s32 func_808006A4_chchuffycont(s32 arg0)
{
    ChchuffycontEntry* p = &D_80800B20_chchuffycont[arg0];

    return (p->unk6 == -1 || flag_getValue(p->unk6) != 0) && (flag_getValue(p->unk2) == 0);
}
#endif

s32 func_8080070C_chchuffycont(Actor* arg0)
{
    s32 count = 0;
    s32 i = 0;

    for (i = 0; i != 7; i++) {
        if (func_808006A4_chchuffycont(i)) {
            count++;
        }
    }
    return count;
}

void func_80800768_chchuffycont(Actor* arg0, void* arg1)
{
    void* mem;

    if (func_800EB854() == 3) {
        mem = actor_getAdditionalMem(arg0, 1);
        if (mem != 0) {
            _gcnewoption_entrypoint_1(mem, arg1);
        }
    } else {
        func_80101870(arg0, arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_0.s")
#else
// NONMATCHING: register choice, frame size (40 vs 32) and branch-likely loop entry
s32 chchuffycont_entrypoint_0(MapId* arg0, s32* arg1)
{
    MapId map;
    ChchuffycontEntry* p;

    if (map_getCurrent() == MAP_D0_CHUFFYS_CAB) {
        p = D_80800B20_chchuffycont;
        do {
            if (flag_getValue(p->unk2) != 0) {
                break;
            }
            p++;
        } while (p != D_80800B66_chchuffycont);
        *arg0 = p->unk0;
        *arg1 = 2;
        if (flag_getValue(0x66B) != 0) {
            func_800A7A5C();
        } else if (_gcsectionDll_entrypoint_4(*arg0) != _gcsectionDll_entrypoint_4(0xD0)) {
            func_800A8230();
        }
        flag_setValue(0x66B, 0);
        return 1;
    }
    map = map_getCurrent();
    p = D_80800B20_chchuffycont;
    do {
        if (p->unk0 == map) {
            break;
        }
        p++;
    } while (p != D_80800B66_chchuffycont);
    if (flag_getValue(p->unk2) == 0) {
        return 0;
    }
    *arg0 = MAP_D0_CHUFFYS_CAB;
    *arg1 = 1;
    if (_gcsectionDll_entrypoint_4(MAP_D0_CHUFFYS_CAB) != D_8012762C) {
        func_800A8230();
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_1.s")
#else
// NONMATCHING: register choice, frame size (40 vs 32), spill and branch-likely
s32 chchuffycont_entrypoint_1(MapId* arg0, s32* arg1)
{
    s32 cur = map_getCurrent();
    s32 ret = 0;
    ChchuffycontEntry* p;

    if (cur == 0x121) {
        if (flag_getValue(0x95) == 0) {
            *arg0 = 0xD7;
            *arg1 = 3;
        } else {
            p = D_80800B20_chchuffycont;
            do {
                if (flag_getValue(p->unk2) != 0) {
                    break;
                }
                p++;
            } while (p != D_80800B66_chchuffycont);
            *arg0 = p->unk0;
            *arg1 = 3;
        }
        if (_gcsectionDll_entrypoint_4(*arg0) != _gcsectionDll_entrypoint_4(0x121)) {
            func_800A8230();
        }
        ret = 1;
    } else {
        p = D_80800B20_chchuffycont;
        do {
            if (p->unk0 == cur) {
                break;
            }
            p++;
        } while (p != D_80800B66_chchuffycont);
        if (flag_getValue(p->unk2) == 0) {
            if (cur != 0xD7) {
                return 0;
            }
            if (flag_getValue(0x95) != 0) {
                return 0;
            }
        }
        *arg0 = 0x121;
        *arg1 = 1;
        ret = 1;
        if (_gcsectionDll_entrypoint_4(0x121) != D_8012762C) {
            func_800A8230();
        }
    }
    return ret;
}
#endif

void func_80800A7C_chchuffycont(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, (f32*)&D_80800B78_chchuffycont, 1, (u32*)&D_80800B68_chchuffycont);
}

extern ActorData D_80800B84_chchuffycont;
ActorData* chchuffycont_entrypoint_2()
{
    return &D_80800B84_chchuffycont;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffycont/chchuffycont_entrypoint_3.s")
#else
// NONMATCHING: register choice and setup scheduling (s0/v0 for the D_80800B20 base, sw ra placement)
void chchuffycont_entrypoint_3(void)
{
    ChchuffycontEntry* p;

    for (p = D_80800B20_chchuffycont; p != D_80800B66_chchuffycont; p++) {
        if (flag_getValue(p->unk2) != 0) {
            break;
        }
    }
    _gcsectionDll_entrypoint_4(p->unk0);
}
#endif