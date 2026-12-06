#include "common.h"
#include "core2/1EC3810.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "ch/baddiesetup.h"
#include "su/baddietaxi.h"
#include "core2/1ECD170.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "gl/cutDll.h"

s32 func_80105494(Actor *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void func_800DF744(s32, s32);
s32 func_801015D0(Actor *);
f32 func_80103EAC(Actor *);
void func_800EEC30(f32[3], f32, f32, f32);
void func_800C8FB0(s32, u32, u32, u32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
void _gcdialogcamera_entrypoint_4(f32 *);
s32 func_800C8A98(void);
void func_800C8E54(s32, f32, f32);
void func_800C8F64(s32, s32);
void func_800C8CB8(s32, f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
extern f32 D_80800F68_chdinofamilysick[];
s32 _subaddiedialog_entrypoint_4(f32 *, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
s32 _subaddietaxi_entrypoint_1(Actor *, s32);
s32 _subaddietaxi_entrypoint_5(Actor *, s32);
void _subaddietaxi_entrypoint_9(Actor *, s32);
s32 _subaddietaxi_entrypoint_11(Actor *, s32);
void _chdinofamilyfx_entrypoint_0(Actor *);

s32 _gspropctrl_entrypoint_12(Prop *);

extern ActorData D_80800E60_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_0()
{
    return &D_80800E60_chdinofamilysick;
}

void func_8080000C_chdinofamilysick(Actor *arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (_subaddiedialog_entrypoint_4(arg0->position, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17C7, 0xF, arg0->position, 0x39);
            }
            _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            break;
        case 3:
            if (_subaddietaxi_entrypoint_1(arg0, 2)) {
                flag_setValueTrue(0x189);
                func_80102424(arg0, 5);
            }
            break;
        case 4:
            if (_subaddietaxi_entrypoint_11(arg0, 2)) {
                if (_subaddietaxi_entrypoint_5(arg0, 2)) {
                    func_80102424(arg0, 1);
                }
            }
            _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            break;
        case 5:
            if (_subaddiedialog_entrypoint_4(arg0->position, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17C8, 0xF, arg0->position, 0x39);
            }
            _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            break;
    }
    _subaddietaxi_entrypoint_9(arg0, 2);
    _chdinofamilyfx_entrypoint_0(arg0);
}

f32 func_808001FC_chdinofamilysick(Actor *arg0, f32 *arg1)
{
    Prop *prop;

    _gccubesearch_entrypoint_9(0x52D, &prop, 1);
    _gspropctrl_entrypoint_11(prop, arg1);
    return _gspropctrl_entrypoint_12(prop);
}

void func_80800244_chdinofamilysick(Actor *arg0, s32 arg1)
{
    f32 pos[3];

    switch (func_800CB3E0(arg1)) {
        case 1:
            func_80102424(arg0, 1);
            break;
        case 3:
            _subaddietaxi_entrypoint_10(arg0, arg1, 4);
            break;
        case 4:
            arg0->rotation[1] = func_808001FC_chdinofamilysick((Actor *)arg1, pos);
            func_80102424(arg0, 3);
            _subaddietaxi_entrypoint_0(arg0, arg1, pos, -1);
            break;
        case 6:
            func_80102424(arg0, 5);
            break;
    }
}

void func_8080030C_chdinofamilysick(Actor *arg0, s32 *arg1, s32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, *(s32 *)&arg0, (*(s32 **)&arg1)[0], (*(s32 **)&arg1)[1], (*(s32 **)&arg1)[2], *(s32 *)&arg2, (Unk80132ED0 *)*(s32 *)&arg3);
}

s32 func_80800368_chdinofamilysick(Actor *arg0, s32 arg1, f32 *arg2)
{
    if (map_getCurrent() == 0x121) {
        func_808001FC_chdinofamilysick(arg0, arg2);
        return 2;
    }
    return 1;
}

extern s32 _chdinofamilysick_entrypoint_0[];
extern f32 D_80800E98_chdinofamilysick[];
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_808003B0_chdinofamilysick.s")
#else
// NONMATCHING: only the jump table is referenced as .rodata instead of its own label (earlier jump-table functions in the file are still pragmas); code identical
s32 func_808003B0_chdinofamilysick(Actor *arg0, s32 arg1, s32 arg2)
{
    u32 state;

    switch (arg1) {
        case 0x3E:
            state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            if (state == 1 || state == 2 || state == 4) {
                if (flag_getValue(0x15D)) {
                    if (_subaddietaxi_entrypoint_2(arg0, 2)) {
                        func_80102424(arg0, 2);
                    }
                }
                return 1;
            }
            return 0;
        case 0x44:
            func_80800244_chdinofamilysick(arg0, arg2);
            return 1;
        case 0x1F:
            func_801015D0(arg0);
            if (func_801022E4(arg0) == 0x3F7) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
        case 0x37:
            func_80101EE4(arg0, 0);
            return 1;
        case 0x95:
            if (_glcutDll_entrypoint_20()) {
                actor_mark_delete(arg0);
                return 1;
            }
            if (arg0->unk7A_5) {
                if (flag_getValue(0x189) || flag_getValue(0x15E)) {
                    actor_mark_delete(arg0);
                    return 1;
                }
                if (!_subaddietaxi_entrypoint_13(arg0, 2, _chdinofamilysick_entrypoint_0, 7)) {
                    actor_mark_delete(arg0);
                    return 1;
                }
            } else {
                if (func_800CB3E0(2) == 6 || flag_getValue(0x189) || flag_getValue(0x15E)) {
                    actor_mark_delete(arg0);
                }
            }
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_3(D_80800E98_chdinofamilysick, arg0->scale);
            return 3;
        default:
        case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
        case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F:
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D:
        case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x45:
        case 0x46: case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D:
        case 0x4E: case 0x4F: case 0x50: case 0x51:
            return 0;
    }
}
#endif

extern ActorData D_80800EA8_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_1()
{
    return &D_80800EA8_chdinofamilysick;
}
void func_808005F8_chdinofamilysick(Actor *arg0)
{
    switch (map_getCurrent()) {
        case 0x114:
            if (!_glcutDll_entrypoint_19(0x38)) {
                func_800FFA88(arg0->unk0);
            }
            break;
        case 0x118:
            if (_glcutDll_entrypoint_20()) {
                if (func_80105494(arg0)) {
                    actor_mark_delete(arg0);
                } else {
                    func_80102424(arg0, 7);
                }
            } else if (!_glcutDll_entrypoint_19(0x38)) {
                if (!func_80105494(arg0)) {
                    if (!flag_getValue(0x189) && flag_getValue(0x15E)) {
                        func_80102424(arg0, 6);
                    } else {
                        actor_mark_delete(arg0);
                    }
                } else {
                    actor_mark_delete(arg0);
                }
            }
            break;
        case 0x121:
            if (flag_getValue(0x189)) {
                if (flag_getValue(0x15E)) {
                    func_80102424(arg0, 3);
                } else {
                    func_80102424(arg0, 1);
                }
            } else {
                func_800FFA88(arg0->unk0);
            }
            break;
        default:
            func_800FFA88(arg0->unk0);
            break;
    }
}

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} FamilySickVec3i;
extern FamilySickVec3i D_80800F30_chdinofamilysick;
extern FamilySickVec3i D_80800F3C_chdinofamilysick;
s32 func_800F3214(s32 *, s32 *, s32 *, f32);
void func_800C8E84(s32, u32[3]);
void func_80800A1C_chdinofamilysick(Actor *arg0);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_80800768_chdinofamilysick.s")
#else
// NONMATCHING: local stack slots all 4 bytes lower than the original (4-byte gap sits above the saved pointer instead of below); jump table in .rodata
void func_80800768_chdinofamilysick(Actor *arg0)
{
    f32 *p;
    s32 sp4C[3];
    FamilySickVec3i sp40;
    FamilySickVec3i sp34;

    switch ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) {
        case 1:
            p = arg0->position;
            if (_subaddiedialog_entrypoint_4(p, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17C8, 0xF, p, 0x39);
            }
            break;
        case 2:
            sp40 = D_80800F30_chdinofamilysick;
            sp34 = D_80800F3C_chdinofamilysick;
            func_800F3214(sp4C, (s32 *)&sp40, (s32 *)&sp34, func_80101F24(arg0));
            func_800C8E84(arg0->unk54s, (u32 *)sp4C);
            break;
        case 3:
            p = arg0->position;
            if (_subaddiedialog_entrypoint_4(p, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17C9, 0xF, p, 0x39);
            }
            _sudeflect_entrypoint_1(p, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
            break;
        case 4:
            if (func_80105A5C(arg0)) {
                _glcutDll_entrypoint_24(0x118, -1, 0x38);
                func_800FFA88(arg0->unk0);
            } else {
                if (func_80105998(arg0, 0.15f)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x180D, 0xF, arg0->position, 0x39);
                }
                func_80800A1C_chdinofamilysick(arg0);
            }
            break;
        case 5:
            if (func_80105A5C(arg0)) {
                flag_setValueFalse(0x189);
                event_sendToActorsOfType(0x290, 0x33, 0);
                func_80102424(arg0, 6);
                arg0->unk74_0 = 0;
            } else {
                func_80800A1C_chdinofamilysick(arg0);
            }
            break;
        case 6:
            p = arg0->position;
            if (_subaddiedialog_entrypoint_4(p, 0x258, 0)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17CA, 0xF, p, 0x39);
            }
            break;
    }
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
    _chdinofamilyfx_entrypoint_0(arg0);
}
#endif

extern s32 D_80800F48_chdinofamilysick[];

void func_80800A1C_chdinofamilysick(Actor *arg0)
{
    f32 speed;

    speed = func_800F3780(func_80101F24(arg0), D_80800F48_chdinofamilysick, 4);
    func_80105A9C(arg0, ((arg0->unk70_10 == 4) ? 0.75f : 1.0f) * (speed * 1200.0f));
    func_80105834(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_80800AB0_chdinofamilysick.s")
#else
// NONMATCHING: stack slot of the float spill (sp20) and sp2C vec offset differ; same code otherwise
s32 func_80800AB0_chdinofamilysick(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    f32 f;

    switch (arg1) {
        case 0x49:
            switch (map_getCurrent()) {
                case 0x114:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        func_80102424(arg0, 4);
                        _capod_entrypoint_13(arg0->unk0, 0, 5, 0x2831);
                        arg0->unk74_0 = 0;
                        return 1;
                    }
                    break;
                case 0x118:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        if (func_80105494(arg0)) {
                            func_80102424(arg0, 5);
                            _capod_entrypoint_13(arg0->unk0, 0, 0xC, ((flag_getValue(0x8A) && flag_getValue(0x15F)) ? 0 : 0x100) | 0x2831);
                            arg0->unk74_0 = 0;
                            return 1;
                        }
                        actor_mark_delete(arg0);
                        return 0;
                    }
                    break;
                case 0x121:
                    if (_glcutDll_entrypoint_19(0x71)) {
                        arg0->unk54s = func_800C8A98();
                        f = func_80103EAC(arg0);
                        func_800C8E54(arg0->unk54s, f * 1.5f, func_80103EAC(arg0) * 2.0f);
                        func_800C8FB0(arg0->unk54s, 0, 0xFF, 0);
                        func_800C8F64(arg0->unk54s, 3);
                        func_800EEC30(sp2C, 45.0f, arg0->rotation[1], func_80103EAC(arg0) * 2.0f);
                        ml_vec3f_add(sp2C, arg0->position);
                        func_800C8CB8(arg0->unk54s, sp2C);
                        func_80102424(arg0, 2);
                        return 1;
                    }
                    break;
            }
            return 0;
        case 0x1F:
            func_801015D0(arg0);
            if (func_801022E4(arg0) == 0x3F7) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
        case 0x33:
            func_80102424(arg0, 3);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_3(D_80800F68_chdinofamilysick, arg0->scale);
            return 3;
        default:
            return 0;
    }
}
#endif

extern ActorData D_80800F78_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_2()
{
    return &D_80800F78_chdinofamilysick;
}
