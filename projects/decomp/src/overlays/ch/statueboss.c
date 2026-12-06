#include "common.h"
#include "su/baddieaudioquick.h"
#include "su/baddieaudioloop.h"
#include "ca/pod.h"
#include "core1/1E2F380.h"
#include "core2/1EBAA10.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE1510.h"
#include "ch/appearfx.h"
#include "su/deflect.h"
#include "ch/exploder.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "core2/1E93440.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "core2/1EB3750.h"
#include "ch/introtext.h"
#include "su/baddiedialog.h"
#include "gc/frontend.h"
#include "core2/1ED68A0.h"
#include "core2/1EA78C0.h"

extern ActorData D_80802748_chstatueboss;
extern s16 D_80802624_chstatueboss[];
extern s16 D_808027D4_chstatueboss[];
extern u8 D_808027E8_chstatueboss[];
extern s32 D_80802790_chstatueboss[];
extern s32 D_808027F8_chstatueboss[];
extern s32 D_80802850_chstatueboss[];

typedef struct {
    /* 0x00 */ s16 unk0[6];
} Unk808025C0_chstatueboss;

extern Unk808025C0_chstatueboss D_808025C0_chstatueboss[];
extern f32 D_80802630_chstatueboss[];
extern f32 D_80802644_chstatueboss[];
extern f32 D_8080264C_chstatueboss[];
extern s32 D_80802668_chstatueboss[];
extern u8 D_8080265C_chstatueboss[];
extern s16 D_808027E0_chstatueboss[];

s32 func_80801694_chstatueboss(Actor*);
s32 func_80103AA0(Unk80132ED0*);
s32 func_800AE0E8(s16);
s32 func_800B2824(s32);
s32 func_800B1F8C(s32, f32*, s32, f32, s32, s32, f32*, f32, s32, s32);
void func_80800BE0_chstatueboss(Actor*);
void func_80800DA8_chstatueboss(Actor*, s32);
void func_80801E24_chstatueboss(Actor*, u32, u32);
void func_808010A0_chstatueboss(Actor*, s32, s32);
void func_80801518_chstatueboss(Actor*, Unk80132ED0*);
void func_80801CA0_chstatueboss(Actor*);
void func_80801320_chstatueboss(Actor*);
void func_80801ECC_chstatueboss(Actor*);
void func_80802144_chstatueboss(Actor*);
void func_80801F74_chstatueboss(Actor*);
void func_808020EC_chstatueboss(Actor*);
void func_80802268_chstatueboss(Actor*);
void func_80801640_chstatueboss(Actor*, s32, s32);
void _chintrotext_entrypoint_2(s32);
s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
void func_800F49A8(s32, s32);
void func_80801E90_chstatueboss(Actor*);
void _gcfrontend_entrypoint_10();
void _gcfrontend_entrypoint_11();
void func_80801C78_chstatueboss(Actor*);
void func_80801A6C_chstatueboss(Actor*, f32);
void func_80801AC4_chstatueboss(Actor*, u32);
void func_80801AF0_chstatueboss(Actor*);
void func_8080232C_chstatueboss(Actor*);
void func_808011B4_chstatueboss(Actor*);
void func_8080124C_chstatueboss(Actor*);
void func_80801804_chstatueboss(Actor*, s32);
void func_80801448_chstatueboss(Actor*);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
f32 func_800F1DF4(f32*, f32*);
void ml_translateAngleDist(f32*, f32, f32);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern void _chbaddiesetup_entrypoint_10();
extern u32 D_808027AC_chstatueboss[];
ActorData* chstatueboss_entrypoint_0()
{
    return &D_80802748_chstatueboss;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_8080000C_chstatueboss.s")
#else
// NONMATCHING: stack slots only (frame 72 vs 64, all spills shifted by 8)
void func_8080000C_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    f32* p2;
    f32* p;
    s32 i;

    if (flag_getValue(0x36F) && !_glcutDll_entrypoint_20()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(arg0);
        return;
    }
    func_80800BE0_chstatueboss(arg0);
    func_80109F08(arg0, 0x41);
    *(s16*)(mem + 0x8A) = 0;
    *(s16*)(mem + 0x88) = *(s16*)(mem + 0x8A);
    p = (f32*)(mem + 0x10C);
    for (i = 0; i < 4; i++) {
        _subaddiemarker_entrypoint_1(arg0, 0x154, i + 0x32, p, 1);
        p += 6;
    }
    p2 = (f32*)(mem + 0xF4);
    _subaddiemarker_entrypoint_1(arg0, 0x320, 0x32, p2, 1);
    _subaddiemarker_entrypoint_1(arg0, 0x320, 0x33, (f32*)(mem + 0x16C), 4);
    idx = character_getActiveIndex();
    if (_glcutDll_entrypoint_20()) {
        for (i = 0; i < 4; i++) {
            func_80801640_chstatueboss(arg0, i, 1);
        }
        func_80102424(arg0, 0x1A);
        return;
    }
    if (!flag_getValue(0x88)) {
        func_800F608C(idx, 1);
        func_800F497C(idx);
        func_800F49A8(idx, 1);
        func_800F49D4(idx, func_8010D5DC, arg0->unk0);
        func_800F4A58(idx, p2, 130.0f);
        mem[0x1CD] = 1;
        _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x20);
        _chintrotext_entrypoint_2(1);
        return;
    }
    for (i = 0; i < 4; i++) {
        func_80801640_chstatueboss(arg0, i, 1);
    }
    func_800F608C(idx, 1);
    func_800F8294(idx, p2);
    func_800F497C(idx);
    func_80800DA8_chstatueboss(arg0, 6);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0xF41, 6, arg0->position, 0xB2);
    func_80108B04(arg0, 3);
    func_80108B04(arg0, 4);
    mem[0x1CC] = 1;
    mem[0x1CD] = 1;
    _capod_entrypoint_13(arg0->unk0, NULL, 0x12, 0x30);
    func_800FDC28(1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80800298_chstatueboss.s")
#else
// NONMATCHING: stack slots (frame 104 vs 96, pos local slot), final if/else-if branch sense and a sp50 reload, jtbl rodata label
void func_80800298_chstatueboss(Actor* arg0)
{
    u8* mem;
    f32* pos;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    f32 sp44[3];
    f32 sp38[3];

    mem = actor_getAdditionalMem(arg0, 0);
    pos = arg0->position;
    sp58 = 0;
    sp54 = 0;
    sp50 = 0;
    _sudeflect_entrypoint_1(pos, 400.0f, -100.0f, 550.0f, 2);
    if ((s32)((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) >= 7) {
        func_800D2498(0xF3, 0x10 - *(s16*)(mem + 0x8A), 0);
    }
    if (!collectable_isCollected(1, 1)) {
        if (_subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, sp44)) {
            if (sp44[1] < arg0->position[1]) {
                sp44[1] = arg0->position[1];
            }
            func_800D1254(1, 1, sp44);
        }
    }
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        if (!flag_getValue(0x6AD)) {
            if (!mem[0x1D0]) {
                mem[0x1D0] = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xF43, 0x44, pos, 0xB2);
            }
        }
        if (mem[0x1CF] && mem[0x1CE]) {
            func_800F82D4(character_getActiveIndex(), 0);
            func_80800DA8_chstatueboss(arg0, 2);
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.1f)) {
            func_80801C78_chstatueboss(arg0);
        }
        func_80801A6C_chstatueboss(arg0, 0.35f);
        if (func_80101DDC(arg0)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF33, 6, pos, 0xB2);
            func_80800DA8_chstatueboss(arg0, 4);
        }
        break;
    case 5:
        if (_subaddieaudioquick_entrypoint_4(arg0, pos, (u32*)D_80802790_chstatueboss, (u32*)D_808027AC_chstatueboss)) {
            func_800E15CC(0, 10.0f, 0.8f);
            func_80018820(0, 2.0f, 0.25f);
        }
        sp50 = func_80102320(arg0, 0.6f, 0.99f);
        func_80801AC4_chstatueboss(arg0, sp50);
        if (func_80101DDC(arg0)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF34, 6, pos, 0xB2);
            func_80800DA8_chstatueboss(arg0, 6);
        }
        break;
    case 4:
    case 6:
    case 23:
        func_80801AF0_chstatueboss(arg0);
        break;
    case 7:
        if (_subaddieskeleton_entrypoint_0(arg0, 0x2D, sp38)) {
            ml_translateAngleDist(sp38, func_800F1DF4(sp38, pos), 120.0f);
            _sudeflect_entrypoint_0(sp38, 0, 250.0f, 2);
        }
        if (_subaddieskeleton_entrypoint_0(arg0, 0x2C, sp38)) {
            ml_translateAngleDist(sp38, func_800F1DF4(sp38, pos), 120.0f);
            _sudeflect_entrypoint_0(sp38, 0, 250.0f, 2);
        }
        sp54 = 1;
        sp58 = 1;
        break;
    case 8:
        func_80801A6C_chstatueboss(arg0, 0.65f);
        if (func_80101DDC(arg0)) {
            func_80800DA8_chstatueboss(arg0, 9);
        }
        break;
    case 9:
        func_80801AF0_chstatueboss(arg0);
        sp54 = 2;
        if (!_subaddiefind_entrypoint_2(0x112, 0)) {
            func_80801C78_chstatueboss(arg0);
            func_80800DA8_chstatueboss(arg0, 0xB);
        }
        break;
    case 11:
        sp54 = 1;
        sp58 = 1;
        break;
    case 12:
        func_80801A6C_chstatueboss(arg0, 0.7f);
        if (func_80101DDC(arg0)) {
            func_80800DA8_chstatueboss(arg0, 0xD);
        }
        break;
    case 13:
        func_80801AF0_chstatueboss(arg0);
        sp54 = 2;
        if (!_subaddiefind_entrypoint_2(0x112, 0)) {
            func_80801C78_chstatueboss(arg0);
            func_80800DA8_chstatueboss(arg0, 0xF);
        }
        break;
    case 15:
        sp54 = 1;
        sp58 = 1;
        break;
    case 16:
        func_80801A6C_chstatueboss(arg0, 0.7f);
        if (func_80101DDC(arg0)) {
            func_80800DA8_chstatueboss(arg0, 0x11);
        }
        break;
    case 17:
        func_80801AF0_chstatueboss(arg0);
        sp54 = 2;
        if (!_subaddiefind_entrypoint_2(0x112, 0)) {
            func_80801C78_chstatueboss(arg0);
            func_80800DA8_chstatueboss(arg0, 0x13);
        }
        break;
    case 19:
        sp54 = 1;
        sp58 = 1;
        break;
    case 20:
        func_80801A6C_chstatueboss(arg0, 0.85f);
        if (func_80101DDC(arg0)) {
            func_80800DA8_chstatueboss(arg0, 0x15);
        }
        break;
    case 21:
        func_8080232C_chstatueboss(arg0);
        func_80801AF0_chstatueboss(arg0);
        sp54 = 2;
        if (!_subaddiefind_entrypoint_2(0x112, 0)) {
            func_80800DA8_chstatueboss(arg0, 0x17);
        }
        break;
    case 24:
        func_8080232C_chstatueboss(arg0);
        if (func_800CEAD0(0)) {
            func_800E15CC(0, 30.0f, 0.8f);
            func_80018820(0, 3.0f, 0.25f);
            _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 5, ((s32*)arg0->position)[0], ((s32*)arg0->position)[1], ((s32*)arg0->position)[2], *(s32*)((u8*)arg0 + 0x48));
            _chexploder_entrypoint_5(arg0, 0x7CC, pos, *(f32*)(mem + 0x80), arg0->scale, 0);
            func_80108B04(arg0, 2);
            flag_setValueTrue(0x36F);
            func_800FDC28(0);
        }
        break;
    case 25:
        if (timer_reachedZero(&arg0->unk58)) {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 10:
    case 14:
    case 18:
    case 22:
        sp54 = 2;
        break;
    case 26:
        func_80801AF0_chstatueboss(arg0);
    case 2:
        break;
    }
    if (sp54 == 1) {
        func_808011B4_chstatueboss(arg0);
    } else if (sp54 == 2) {
        func_8080124C_chstatueboss(arg0);
    }
    if (sp50 == 0) {
        sp50 = (sp54 == 1);
    }
    func_80801AC4_chstatueboss(arg0, sp50);
    func_80801804_chstatueboss(arg0, sp58);
    func_80801448_chstatueboss(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80800934_chstatueboss.s")
#else
// NONMATCHING: arg0 kept on stack/a3 instead of s0 (frame 40 vs 48), otherwise same code
extern s16 D_808027C0_chstatueboss[];
extern void _chstatueboss_entrypoint_1(void);
void _subaddiecustomhits_entrypoint_0(Actor*, void*);

s32 func_80800934_chstatueboss(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x2E:
        func_808010A0_chstatueboss(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x40:
        func_80801518_chstatueboss(arg0, *(Unk80132ED0**)&arg2);
        return 1;
    case 0xB:
        if (arg2 == 0x10) {
            func_80800DA8_chstatueboss(arg0, 3);
            return 4;
        }
        return 3;
    case 0x3D:
        switch (arg2) {
        case 0:
            func_80801ECC_chstatueboss(arg0);
            return 1;
        case 1:
            func_80802144_chstatueboss(arg0);
            return 1;
        case 2:
            func_80801F74_chstatueboss(arg0);
            return 1;
        case 3:
            func_808020EC_chstatueboss(arg0);
            return 1;
        case 4:
            func_80802268_chstatueboss(arg0);
            return 1;
        }
        break;
    case 0x90:
        func_80801CA0_chstatueboss(arg0);
        return 1;
    case 0x32:
        mem[0x1CE] = 1;
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x96:
        if (!func_800D395C()) {
            return 0;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x146, arg0->position, 0xB2);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        func_80800DA8_chstatueboss(arg0, D_808027C0_chstatueboss[*(s16*)(mem + 0x84)]);
        return 1;
    case 0x9C:
        func_80801320_chstatueboss(arg0);
        return 1;
    case 0x95:
        _subaddiecustomhits_entrypoint_0(arg0, _chstatueboss_entrypoint_1);
        break;
    case 0x91:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x97:
    case 0x98:
    case 0x99:
    case 0x9A:
    case 0x9B:
    case 0x9D:
    case 0x9E:
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80800B74_chstatueboss(Actor* arg0, void* arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 1; i < 0x16; i++) {
        func_800DF744(i, mem[i]);
    }
    func_80101870(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80800BE0_chstatueboss.s")
#else
// NONMATCHING: register allocation only, plus the last clear loop is unrolled by 4 with a rotated
// base pointer in the original (same 20 stores at mem+0x20..0x6C); table pointer/counter regs swapped
void func_80800BE0_chstatueboss(Actor* arg0)
{
    u8* mem;
    f32* p;
    s32 i;
    s32 j;
    s32 k;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        func_80801640_chstatueboss(arg0, i, 0);
    }
    func_80801640_chstatueboss(arg0, 4, 1);
    for (j = 0; j < 4; j++) {
        for (k = 0; D_808025C0_chstatueboss[j].unk0[k] != -1; k++) {
            mem[D_808025C0_chstatueboss[j].unk0[k]] = 2;
        }
    }
    p = (f32*)(mem + 0x70);
    for (i = 0; i < 5; i++) {
        *p++ = 0.0f;
    }
    p = (f32*)(mem + 0xA0);
    for (i = 0; i < 6; i++) {
        *(s32*)p = 0;
        p++;
        *p++ = 0.0f;
        *p++ = 0.0f;
    }
    *(f32*)(mem + 0x1C) = 0.0f;
    p = (f32*)(mem + 0x20);
    for (i = 0; i < 20; i++) {
        *p++ = 0.0f;
    }
    *(s16*)(mem + 0x84) = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80800D30_chstatueboss.s")
#else
// NONMATCHING: register allocation only (idx/pointer/value/constants in v1/a0/a1/a2/a3 vs a1/v1/a0/a1/a2)
void func_80800D30_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s16 idx;

    idx = *(s16*)(mem + 0x84);
    for (i = 0; D_808025C0_chstatueboss[idx].unk0[i] != -1; i++) {
        mem[D_808025C0_chstatueboss[idx].unk0[i]] = 1;
    }
}
#endif

extern s32 D_808027C8_chstatueboss[];

void func_80800DA8_chstatueboss(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    func_80102424(arg0, arg1);
    switch (arg1) {
    case 2:
        func_80801E24_chstatueboss(arg0, 0x10, 0x30);
        event_sendToActorsOfType(0x450, 8, 0);
        break;
    case 3:
        func_80801E24_chstatueboss(arg0, 0, 0x30);
        func_80108B04(arg0, 3);
        func_800FDC28(1);
        break;
    case 5:
        for (i = 0; i != 4; i++) {
            func_80801640_chstatueboss(arg0, i, 1);
        }
        _chintrotext_entrypoint_1(0x18B9, 4, 1, 0);
        func_80801E24_chstatueboss(arg0, 6, 0x30);
        event_sendToActorsOfType(0x449, 7, 0);
        func_80108B04(arg0, 4);
        break;
    case 8:
        *(s16*)(mem + 0x88) = 0;
        *(s16*)(mem + 0x84) = 1;
        _chexploder_entrypoint_5(arg0, 0x7C8, arg0->position, *(f32*)(mem + 0x70), arg0->scale, 0);
        break;
    case 12:
        *(s16*)(mem + 0x88) = 0;
        *(s16*)(mem + 0x84) = 2;
        _chexploder_entrypoint_5(arg0, 0x7C9, arg0->position, *(f32*)(mem + 0x74), arg0->scale, 0);
        break;
    case 16:
        *(s16*)(mem + 0x88) = 0;
        *(s16*)(mem + 0x84) = 3;
        _chexploder_entrypoint_5(arg0, 0x7CA, arg0->position, *(f32*)(mem + 0x78), arg0->scale, 0);
        break;
    case 9:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xF35, 6, arg0->position, 0xB2);
        func_80801E24_chstatueboss(arg0, 0xA, 0x30);
    case 13:
    case 17:
    case 21:
        func_80108B04(arg0, 1);
        break;
    case 7:
        func_800FDC28(2);
        flag_setValueTrue(0x88);
        _gcfrontend_entrypoint_9(0x23);
        func_80801E90_chstatueboss(arg0);
    case 11:
    case 15:
    case 19:
        actor_enableCollision(arg0);
        func_80800D30_chstatueboss(arg0);
        break;
    case 20:
        *(s16*)(mem + 0x88) = 0;
        actor_disableCollision(arg0);
        _chexploder_entrypoint_5(arg0, 0x7CB, arg0->position, *(f32*)(mem + 0x7C), arg0->scale, 0);
        break;
    case 23:
        func_80801E24_chstatueboss(arg0, 0x14, 0x30);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xF36, 6, arg0->position, 0xB2);
        break;
    case 24:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808027C8_chstatueboss);
        func_800CE88C(0, 1);
        func_800CE8D8(0, 3.0f, 3);
        break;
    case 25:
        *((u8*)arg0 + 0x65) &= 0xFFFE;
        arg0->unk58 = 6.0f;
        break;
    case 4:
    case 6:
    case 10:
    case 14:
    case 18:
    case 22:
    default:
        break;
    }
}

void func_808010A0_chstatueboss(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0xF33:
        func_80800DA8_chstatueboss(arg0, 5);
        break;
    case 0xF41:
        func_80800DA8_chstatueboss(arg0, 7);
        break;
    case 0xF34:
        func_80800DA8_chstatueboss(arg0, 7);
        break;
    case 0xF36:
        func_80801E90_chstatueboss(arg0);
        func_80800DA8_chstatueboss(arg0, 0x18);
        break;
    case 0xF43:
        mem[0x1CF] = 1;
        break;
    case 0xF35:
        func_80801E90_chstatueboss(arg0);
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 0xF37:
    case 0xF38:
    case 0xF39:
    case 0xF3A:
    case 0xF3B:
    case 0xF3C:
    case 0xF3D:
    case 0xF3E:
    case 0xF3F:
    case 0xF40:
    case 0xF42:
    default:
        break;
    }
}

s16 func_808011A0_chstatueboss(s32 arg0)
{
    return D_808027D4_chstatueboss[arg0];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_808011B4_chstatueboss.s")
#else
// NONMATCHING: registers ($a0/$v1 swapped), the +0x70 store is emitted before
// the pointer increment instead of in its delay slot
void func_808011B4_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    f32* t;
    f32* s;
    s32 i;

    i = *(s16*)(mem + 0x84);
    if (i < 5) {
        t = &D_80802630_chstatueboss[i];
        s = (f32*)(mem + i * 4) + 0x1C;
        do {
            *s += time_getDelta() * *t;
            *s = ml_normalizeAngle_f(*s);
            t++;
            s++;
        } while (t < D_80802644_chstatueboss);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_8080124C_chstatueboss.s")
#else
// NONMATCHING: the table base lui/addiu is hoisted out of the loop into $s2,
// and the branch comes out as bnezl + addiu rather than bnez with the addiu
// in the delay slot
void func_8080124C_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    s32 i;
    f32* s;
    f32 d;

    idx = *(s16*)(mem + 0x84);
    if (idx < 5) {
        i = idx * 4;
        s = (f32*)(mem + i);
        do {
            if (!func_800F20BC(s[0x1C], 0.0f, 5.0f)) {
                d = time_getDelta();
                s[0x1C] = func_800F1F38(s[0x1C], 0.0f,
                                       mlAbsF(*(f32*)((u8*)D_80802630_chstatueboss + i)) * d);
                s[0x1C] = ml_normalizeAngle_f(s[0x1C]);
            }
            i += 4;
            s++;
        } while (i < 0x14);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801320_chstatueboss.s")
#else
// NONMATCHING: $s1/$s3 swapped (table base vs mem pointer)
void func_80801320_chstatueboss(Actor* arg0)
{
    Unk80132ED0* obj = func_8010262C(arg0->unk0, 0xC);
    u8* mem;
    u8* t;
    s32 i;
    s32 j;

    if (obj == NULL) {
        return;
    }
    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 5; i++) {
        func_800E0AFC(obj, func_808011A0_chstatueboss(i), 1.0f, 0.0f,
                      *(f32*)(mem + 0x70 + i * 4), 0.0f);
    }
    func_800E0B8C(obj, 0x52, 1.0f, 1.0f, 2.0f, 1.0f);
    t = mem;
    for (i = 0, j = 0; j != 0x48; i += 2, j += 0xC) {
        func_800E0C20(obj, D_8080265C_chstatueboss[i + 1], 1.0f, 0.0f,
                      *(f32*)(t + 0xA8), 0.0f);
        t += 0xC;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801448_chstatueboss.s")
#else
// NONMATCHING: only the operand order of one addu (mem + off * 4) differs
void func_80801448_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s16 idx;
    s32 off;

    idx = *(s16*)(mem + 0x84);
    for (i = 0; D_808025C0_chstatueboss[idx].unk0[i] != -1; i++) {
        off = D_808025C0_chstatueboss[idx].unk0[i];
        if (mem[off] == 2 && timer_reachedZero((f32*)(off * 4 + mem + 0x18))) {
            mem[off] = 1;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801518_chstatueboss.s")
#else
// NONMATCHING: frame 40 vs 48, only the two argument spills shift by 8
void func_80801518_chstatueboss(Actor* arg0, Unk80132ED0* arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    s16 hit;
    s32 i;
    s32 n;

    idx = *(s16*)(mem + 0x84);
    hit = *(s16*)(mem + 0x86);
    for (i = 0; D_808025C0_chstatueboss[idx].unk0[i] != -1; i++) {
        if (hit == D_808025C0_chstatueboss[idx].unk0[i]) {
            mem[hit] = 2;
            *(f32*)(mem + hit * 4 + 0x18) = 2.5f;
            func_800FC660(0xE);
            *(s16*)(mem + 0x8A) = *(s16*)(mem + 0x8A) + 1;
            func_800EC398(arg1, (f32*)(mem + 0xE8));
            *(s16*)(mem + 0x88) = *(s16*)(mem + 0x88) + 1;
            if (!flag_getValue(0x681)) {
                n = ((s16*)D_80802644_chstatueboss)[idx];
            } else {
                n = 0x64;
            }
            if (n == *(s16*)(mem + 0x88)) {
                func_80800DA8_chstatueboss(arg0, D_808027E0_chstatueboss[idx]);
            }
            return;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801640_chstatueboss.s")
#else
// NONMATCHING: only the register numbers of the table-read temporaries differ
void func_80801640_chstatueboss(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    mem[D_80802624_chstatueboss[arg1]] = arg2;
}
#endif

u8* chstatueboss_entrypoint_1()
{
    return D_808027E8_chstatueboss;
}

s32 func_80801694_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s16 idx;
    s32 off;
    s32 ret;

    idx = *(s16*)(mem + 0x84);
    ret = 0;
    for (i = 0; D_808025C0_chstatueboss[idx].unk0[i] != -1; i++) {
        off = D_808025C0_chstatueboss[idx].unk0[i];
        if (mem[off] == 1) {
            ret |= 1 << (off + 0x1F);
        }
    }
    return -1 ^ ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801724_chstatueboss.s")
#else
// NONMATCHING: stack slots only ($v0 from func_80103AA0 and the actor pointer
// spill to different offsets); same calls in the same order otherwise
s32 func_80801724_chstatueboss(Unk80132ED0* arg0, f32* arg1, f32 arg2, s32 arg3)
{
    Actor* actor;
    s32 unk;
    u8* mem;
    s32 a;
    s32 b;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    unk = func_80103AA0(arg0);
    if (!unk || !func_800AE0E8(arg0->unk10)) {
        return 0;
    }
    a = func_80801694_chstatueboss(actor);
    b = func_800B2824(unk);
    *(s16*)(mem + 0x86) = func_800B1F8C(b, actor->position, actor->rotation,
                                       actor->scale, 0, func_800AE080(arg0->unk10),
                                       arg1, arg2, arg3, a);
    return *(s16*)(mem + 0x86);
}
#endif

extern s16 D_808025FC_chstatueboss[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80801804_chstatueboss.s")
#else
// NONMATCHING: idx spill slot sp+0x9C vs 0xA0, s2/s3 swapped, loop i<0x48 as li/bne vs slti, R_ float labels
void func_80801804_chstatueboss(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    s16* p;
    f32 sp90[3];
    f32 angle;
    f32 sp80[3];
    s32 i;
    s32 b;
    s32 k;
    f32 dist;
    u8* q;

    idx = *(s16*)(mem + 0x84);
    if (!func_800F6438(character_getActiveIndex())) {
        return;
    }
    angle = func_8010CD28(arg0);
    for (i = 0; i < 0x48; i += 0xC) {
        switch (*(s32*)(mem + i + 0xA0)) {
        case 1:
            b = timer_reachedZero_dupe((f32*)(mem + i + 0xA4));
            *(f32*)(mem + i + 0xA8) = ml_map_f(*(f32*)(mem + i + 0xA4), 0.0f, 0.6f, -2.0f, 0.0f);
            if (b) {
                *(s32*)(mem + i + 0xA0) = 2;
                *(f32*)(mem + i + 0xA4) = 1.2f;
            }
            break;
        case 2:
            b = timer_reachedZero_dupe((f32*)(mem + i + 0xA4));
            *(f32*)(mem + i + 0xA8) = ml_map_f(*(f32*)(mem + i + 0xA4), 0.0f, 1.2f, 0.0f, -2.0f);
            if (b) {
                *(s32*)(mem + i + 0xA0) = 0;
            }
            break;
        }
    }
    if (!arg1) {
        return;
    }
    if (!func_8010D248()) {
        return;
    }
    activePlayer_getCoords(sp80);
    for (p = (s16*)((u8*)D_808025FC_chstatueboss + idx * 8); *p != -1; p++) {
        k = *p - 4;
        q = mem + k * 12;
        timer_reachedZero((f32*)(q + 0xA4));
        if (*(s32*)(q + 0xA0) == 0) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, *p, sp90)) {
                dist = func_800F1DF4(arg0->position, sp90);
                if (func_800F20BC(dist, angle, 25.0f)) {
                    func_80108B04(arg0, 0);
                    ml_vec3f_copy((f32*)(mem + 0x90), sp90);
                    *(f32*)(mem + 0x9C) = func_800F1DF4(sp90, sp80);
                    *(f32*)(q + 0xA4) = 0.6f;
                    *(s32*)(q + 0xA0) = 1;
                }
            }
        }
    }
}
#endif

void func_80801A6C_chstatueboss(Actor* arg0, f32 arg1)
{
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, (u32*)D_80802790_chstatueboss, arg1)) {
        func_800E15CC(0, 20.0f, 0.8f);
        func_80018820(0, 3.0f, 0.25f);
    }
}

void func_80801AC4_chstatueboss(Actor* arg0, u32 arg1)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, arg1, (u32*)D_808027F8_chstatueboss);
}

typedef struct {
    f32 unk0[6];
} Unk80802804_chstatueboss;

typedef struct {
    f32 unk0[5];
} Unk8080281C_chstatueboss;

extern Unk80802804_chstatueboss D_80802804_chstatueboss;
extern Unk8080281C_chstatueboss D_8080281C_chstatueboss;
extern Unk8080281C_chstatueboss D_80802830_chstatueboss;
extern s32 D_80802844_chstatueboss[];

void func_80801AF0_chstatueboss(Actor* arg0)
{
    Unk80802804_chstatueboss a;
    Unk8080281C_chstatueboss b;
    Unk8080281C_chstatueboss c;
    s32 i;

    a = D_80802804_chstatueboss;
    b = D_8080281C_chstatueboss;
    c = D_80802830_chstatueboss;
    for (i = 0; a.unk0[i] != -1.0f; i++) {
        if (func_80101E14(arg0, a.unk0[i])) {
            func_800C4B64(b.unk0[i] + rand_fBounded(-0.05f, 0.05f));
            func_800C4B70((s32)c.unk0[i]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80802844_chstatueboss);
            break;
        }
    }
}

void func_80801C78_chstatueboss(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80802850_chstatueboss);
}

extern s32 D_80802894_chstatueboss[];
extern s32 D_8080285C_chstatueboss[];

void func_80801CA0_chstatueboss(Actor* arg0)
{
    s32 s1 = 0;
    u8* mem = actor_getAdditionalMem(arg0, 0);
    Actor* obj = func_80106790(func_80101080());

    _chexploder_entrypoint_12(obj, 0x28);
    _chexploder_entrypoint_6(obj, 1200.0f, 1600.0f);
    _chexploder_entrypoint_15((s32)obj, 1, 1.25f);
    switch (arg0->unk70_10) {
    case 8:
        s1 = 0x50;
        func_80801640_chstatueboss(arg0, 0, 0);
        break;
    case 12:
        s1 = 0x50;
        func_80801640_chstatueboss(arg0, 1, 0);
        break;
    case 16:
        s1 = 0x50;
        func_80801640_chstatueboss(arg0, 2, 0);
        break;
    case 20:
        s1 = 0x50;
        func_80801640_chstatueboss(arg0, 3, 0);
        break;
    case 24:
        s1 = 0x50;
        func_80801640_chstatueboss(arg0, 4, 0);
        break;
    default:
        break;
    }
    _subaddieaudioquick_entrypoint_2(obj, obj->position, D_80802894_chstatueboss);
    func_800BBCB8(obj->position, obj->position, 1.0f, 6, D_8080285C_chstatueboss);
    obj = func_80106790(*(Unk80132ED0**)(mem + 0x8C));
    obj->position[1] -= arg0->scale * s1;
}

void func_80801E24_chstatueboss(Actor* arg0, u32 arg1, u32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (mem[0x1CD] != 0) {
        arg2 |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(arg0->unk0, NULL, arg1, arg2);
    mem[0x1CD] = 1;
}

void func_80801E90_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    if (mem[0x1CD] != 0) {
        _capod_entrypoint_14();
        mem[0x1CD] = 0;
    }
}

void func_80801ECC_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    Actor* actor;

    actor = func_80108528(0x448, (f32*)(mem + 0x90), (s32)*(f32*)(mem + 0x9C), &arg0);
    *(f32*)((u8*)actor + 0x48) = *(f32*)(mem + 0x9C);
    if (!flag_getValue(0x682)) {
        *(f32*)((u8*)actor + 0x24) = D_8080264C_chstatueboss[*(s16*)(mem + 0x84)];
    } else {
        *(f32*)((u8*)actor + 0x24) = 10000.0f;
    }
    _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x90), D_80802668_chstatueboss);
}

void func_80801F74_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    f32 angle;
    Actor* actor;
    s32 i;
    f32 sp54[3];

    angle = func_8010CD28(arg0);
    for (i = 0; i < 0xA; i++) {
        ml_vec3f_getVecFromYaw(sp54, angle, 50.0f);
        ml_vec3f_add(sp54, arg0->position);
        sp54[1] += 100.0f;
        actor = func_80108528(0x448, sp54, (s32)angle, &arg0);
        *(f32*)((u8*)actor + 0x48) = angle;
        *(f32*)((u8*)actor + 0x24) = *(f32*)((u8*)D_8080264C_chstatueboss + 0xC);
        angle += 36.0f;
    }
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80802668_chstatueboss);
    func_800D1254(1, 1, arg0->position);
    if (func_800D395C()) {
        func_80800DA8_chstatueboss(arg0, 0x19);
    } else {
        event_sendToActorsOfType(0x450, 7, 0);
        actor_mark_delete(arg0);
    }
    func_800FFA88(*(Unk80132ED0**)(mem + 0x8C));
    *(s32*)(mem + 0x8C) = 0;
}

void func_808020EC_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    Actor* actor = func_801084B0(0x44F, &arg0);

    func_80102FDC(actor, arg0->scale);
    *(u32*)(mem + 0x8C) = (u32)actor->unk0;
}

void func_80100120(Actor*);
void _sucoaster_entrypoint_4(Actor*);

typedef struct {
    f32 pos[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Unk80802144_chstatueboss;

void func_80802144_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 n;
    s32 i;
    Actor* actor;

    n = 1;
    switch (arg0->unk70_10) {
    case 0xD:
        n = 2;
        break;
    case 0x11:
        n = 3;
        break;
    case 0x15:
        n = 4;
        break;
    }
    for (i = 0; i < n; i++) {
        actor = func_80108528(0x112, ((Unk80802144_chstatueboss*)(mem + 0x10C))[i].pos,
                              (s32)((Unk80802144_chstatueboss*)(mem + 0x10C))[i].unk10, &arg0);
        _chappearfx_entrypoint_1(actor, 0x2A, 0, 0.6f);
        func_80100120(actor);
        _sucoaster_entrypoint_4(actor);
        actor->unk74_17 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/statueboss/func_80802268_chstatueboss.s")
#else
// NONMATCHING: $s0/$s1 hold p and the counter the other way round, and the
// two pointer increments are emitted in a different order
void func_80802268_chstatueboss(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;
    u8* p;
    u8* q;
    u16* f;
    Actor* actor;

    i = 0;
    p = mem;
    q = mem + 0x16C;
    do {
        actor = func_80108474(0x1C8, (f32*)q, (s32)*(f32*)(p + 0x17C));
        f = (u16*)((u8*)actor + 0x76);
        *f = (*f & 0x7F) | 0x1980;
        if (mem[0x1CC] == 0) {
            _chappearfx_entrypoint_2(actor, 0x20, 0, 1.0f);
        }
        i += 0x18;
        p += 0x18;
        q += 0x18;
    } while (i != 0x60);
}
#endif

void func_8080232C_chstatueboss(Actor* arg0)
{
    f32 sp30[3];
    f32 dist;

    if (_subaddieskeleton_entrypoint_0(arg0, 0x1E, sp30)) {
        dist = func_800F1DF4(arg0->position, sp30);
        ml_translateAngleDist(sp30, dist, 80.0f);
        sp30[1] = arg0->position[1];
        _sudeflect_entrypoint_1(sp30, 300.0f, -50.0f, 250.0f, 2);
    }
    if (_subaddieskeleton_entrypoint_0(arg0, 0x10, sp30)) {
        dist = func_800F1DF4(arg0->position, sp30);
        ml_translateAngleDist(sp30, dist, 80.0f);
        sp30[1] = arg0->position[1];
        _sudeflect_entrypoint_1(sp30, 300.0f, -50.0f, 250.0f, 2);
    }
}
