#include "common.h"
#include "core2/1ED8C80.h"
#include "core2/1ED68A0.h"
#include "core2/1E7EAB0.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE27C0.h"
#include "gc/frontend.h"
#include "su/expression.h"
#include "su/baddiedialog.h"
#include "ch/appearfx.h"
#include "core2/1E93440.h"

/* Prototypes for the functions in this file. */
s32 func_800BA2C4(void *);
void func_80800408_chinflatableboss(Actor *arg0);
void func_80802910_chinflatableboss(Actor *arg0);
void func_808024BC_chinflatableboss(Actor *arg0);
void func_80802A9C_chinflatableboss(Actor *arg0);
void func_80802A00_chinflatableboss(Actor *arg0, s32 arg1, s32 arg2);
void func_80801EA0_chinflatableboss(Actor *arg0);
void _subaddieDll_entrypoint_12(u8 *, s16 *);
extern s16 D_80802D80_chinflatableboss[];
void func_80800F84_chinflatableboss(Actor *arg0, s32 arg1);
s32 func_800AE0B8(void *);
s32 func_800B0D80(void *, s32, f32 *, f32 *, f32, s32, s32, f32 *, f32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_80801904_chinflatableboss(Actor *arg0, s32 arg1, f32 *arg2);
extern s16 D_80802F0E_chinflatableboss[];
extern s32 D_80802F2C_chinflatableboss[];
void func_80103D48(Actor *);
void _suexpression_entrypoint_19(void *, Actor *);
void func_8080267C_chinflatableboss(Actor *);
s32 func_80103CDC(Actor *, s32);
void func_800DF818(s32);
void func_800DF660(s32, s32, s32, s32);
s32 func_80100AC4(s32);
void func_800DF720(s32);
void func_80101934(Actor *);
s32 func_80103D70(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 func_80101E14(Actor *, f32);
u8 _subaddieaudioquick_entrypoint_1(Actor *, f32 *);
void func_800C3868(u8, f32, f32, f32, f32);
u8 func_800C4350(u8, f32 *, s16 *);
extern s16 D_80803008_chinflatableboss[];
extern s32 D_80802F68_chinflatableboss[];
int func_800F0064(f32 *, f32, f32 *);
f32 func_800F15F8(f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
void func_80102BF8(Actor *, f32, f32, f32);
void func_8010C3A8(Actor *, u32, f32);
f32 func_80101F24(Actor *);
f32 func_800F3780(f32, s32[], s32);
s32 func_80802590_chinflatableboss(Actor *, f32 *, s32);
s32 func_80801FC0_chinflatableboss(Actor *, f32 *, f32 *);
s32 func_8080200C_chinflatableboss(Actor *, f32 *, f32 *);
void func_80802AD8_chinflatableboss(Actor *, s32, s32);
s32 func_80801CB4_chinflatableboss(Actor *);
void func_808012EC_chinflatableboss(Actor *, f32 *, s32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
extern s32 D_80802F08_chinflatableboss[];
void func_8010A85C(Actor *, s32);
extern s32 func_8010D5DC(s32, s32);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32 *, s32, s32 *, s32);
s32 _subaddieskeleton_entrypoint_3(Unk80132ED0 *, s32, f32 *);
void func_800BBD18(s32, f32 *, f32 *, f32, s32 *);
extern s32 D_80802FF8_chinflatableboss[];

extern ActorData D_80802E50_chinflatableboss;
ActorData* chinflatableboss_entrypoint_0()
{
    return &D_80802E50_chinflatableboss;
}
extern s16 D_80802D8C_chinflatableboss[];
void _subaddieDll_entrypoint_10(s32, void *);
extern s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
extern void _chintrotext_entrypoint_2(s32);
void func_80802AD8_chinflatableboss(Actor *, s32, s32);
void func_8080183C_chinflatableboss(Actor *);
typedef struct {
    f32 pos[3];
    s32 id;
    s32 pad[2];
} Ds2Marker;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_8080000C_chinflatableboss.s")
#else
// NONMATCHING: marker loop register allocation / stack slots (markers array at sp+0x3C vs sp+0x50)
void func_8080000C_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    f32 *pos;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 idx;
    Ds2Marker markers[3];

    mem = actor_getAdditionalMem(arg0, 0);
    flag_setValueFalse(1);
    flag_setValueFalse(2);
    flag_setValueFalse(4);
    flag_setValueFalse(3);
    flag_setValueFalse(5);
    if (flag_getValue(0x9C) && !_glcutDll_entrypoint_20()) {
        flag_setValueTrue(3);
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(arg0);
        return;
    }
    func_80102FDC(arg0, 1.4f);
    mem[0x494] = 1;
    mem[0x495] = D_80802D8C_chinflatableboss[0];
    *(f32 *)((u8 *)arg0 + 0x28) = 0.35f;
    func_80109FE8(arg0, 0);
    pos = arg0->position;
    ml_vec3f_copy((f32 *)(mem + 0x1C), pos);
    ml_vec3f_copy((f32 *)(mem + 0x28), pos);
    ml_vec3f_copy((f32 *)(mem + 0x34), pos);
    for (i = 0; i < 12; i++) {
        func_80802AD8_chinflatableboss(arg0, i, 1);
    }
    _subaddieDll_entrypoint_10(0x154, mem);
    _subaddieDll_entrypoint_10(0x320, mem + 8);
    func_8080183C_chinflatableboss(arg0);
    func_8010A85C(arg0, 2);
    _suexpression_entrypoint_7(arg0, 1, 0x3A);
    *(s32 *)(mem + 0x6C) = _subaddiemarker_entrypoint_1(arg0, 0x437, 0x32, (f32 *)(mem + 0x70), 0x14);
    *(s32 *)(mem + 0x250) = _subaddiemarker_entrypoint_1(arg0, 0x437, 0x35, (f32 *)(mem + 0x254), 0x14);
    n = _subaddiemarker_entrypoint_0(arg0, 0x3DA, (f32 *)markers, 0x14);
    for (j = 0; j < n; j++) {
        for (k = 0; k < n; k++) {
            if (markers[k].id == j + 0x32) {
                break;
            }
        }
        ml_vec3f_copy((f32 *)(mem + 0x48 + j * 12), markers[k].pos);
    }
    if (flag_getValue(0x17F)) {
        mem[0x498] = 5;
    } else {
        mem[0x498] = 1;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 1)) {
        mem[0x498] = 0;
    }
    if (_glcutDll_entrypoint_20()) {
        func_8010A85C(arg0, 1);
        if (_chcredits_entrypoint_1() == 0x36) {
            func_80800F84_chinflatableboss(arg0, 0x12);
        } else {
            func_80800F84_chinflatableboss(arg0, 0x13);
        }
        return;
    }
    if (mem[0x498] == 5) {
        idx = character_getActiveIndex();
        mem[0x49C] = 1;
        mem[0x496] = 1;
        func_800F608C(idx, 1);
        func_800F8294(idx, (f32 *)(mem + 0x54));
        func_800F8300(idx, 2, pos);
        func_800F497C(idx);
        _plcamera_entrypoint_8(idx);
        flag_setValueTrue(2);
        func_80802A00_chinflatableboss(arg0, 0x22, 0x20);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1087, 0x107, pos, 0x3A);
        func_80800F84_chinflatableboss(arg0, 3);
        func_8010A85C(arg0, 1);
        return;
    }
    if (func_800D395C()) {
        *(u8 *)((u8 *)arg0 + 0x65) |= 1;
        mem[0x498] = 2;
        func_800F497C(character_getActiveIndex());
        func_800F49D4(character_getActiveIndex(), (void *)func_8010D5DC, (s32)arg0->unk0);
        func_800F4A58(character_getActiveIndex(), (s32)(mem + 0x48), 300.0f);
        func_80802A00_chinflatableboss(arg0, 0x2F, 0x20);
    } else {
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFFE;
        _chintrotext_entrypoint_2(1);
    }
}
#endif

void func_80800408_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    s32 v;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_entrypoint_8(arg0, 1);
    for (i = 0; i < 12; i++) {
        v = *(s32 *)(mem + i * 4 + 0x43C);
        if (v != 0) {
            *(s32 *)(mem + i * 4 + 0x43C) = func_800BA2C4((void *)v);
        }
    }
    v = *(s32 *)(mem + 0x434);
    if (v != 0) {
        *(s32 *)(mem + 0x434) = func_800BA2C4((void *)v);
    }
}

void func_80802058_chinflatableboss(Actor *);
s32 func_8080272C_chinflatableboss(Actor *);
void func_808029AC_chinflatableboss(Actor *);
void func_80802264_chinflatableboss(Actor *, f32, f32, f32 *, s16);
void func_80801B04_chinflatableboss(Actor *);
void func_80802450_chinflatableboss(Actor *);
f32 func_8010CD28(Actor *);
s32 func_80102CF4(Actor *, f32);
s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
extern f32 D_80802E98_chinflatableboss[];
extern f32 D_80802EA0_chinflatableboss[];
extern f32 D_80802EB4_chinflatableboss[];
extern f32 D_80802EC4_chinflatableboss[];
extern f32 D_80802ED0_chinflatableboss[];
extern u32 D_80802EDC_chinflatableboss[];
extern f32 D_80802EE8_chinflatableboss[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_808004A0_chinflatableboss.s")
#else
// NONMATCHING: frame 64 vs 72 (stack slots 8 lower), jump-table and R_ rodata labels
void func_808004A0_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    func_80802058_chinflatableboss(arg0);
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_8080272C_chinflatableboss(arg0);
    func_808029AC_chinflatableboss(arg0);
    switch (arg0->unk70_10) {
    case 2:
        func_80802264_chinflatableboss(arg0, 0.3f, 0.3f, D_80802E98_chinflatableboss, 2);
        func_80802264_chinflatableboss(arg0, 0.3f, 0.5f, D_80802EA0_chinflatableboss, 5);
        if (func_80101DDC(arg0)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1082, 0x106, arg0->position, 0x3A);
            func_80800F84_chinflatableboss(arg0, 3);
            func_8008B1C8(func_80104248(arg0), 0.8f);
        }
        break;
    case 4:
        func_80802264_chinflatableboss(arg0, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
        if (func_80101E14(arg0, 0.5f)) {
            flag_setValueTrue(4);
        }
        if (func_80101DDC(arg0)) {
            if (mem[0x49C] != 0) {
                func_80802910_chinflatableboss(arg0);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1083, 0x106, arg0->position, 0x3A);
                func_80800F84_chinflatableboss(arg0, 5);
                func_8008B1C8(func_80104248(arg0), 0.8f);
            }
        }
        break;
    case 9:
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
        if (timer_reachedZero(&arg0->unk58)) {
            func_8080183C_chinflatableboss(arg0);
            func_808024BC_chinflatableboss(arg0);
            arg0->unk54 = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
        }
        break;
    case 10:
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
        if (func_80102CF4(arg0, 8.0f)) {
            func_80800F84_chinflatableboss(arg0, 0xB);
        }
        break;
    case 6:
        if (!arg0->unk74_30) {
            func_80801B04_chinflatableboss(arg0);
        }
        break;
    case 7:
        if (timer_reachedZero(&arg0->unk58)) {
            func_808024BC_chinflatableboss(arg0);
        }
        break;
    case 8:
        if (!arg0->unk74_30) {
            func_80801B04_chinflatableboss(arg0);
        }
        break;
    case 11:
        arg0->unk54 = func_8010CD28(arg0);
        func_80102BF8(arg0, 0.1f, 3.0f, 90.0f);
        if (func_80101E14(arg0, 0.3f)) {
            func_800C4B64(ml_map_f(arg0->scale, 1.4f, 0.19913846f, 0.9f, 1.2f));
            _subaddieaudioquick_entrypoint_2(arg0, (f32 *)(mem + 0x1C), (s32 *)D_80802EC4_chinflatableboss);
        } else if (func_80101E14(arg0, 0.45f)) {
            func_80108B04(arg0, 1);
            arg0->unk58 = 1.0f;
            mem[0x495]--;
        } else if (func_80101E14(arg0, 0.999f)) {
            if (mem[0x495] == 0) {
                func_8080183C_chinflatableboss(arg0);
                func_808024BC_chinflatableboss(arg0);
                arg0->unk54 = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
            }
        }
        break;
    case 12:
        if (func_80101E14(arg0, 0.25f)) {
            func_800C4B64(ml_map_f(arg0->scale, 1.4f, 0.19913846f, 1.0f, 1.4f) * 0.8f);
            _subaddieaudioquick_entrypoint_2(arg0, (f32 *)(mem + 0x1C), (s32 *)D_80802ED0_chinflatableboss);
        }
        if (func_80101DDC(arg0)) {
            func_80800F84_chinflatableboss(arg0, 0xD);
        }
        break;
    case 13:
        func_80802450_chinflatableboss(arg0);
        if (func_80101DDC(arg0)) {
            if (func_80801CB4_chinflatableboss(arg0) == 0) {
                func_80800F84_chinflatableboss(arg0, 0xE);
            } else {
                func_808024BC_chinflatableboss(arg0);
            }
        }
        break;
    case 15:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802EDC_chinflatableboss, 0.03f);
        if (func_80101E14(arg0, 0.06f)) {
            _subaddieskeleton_entrypoint_3(arg0->unk0, 7, sp30);
            *(s32 *)(mem + 0x434) = func_8080200C_chinflatableboss(arg0, sp30, (f32 *)(mem + 0x28));
        }
        if (func_80101E14(arg0, 0.43f)) {
            func_800C4AF0((f32 *)(mem + 0x34), D_80802EE8_chinflatableboss);
        }
        if (func_80101DDC(arg0)) {
            func_800FDC28(0);
            flag_setValueTrue(3);
            if (func_800D395C()) {
                func_80800F84_chinflatableboss(arg0, 0x10);
                func_80802A9C_chinflatableboss(arg0);
                _gcfrontend_entrypoint_10();
            } else {
                flag_setValueTrue(0x9C);
                func_80108B04(arg0, 3);
                func_80800F84_chinflatableboss(arg0, 0x10);
            }
        }
        break;
    case 18:
        func_80802264_chinflatableboss(arg0, 0.5f, 0.8f, D_80802EB4_chinflatableboss, 4);
        if (func_80101DDC(arg0)) {
            func_80800F84_chinflatableboss(arg0, 0x13);
        }
        break;
    case 3:
    case 5:
    case 14:
    case 16:
    case 17:
    default:
        break;
    }
    func_8080267C_chinflatableboss(arg0);
}
#endif

void func_80801958_chinflatableboss(Actor *, s32, s32);
void func_80801DE0_chinflatableboss(Actor *);
void func_80801D38_chinflatableboss(Actor *);
void func_80801F4C_chinflatableboss(Actor *);
void func_808010BC_chinflatableboss(Actor *, s32);
void func_80801164_chinflatableboss(Actor *, s32);
void func_80801418_chinflatableboss(Actor *, s32);
void func_80801AD8_chinflatableboss(Actor *, s32, f32);
extern f32 B_80803020_chinflatableboss[][3];
extern void func_80101010(f32 *);
extern void func_80101074(void *);
extern void func_800F49A8(s32, s32);
extern void func_800F8300(s32, s32, f32 *);
extern u32 func_800FDC28(u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80800A98_chinflatableboss.s")
#else
// NONMATCHING: arg0 kept on the stack instead of $s0 (frame 56 vs 64), jalr instead of jal for the func_80801AD8 call (callee takes a float, original passes the s16 in a2), jump-table labels
s32 func_80800A98_chinflatableboss(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    s32 idx;
    s32 count;
    s32 i;
    u8 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xB:
        switch (arg2) {
        case 0x14:
            func_80800F84_chinflatableboss(arg0, 0x11);
            func_80802A00_chinflatableboss(arg0, 0x31, 0x10);
            event_sendToActorsOfType(0x46E, 7, 0);
            return 4;
        case 0x31:
            mem[0x49D] = 0;
            actor_mark_delete(arg0);
        case 4: case 5: case 6: case 7: case 9: case 0xB: case 0xD: case 0xE:
        case 0xF: case 0x10: case 0x11: case 0x12: case 0x13: case 0x15: case 0x16: case 0x17:
        case 0x18: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20:
        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
        case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30:
        default:
            return 3;
        case 3:
            if (mem[0x49C] == 0) {
                func_80802A00_chinflatableboss(arg0, 0xC, 0x20);
                return 4;
            }
            return 3;
        case 0xA:
            mem[0x49D] = 0;
            return 3;
        case 0xC:
        case 0x19:
        case 0x21:
            mem[0x49A] = 1;
            return 3;
        case 8:
            func_80108B04(arg0, 2);
            func_80802A00_chinflatableboss(arg0, 0xA, 0x10);
            return 4;
        }
    case 0x2E:
        func_80801958_chinflatableboss(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x2F:
        ((void (*)(Actor *, s32, s32))func_80801AD8_chinflatableboss)(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x3D:
        switch (arg2) {
        case 0:
            func_80801DE0_chinflatableboss(arg0);
            break;
        case 1:
            func_80801D38_chinflatableboss(arg0);
            break;
        case 2:
            func_80801EA0_chinflatableboss(arg0);
            break;
        case 3:
            func_80801F4C_chinflatableboss(arg0);
            break;
        }
        return 1;
    case 0x32:
        if (mem[0x498] == 2) {
            mem[0x498] = 3;
            mem[0x49A] = 0;
            func_800F497C(character_getActiveIndex());
            func_800F49D4(character_getActiveIndex(), (void *)func_8010D5DC, (s32)arg0->unk0);
            func_800F4A58(character_getActiveIndex(), (s32)(mem + 0x54), 300.0f);
            func_80802A00_chinflatableboss(arg0, 0x19, 0x20);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10CC, 0x44, arg0->position, 0x3A);
            event_sendToActorsOfType(0x46E, 8, 0);
        } else {
            mem[0x499] = 1;
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
        }
        return 1;
    case 0x3F:
        func_808010BC_chinflatableboss(arg0, arg2);
        return 1;
    case 0x40:
        func_80801164_chinflatableboss(arg0, arg2);
        return 1;
    case 6:
        func_80101010((f32 *)(mem + 0x1C));
        return 1;
    case 0xA:
        idx = character_getActiveIndex();
        *(u8 *)((u8 *)arg0 + 0x65) |= 1;
        mem[0x498] = 2;
        func_800F497C(idx);
        func_800F49A8(idx, 1);
        func_800F49D4(idx, (void *)func_8010D5DC, (s32)arg0->unk0);
        func_800F4A58(idx, (s32)(mem + 0x48), 300.0f);
        func_80802A00_chinflatableboss(arg0, 0x2F, 0x20);
        return 1;
    case 0x95:
        if (mem[0x496] != 0) {
            mem[0x496] = 0;
            func_800FDC28(1);
        }
        return 1;
    case 0x96:
        if (!func_800D395C()) {
            return 0;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x146, arg0->position, 0x3A);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        func_80800F84_chinflatableboss(arg0, 5);
        return 1;
    case 0x1F:
        func_80801418_chinflatableboss(arg0, arg2);
        return 1;
    case 0xA2:
        count = 0;
        if (!arg0->unk7C_12) {
            return 0;
        }
        p = mem;
        for (i = 0; i < 12; i++) {
            if (p[0x487] == 1) {
                func_80802590_chinflatableboss(arg0, B_80803020_chinflatableboss[count], i + 3);
                count++;
            }
            p++;
        }
        func_80101074(B_80803020_chinflatableboss);
        return count;
    case 7: case 8: case 9: case 0xC: case 0xD: case 0xE: case 0xF:
    case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17:
    case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E:
    case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
    case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x30: case 0x31:
    case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3A:
    case 0x3B: case 0x3C: case 0x3E:
    default:
        return 0;
    }
}
#endif

s32 func_80801C7C_chinflatableboss(Actor *arg0);
extern s16 D_80802D8C_chinflatableboss[];

void func_80800F84_chinflatableboss(Actor *arg0, s32 arg1)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 0xB:
        func_8008B1C8(func_80104248(arg0), 0.8f);
        mem[0x495] = D_80802D8C_chinflatableboss[func_80801C7C_chinflatableboss(arg0)];
        break;
    case 0xD:
        func_8008B1C8(func_80104248(arg0), 0.8f);
        *(f32 *)(mem + 0x44) = arg0->scale;
        break;
    case 0xE:
        func_80802A00_chinflatableboss(arg0, 0x2B, 0x30);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1084, 0x10C, arg0->position, 0x3A);
        actor_disableCollision(arg0);
        func_8008B1C8(func_80104248(arg0), 0.8f);
        break;
    case 0x10:
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFFE;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_808010BC_chinflatableboss.s")
#else
// NONMATCHING: compiler folds the -3 into the load displacement (0x484 vs addiu -3 + 0x487); registers differ
typedef struct {
    u8 pad0[0x18];
    u32 unk18_21 : 11;
    u32 unk18_17 : 4;
    u32 unk18_16 : 1;
    u32 unk18_0 : 16;
} Unk808010BC_Obj;

typedef struct {
    u8 pad0[0x487];
    u8 unk487[1];
} Unk808010BC_Mem;

void func_808010BC_chinflatableboss(Actor *arg0, s32 arg1)
{
    Unk808010BC_Mem *mem;
    Unk808010BC_Obj *o;
    s32 v;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(5)) {
        return;
    }
    o = (Unk808010BC_Obj *)arg0->unk0;
    v = o->unk18_17;
    if (v < 3 || v >= 15) {
        return;
    }
    idx = v - 3;
    if (mem->unk487[idx] != 2) {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1086, 0x10E, arg0->position, 0x3A);
        flag_setValueTrue(5);
        *(u8 *)((u8 *)arg0 + 0x74) |= 0x40;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80801164_chinflatableboss.s")
#else
// NONMATCHING: stack slots, register choice and commutative addu operand order only
void func_80801164_chinflatableboss(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 v;
    s32 idx;
    f32 sp44[3];
    f32 sp38[3];
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    v = (s32)((*(u32 *)((u8 *)arg0->unk0 + 0x18) << 11) >> 28);
    idx = v - 3;
    if (v >= 3 && v < 15) {
        if (mem[idx + 0x487] != 2) {
            r = func_80802590_chinflatableboss(arg0, sp44, v);
            _subaddieaudioquick_entrypoint_2(arg0, sp44, D_80802F08_chinflatableboss);
            func_808012EC_chinflatableboss(arg0, sp44, r);
            func_80801904_chinflatableboss(arg0, idx, sp38);
            *(s32 *)(mem + idx * 4 + 0x43C) = func_80801FC0_chinflatableboss(arg0, sp44, sp38);
            func_80802AD8_chinflatableboss(arg0, idx, 2);
            func_80800F84_chinflatableboss(arg0, 12);
            func_8008B1C8(func_80104248(arg0), 0.8f);
            mem[0x493] = 1;
            r = func_80801CB4_chinflatableboss(arg0);
            if (r != 0) {
                if (r == 0xB) {
                    flag_setValueTrue(5);
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1085, 0x10E, arg0->position, 0x3A);
                    func_80802A00_chinflatableboss(arg0, 0x2D, 0x20);
                    *(u8 *)((u8 *)arg0 + 0x74) |= 0x40;
                }
            } else {
                flag_setValueTrue(0);
                func_80802A00_chinflatableboss(arg0, 0x29, 0x30);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_808012EC_chinflatableboss.s")
#else
// NONMATCHING: frame 8 bytes too big (72 vs 64), all stack slots shifted with it
void func_808012EC_chinflatableboss(Actor *arg0, f32 *arg1, s32 arg2)
{
    f32 sp28[3];
    f32 sp34[3];
    f32 t;
    unkStruct800BA198 *r;

    func_80801904_chinflatableboss(arg0, (s32)((*(u32 *)((u8 *)arg0->unk0 + 0x18) << 11) >> 28) - 3, sp28);
    ml_getdiff_vec3f(sp34, arg1, sp28);
    t = (f32)arg2;
    ml_vec3f_set_length(sp34, t * 0.5f);
    ml_vec3f_add(sp34, arg1);
    r = (unkStruct800BA198 *)func_800BABB8(0, arg1, sp34, *(f32 *)((u8 *)arg0 + 0x38), D_80802F2C_chinflatableboss);
    func_800BA714(r, (s16)(s32)(t * 0.4f), (s16)(s32)(t * 0.6f));
    func_800BA670(r, D_80802F0E_chinflatableboss[(*(u32 *)((u8 *)arg0->unk0 + 0x18) << 11) >> 28]);
    func_800BA22C((s32)r, 8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80801418_chinflatableboss.s")
#else
// NONMATCHING: register choice only (t7/t8 temps)
void func_80801418_chinflatableboss(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80103D48(arg0);
    _suexpression_entrypoint_19(actor_getAdditionalMem(arg0, 1), arg0);
    if ((s32)(*(u32 *)((u8 *)arg0 + 0x64) << 11) >= 0) {
        func_8080267C_chinflatableboss(arg0);
    }
    func_800DF72C(func_801040A8(arg0));
    func_800DF830(1);
    func_800DF738((void *)func_80104130());
    func_800DF818(func_80103CDC(arg0, arg1));
    func_800DF660(2, (u32)*(u8 *)((u8 *)arg0 + 0x7B) >> 6, 0, _subaddiefade_entrypoint_0(arg0));
    func_800DF720(func_80100AC4(*(s16 *)((u8 *)arg0 + 0x60)));
    func_80101934(arg0);
    func_80103D70(arg0);
    for (i = 0; i < 15; i++) {
        func_800DF744(i + 3, mem[0x478 + i]);
    }
    *(u8 *)((u8 *)arg0 + 0x7E) |= 0x10;
    *(u8 *)((u8 *)arg0 + 0x65) &= ~0x10;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80801554_chinflatableboss.s")
#else
// NONMATCHING: stack slot offsets (locals 4 bytes off, spill slots) and temp register numbers; 1.4f from .rodata instead of the late_rodata label
s32 func_800AE630(s32, void *, s32, f32 *);
void func_800BC358(s32, s32, s32);

void func_80801554_chinflatableboss(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 sp5C;
    s32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    void *sp3C;
    s32 sp38;
    s32 i;
    s32 *hp;

    mem = actor_getAdditionalMem(arg0, 0);
    sp5C = func_80101808(arg0, func_801017D0);
    if ((s32)(*(u32 *)((u8 *)arg0 + 0x7C) << 19) < 0) {
        sp58 = func_80104130();
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)sp58, 4, (f32 *)(mem + 0x1C));
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)sp58, 5, (f32 *)(mem + 0x28));
        func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)sp58, 6, (f32 *)(mem + 0x34));
    }
    if (sp5C != 0 && (s32)arg0->unk70_10 < 16) {
        sp3C = func_800B27E0((void *)sp5C);
        sp38 = (s32)asset_load(0x637);
        ml_vec3f_clear(sp4C);
        if (func_800AE630(func_801040A8(arg0), sp3C, 12, sp40)) {
            ml_vec3f_apply_scale(sp40, *(f32 *)((u8 *)arg0 + 0x28));
            func_800EF5A0(sp40, (f32 *)((u8 *)arg0 + 0x44), sp40[0], sp40[1], sp40[2]);
            ml_vec3f_add(sp40, arg0->position);
            sp40[1] = arg0->position[1];
            func_800DF410(_subaddiefade_entrypoint_0(arg0));
            func_800DF830(3);
            func_800DE448(sp40, sp4C, *(f32 *)((u8 *)arg0 + 0x28) * 9.0f, 0, sp38);
        }
        if (func_800AE630(func_801040A8(arg0), sp3C, 26, sp40)) {
            ml_vec3f_apply_scale(sp40, *(f32 *)((u8 *)arg0 + 0x28));
            func_800EF5A0(sp40, (f32 *)((u8 *)arg0 + 0x44), sp40[0], sp40[1], sp40[2]);
            ml_vec3f_add(sp40, arg0->position);
            sp40[1] = arg0->position[1];
            func_800DF410(_subaddiefade_entrypoint_0(arg0));
            func_800DF830(3);
            func_800DE448(sp40, sp4C, *(f32 *)((u8 *)arg0 + 0x28) * 9.0f, 0, sp38);
        }
        func_800DF410(_subaddiefade_entrypoint_0(arg0));
        func_800DF830(3);
        func_800DE448(arg0->position, sp4C, *(f32 *)((u8 *)arg0 + 0x28) * 1.4f * 9.0f, 0, sp38);
    }
    for (i = 0, hp = (s32 *)mem; i != 0x30; i += 4, hp++) {
        if (hp[0x43C / 4] != 0) {
            func_800BC358(hp[0x43C / 4], arg1, 0);
        }
    }
    if (*(s32 *)(mem + 0x434) != 0) {
        func_800BC358(*(s32 *)(mem + 0x434), arg1, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_8080183C_chinflatableboss.s")
#else
// NONMATCHING: register names only (mem in a2 vs v1), same instructions otherwise
void func_8080183C_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    s16 sp28[2];
    u8 t;

    mem = actor_getAdditionalMem(arg0, 0);
    t = mem[0x494] ^ 1;
    mem[0x494] = t;
    _subaddieDll_entrypoint_12(t ? mem : mem + 8, sp28);
    *(f32 *)(mem + 0x10) = sp28[0];
    *(f32 *)(mem + 0x14) = arg0->position[1];
    *(f32 *)(mem + 0x18) = sp28[1];
    *(f32 *)((u8 *)arg0 + 0x18) = rand_fBounded(0.0f, 1000.0f);
    *(f32 *)((u8 *)arg0 + 0x1C) = arg0->position[1];
    *(f32 *)((u8 *)arg0 + 0x20) = rand_fBounded(0.0f, 1000.0f);
    mem[0x497] = 1;
}
#endif

void *actor_getAdditionalMem(Actor *, u32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

void func_80801904_chinflatableboss(Actor *arg0, s32 arg1, f32 *arg2)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(arg2, (f32 *)((arg1 >= 3 && arg1 < 6) ? mem + 0x34 : mem + 0x28));
}

void func_80801958_chinflatableboss(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x10CC:
        return;
    case 0x1082:
        _chintrotext_entrypoint_1(0x18B9, 3, 1, 0);
    case 0x1087:
        func_80800F84_chinflatableboss(arg0, 4);
        func_8008B1C8(func_80104248(arg0), 0.8f);
        func_80802A00_chinflatableboss(arg0, 3, 0x20);
        break;
    case 0x1083:
        func_80802910_chinflatableboss(arg0);
        break;
    case 0x1085:
    case 0x1086:
        *(u8 *)((u8 *)arg0 + 0x74) &= 0xFFBF;
        break;
    case 0x1084:
        func_801020DC(arg0, 0);
        func_80102FDC(arg0, *(f32 *)((u8 *)arg0 + 0x38) * 4.0f);
        func_80800F84_chinflatableboss(arg0, 0xF);
        func_8080267C_chinflatableboss(arg0);
        func_80802A00_chinflatableboss(arg0, 0xB, 0x38);
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    }
    func_8008B1C8(func_80104248(arg0), 0.8f);
}

void func_80108B04(Actor*, u32);

void func_80801AD8_chinflatableboss(Actor *arg0, s32 arg1, f32 arg2)
{
    if (arg1 == 0x1085) {
        func_80108B04(arg0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80801B04_chinflatableboss.s")
#else
// NONMATCHING: one spilled-pointer stack slot (sp+0x20 vs sp+0x24) only
void func_80801B04_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    f32 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    p = (f32 *)arg0->actorData;
    arg0->unk54 = func_80102D78(arg0, p);
    *(f32 *)((u8 *)arg0 + 0x24) = func_800F15F8(*(f32 *)((u8 *)arg0 + 0x24), *(f32 *)(mem + 0x40), time_getDelta() * 200.0f);
    func_80102BF8(arg0, 0.1f, 3.0f, 60.0f);
    func_8010C3A8(arg0, 5, func_800F3780(func_80101F24(arg0), D_80802F68_chinflatableboss, 5));
    if (func_800F0064(p, 400.0f, arg0->position)) {
        if (mem[0x497] != 0) {
            func_80800F84_chinflatableboss(arg0, 7);
            ml_vec3f_copy(p, (f32 *)(mem + 0x10));
            mem[0x497] = 0;
            arg0->unk58 = rand_fBounded(4.0f, 6.0f);
        } else if (mem[0x493] == 0) {
            func_80800F84_chinflatableboss(arg0, 9);
            arg0->unk58 = rand_fBounded(6.0f, 8.0f);
        } else {
            func_80800F84_chinflatableboss(arg0, 10);
        }
        func_8008B1C8(func_80104248(arg0), 0.8f);
    }
}
#endif

s32 func_80801CB4_chinflatableboss(Actor *arg0);

s32 func_80801C7C_chinflatableboss(Actor *arg0)
{
    return (12 - func_80801CB4_chinflatableboss(arg0)) / 2;
}

s32 func_80801CB4_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    s32 n;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    n = 12;
    for (i = 0; i < 12; i++) {
        if (mem[0x487 + i] == 2) {
            n--;
        }
    }
    return n;
}

extern f32 D_80802D98_chinflatableboss[];
Actor *func_80108528(s32, f32 *, s32, Actor **);

void func_80801D38_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    Actor *v;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    n = func_80801C7C_chinflatableboss(arg0);
    v = func_80108528(0x13D, (f32 *)(mem + 0x1C), 0, &arg0);
    func_80102FDC(v, arg0->scale);
    v->unk3C = arg0->unk0;
    v->unk6C_0 = func_80801CB4_chinflatableboss(arg0);
    v->unk58 = D_80802D98_chinflatableboss[n];
}

void func_80801DE0_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    Actor *v;

    mem = actor_getAdditionalMem(arg0, 0);
    v = func_80108528(0x13E, (f32 *)(mem + 0x254), (s32)*(f32 *)(mem + 0x264), &arg0);
    _chappearfx_entrypoint_1(v, 0x22, 0, 1.0f);
    func_80108528(0x36E, (f32 *)(mem + 0x254), (s32)*(f32 *)(mem + 0x264), &arg0);
    if (flag_getValue(0x6AC) == 0) {
        flag_setValueTrue(0x6AC);
        func_80802A00_chinflatableboss(arg0, 8, 0x30);
    } else {
        func_80802A9C_chinflatableboss(arg0);
        func_80801EA0_chinflatableboss(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80801EA0_chinflatableboss.s")
#else
// NONMATCHING: s0/s1 register roles swapped (i vs the data pointer), one scheduling nop
void _chappearfx_entrypoint_2(Actor *, s32, s32, f32);
Actor *func_80108474(u32, f32 *, s32);

void func_80801EA0_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    u8 *a;
    s32 i;
    u8 *b;
    Actor *r;

    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    a = mem;
    b = mem + 0x70;
    while (i < *(s32 *)(mem + 0x6C)) {
        r = func_80108474(0x234, (f32 *)b, (s32)*(f32 *)(a + 0x80));
        _chappearfx_entrypoint_2(r, 0x20, 2, 1.0f);
        i++;
        a += 0x18;
        b += 0x18;
    }
}
#endif

Unk80132ED0 *func_800D10D4(s32 arg0, s32 arg1, f32 *arg2, s32 arg3, Unk80132ED0 *arg4);
Actor *func_80106790(Unk80132ED0 *);
void func_80802A2C_chinflatableboss(Actor *arg0, Unk80132ED0 *arg1, u32 arg2, u32 arg3);

void func_80801F4C_chinflatableboss(Actor *arg0)
{
    f32 pos[3];
    Unk80132ED0 *r;
    Unk80132ED0 *u;

    u = arg0->unk0;
    ml_vec3f_copy(pos, arg0->position);
    pos[1] = 5000.0f;
    r = func_800D10D4(0x17, 1, pos, 0, NULL);
    func_80802A2C_chinflatableboss(func_80106790(u), r, 0x14, 0x438);
}

s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern s32 D_80802F90_chinflatableboss[];
extern s32 D_80802FC4_chinflatableboss[];

s32 func_80801FC0_chinflatableboss(Actor *arg0, f32 *arg1, f32 *arg2)
{
    return func_800BABB8(0, arg1, arg2, arg0->scale * 0.75f, D_80802F90_chinflatableboss);
}

s32 func_8080200C_chinflatableboss(Actor *arg0, f32 *arg1, f32 *arg2)
{
    return func_800BABB8(0, arg1, arg2, arg0->scale * 0.75f, D_80802FC4_chinflatableboss);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80802058_chinflatableboss.s")
#else
// NONMATCHING: register allocation only (handle value copied to s0, D_80802FF8 address hoisted, mem spilled); same calls/loads/stores
void func_80802058_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    s32 i;
    s32 flag;
    s32 *hp;
    u8 *ap;
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];

    mem = actor_getAdditionalMem(arg0, 0);
    hp = (s32 *)(mem + 0x43C);
    ap = mem + 0x46C;
    for (i = 0; i < 12; i++, hp++, ap++) {
        if (*hp != 0 || *ap != 0) {
            func_80801904_chinflatableboss(arg0, i + 3, sp60);
            func_80802590_chinflatableboss(arg0, sp6C, i + 3);
            flag = (*hp != 0) && (func_800BA198((unkStruct800BA198 *)*hp) >= 8);
            *ap = _subaddieaudioloop_entrypoint_7(*ap, sp6C, flag, D_80802FF8_chinflatableboss, arg0->unk70_0);
            if (*hp != 0) {
                func_800BBD18(*hp, sp6C, sp60, arg0->scale, 0);
                if (func_800BA28C((unkStruct800BA198 *)*hp) != 0) {
                    *hp = func_800BA2C4((void *)*hp);
                }
            }
        }
    }
    if (*(s32 *)(mem + 0x434) != 0 || mem[0x438] != 0) {
        _subaddieskeleton_entrypoint_3(arg0->unk0, 7, sp54);
        flag = *(s32 *)(mem + 0x434) != 0;
        if (flag) {
            flag = 0;
            if (func_80101F24(arg0) < 0.43f) {
                flag = 1;
            }
        }
        mem[0x438] = _subaddieaudioloop_entrypoint_7(mem[0x438], sp54, flag, D_80802FF8_chinflatableboss, arg0->unk70_0);
        if (*(s32 *)(mem + 0x434) != 0) {
            func_800BBD18(*(s32 *)(mem + 0x434), sp54, (f32 *)(mem + 0x28), arg0->scale, 0);
            if (func_800BA28C((unkStruct800BA198 *)*(s32 *)(mem + 0x434)) != 0) {
                *(s32 *)(mem + 0x434) = func_800BA2C4((void *)*(s32 *)(mem + 0x434));
            }
        }
    }
}
#endif

void func_80802264_chinflatableboss(Actor *arg0, f32 arg1, f32 arg2, f32 *arg3, s16 arg4)
{
    s32 i;
    f32 f;
    u8 id;

    for (i = 0; i < arg4; i++) {
        if (func_80101E14(arg0, arg3[i])) {
            f = ml_map_f((f32)i, 0.0f, (f32)arg4, arg1, arg2);
            id = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            func_800C3868(id, 0.15f, 0.25f, f, f + 0.12f);
            func_800C4350(id, arg0->position, D_80803008_chinflatableboss);
        }
    }
}

f32 func_808023B0_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    f32 r;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    r = 1.4f;
    for (i = 0; i < 12; i += 4) {
        if (mem[0x487 + i] == 2) {
            r *= 0.85f;
        }
        if (mem[0x488 + i] == 2) {
            r *= 0.85f;
        }
        if (mem[0x489 + i] == 2) {
            r *= 0.85f;
        }
        if (mem[0x48A + i] == 2) {
            r *= 0.85f;
        }
    }
    return r;
}

f32 func_80101F24(Actor *);
void func_80102FDC(Actor *, f32);

void func_80802450_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    f32 d;

    mem = actor_getAdditionalMem(arg0, 0);
    d = *(f32 *)(mem + 0x44) - func_808023B0_chinflatableboss(arg0);
    func_80102FDC(arg0, *(f32 *)(mem + 0x44) - func_80101F24(arg0) * d);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_808024BC_chinflatableboss.s")
#else
// NONMATCHING: instruction order (li a1,8 / move a0,s0) and one float reg
void func_808024BC_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    s32 n;
    s32 a1;

    mem = actor_getAdditionalMem(arg0, 0);
    n = func_80801C7C_chinflatableboss(arg0);
    *(f32 *)(mem + 0x40) = D_80802D80_chinflatableboss[n];
    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
    if (mem[0x497] != 0) {
        a1 = 6;
    } else {
        a1 = 8;
    }
    func_80800F84_chinflatableboss(arg0, a1);
    func_80101CDC(arg0, (f32)D_80802D80_chinflatableboss[0] / *(f32 *)(mem + 0x40) * 5.0f);
    func_8008B1C8(func_80104248(arg0), 0.8f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_80802590_chinflatableboss.s")
#else
// NONMATCHING: stack slot offsets only (frame size and instruction order match)
s32 func_80802590_chinflatableboss(Actor *arg0, f32 *arg1, s32 arg2)
{
    void *b;
    f32 sp48;
    f32 sp4C[3];

    if (func_800AE0B8(func_801040A8(arg0)) == 0) {
        ml_vec3f_copy(arg1, arg0->position);
        return 0;
    }
    b = func_801039E4(arg0->unk0);
    ml_vec3f_assign_value(sp4C, 0.0f, *(f32 *)((u8 *)arg0 + 0x48), 0.0f);
    if (func_800B0D80(func_800B2824(b), arg2, arg0->position, sp4C, *(f32 *)((u8 *)arg0 + 0x38), 0, func_801040A8(arg0), arg1, &sp48) == 0) {
        ml_vec3f_copy(arg1, arg0->position);
        return 0;
    }
    return (s32)sp48;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_8080267C_chinflatableboss.s")
#else
// NONMATCHING: stack slot offsets (locals 8 bytes higher in original) and scheduling of the 0x65 flag update vs the float load
extern void func_8008C200(s32, void *, s32);
extern void *func_8008C27C(s32);
extern void func_800DFBE0(void *, s32, f32 *);
#include "core2/1EDB4D0.h"
#include "core2/anctrl.h"

void func_8080267C_chinflatableboss(Actor *arg0)
{
    AnimCtrl *anim;
    f32 sp28[3];
    void *b;

    anim = func_80104248(arg0);
    if (arg0->unk64_16) {
        b = func_800B27E0((void *)func_801039E4(arg0->unk0));
        func_8008B304(anim);
        func_8008C200(*(s16 *)((u8 *)arg0->unk0 + 0x10), b, func_8008AEDC(anim));
        func_800DFBE0(func_8008C27C(func_8008AEDC(anim)), 3, sp28);
        arg0->unk64_20 = 1;
        *(f32 *)((u8 *)arg0 + 0x28) = sp28[0] * arg0->scale;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/inflatableboss/func_8080272C_chinflatableboss.s")
#else
// NONMATCHING: mem pointer spilled to stack instead of kept in s0 (frame/register allocation only)
s32 func_8080272C_chinflatableboss(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem[0x498]) {
    case 3:
        if (mem[0x49A] != 0 && mem[0x499] != 0) {
            if (mem[0x49B] == 0) {
                flag_setValueTrue(2);
                func_80800F84_chinflatableboss(arg0, 2);
                func_8008B1C8(func_80104248(arg0), 0.8f);
                func_8010A85C(arg0, 1);
                func_80802A00_chinflatableboss(arg0, 1, 0x20);
                mem[0x49B] = 1;
                func_800FDC28(1);
            }
            if ((*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 4) {
                mem[0x499] = 0;
                mem[0x49A] = 0;
                func_800F82D4(character_getActiveIndex(), 0);
                func_800F497C(character_getActiveIndex());
                func_800F49D4(character_getActiveIndex(), func_8010D5DC, (s32)arg0->unk0);
                func_800F4A58(character_getActiveIndex(), (s32)(mem + 0x60), 400.0f);
                mem[0x498] = 4;
            }
        }
        break;
    case 5:
        if ((*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 4) {
            mem[0x49A] = 0;
            mem[0x499] = 1;
            func_800F82D4(character_getActiveIndex(), 0);
            func_800F497C(character_getActiveIndex());
            func_800F49D4(character_getActiveIndex(), func_8010D5DC, (s32)arg0->unk0);
            func_800F4A58(character_getActiveIndex(), (s32)(mem + 0x60), 400.0f);
            mem[0x498] = 4;
        }
        break;
    case 1:
    case 6:
    default:
        break;
    }
    return 0;
}
#endif

void func_80802910_chinflatableboss(Actor *arg0)
{
    u8 *mem;
    u32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800FDC28(4);
    func_80802A9C_chinflatableboss(arg0);
    func_800A51C0();
    func_808024BC_chinflatableboss(arg0);
    flag_setValueTrue(1);
    flag_setValueTrue(0x17F);
    _gcfrontend_entrypoint_9(0x25);
    idx = character_getActiveIndex();
    func_800F82D4(idx, 0);
    mem[0x498] = 6;
    actor_enableCollision(arg0);
    func_80109FE8(arg0, 1);
}

#include "core2/1EB3750.h"
void func_800D2498(s32 itemDisplayUI, s32 value, s32 a2);

void func_808029AC_chinflatableboss(Actor *arg0)
{
    if (flag_getValue(1) && !flag_getValue(3)) {
        func_800D2498(0xEC, func_80801CB4_chinflatableboss(arg0), 0);
    }
}

void func_80802A2C_chinflatableboss(Actor *arg0, Unk80132ED0 *arg1, u32 arg2, u32 arg3);

void func_80802A00_chinflatableboss(Actor *arg0, s32 arg1, s32 arg2)
{
    func_80802A2C_chinflatableboss(arg0, arg0->unk0, arg1, arg2);
}

#include "ca/pod.h"
#include "core2/1ED8C80.h"

void func_80802A2C_chinflatableboss(Actor *arg0, Unk80132ED0 *arg1, u32 arg2, u32 arg3)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem[0x49D] != 0) {
        arg3 |= 0x2000;
        _capod_entrypoint_14();
    }
    _capod_entrypoint_13(arg1, *(Unk80132ED0 **)arg0, arg2, arg3);
    mem[0x49D] = 1;
}

void func_80802A9C_chinflatableboss(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem[0x49D] != 0) {
        _capod_entrypoint_14();
        mem[0x49D] = 0;
    }
}

void func_80802AD8_chinflatableboss(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[arg1 + 0x487] = arg2;
    if (arg1 >= 9) {
        arg1 += arg1 - 9;
        mem[arg1 + 0x478] = arg2;
        mem[arg1 + 0x479] = arg2;
    } else {
        mem[arg1 + 0x478] = arg2;
    }
}
