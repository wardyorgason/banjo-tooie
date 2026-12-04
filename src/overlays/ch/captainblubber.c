#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE5DF0.h"
#include "su/baddieitem.h"
#include "su/baddieskeleton.h"
#include "core2/1EE1510.h"
#include "gc/cubesearch.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"

extern u8 D_808016C0_chcaptainblubber[];

void func_80800000_chcaptainblubber(Actor* arg0)
{
    if (!arg0->unk64_20) {
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(func_8010D5DC, arg0->unk0);
        func_8008F938(1);
        func_8008F990((s32)&D_808016C0_chcaptainblubber, 500.0f);
        arg0->unk64_20 = 1;
    }
}

void func_80800078_chcaptainblubber(Actor* arg0)
{
    s32 sp;

    sp = func_801000D8(arg0, 0, 0x14);
    _subaddieitem_entrypoint_0(sp, 0x4E4, 0x3E8, 3);
    _subaddieitem_entrypoint_2(sp);
    func_80102424(arg0, 5);
}

extern f32 D_808016CC_chcaptainblubber[];
s32 _gspropctrl_entrypoint_12(Prop*);

void func_808000CC_chcaptainblubber(Actor* arg0)
{
    Prop* prop;

    if (_glcutDll_entrypoint_20() != 0) {
        ml_vec3f_copy(arg0->position, D_808016CC_chcaptainblubber);
        func_80102424(arg0, 0xB);
    } else {
        prop = _gccubesearch_entrypoint_1(0x299, arg0->position);
        if (prop == NULL) {
            func_800FFA88(arg0->unk0);
        } else {
            _gspropctrl_entrypoint_11(prop, (f32*)arg0->actorData);
            arg0->unk54 = (f32)_gspropctrl_entrypoint_12(prop);
            arg0->unk79_4 = 0;
            if (ml_vec3f_distance(arg0->position, (f32*)arg0->actorData) > 1000000.0f) {
                func_800FFA88(arg0->unk0);
            } else {
                ((f32*)arg0->actorData)[7] = 0.0f;
                arg0->position[0] += 175.0f;
                arg0->position[2] += -33.0f;
                if (flag_getValue(0xE0) != 0) {
                    func_80108B04(arg0, 1);
                }
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_808001F0_chcaptainblubber.s")
#else
// NONMATCHING: stack frame 8 bytes larger (slot offsets only), jump table label
s32 _subaddiedialog_entrypoint_3(f32*, s32, u32, u32, s32);
s32 _subaddiedialog_entrypoint_6(f32*, s32, u32, u32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_800A54C0(f32*);
void _capod_entrypoint_22(void);
void func_80800A1C_chcaptainblubber(Actor*);
void func_8080143C_chcaptainblubber(Actor*);
void func_80800000_chcaptainblubber(Actor*);

void func_808001F0_chcaptainblubber(Actor* arg0)
{
    s32 sp34[3];
    void* mem;
    f32* p;

    p = arg0->position;
    func_8010C93C(arg0, p, 0.75f);
    if (arg0->unk70_3) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    inventory_showValue(0x4E);
    switch (arg0->unk70_10) {
    case 1:
    case 2:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x201) != 0) {
            if (flag_getValue(0xDF) != 0) {
                if (_subaddiedialog_entrypoint_6(p, (s32)arg0->rotation[1], 0x12C, 0x3C, 0) != 0) {
                    func_80800000_chcaptainblubber(arg0);
                }
            } else {
                if (_subaddiedialog_entrypoint_3(p, (s32)arg0->rotation[1], 0x12C, 0x3C, 0) != 0) {
                    func_80800000_chcaptainblubber(arg0);
                }
            }
        } else {
            if (_subaddiedialog_entrypoint_6(p, (s32)arg0->rotation[1], 0x12C, 0x3C, 0) != 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1208, 0xE, p, 0x64);
            }
        }
        break;
    case 5:
        mem = actor_getAdditionalMem(arg0, 0);
        _subaddieskeleton_entrypoint_0(arg0, 0x1E, (f32*)sp34);
        if (_subaddieitem_entrypoint_3(arg0, sp34, mem) != 0) {
            func_80102424(arg0, 6);
            func_80100074(arg0, 0, 0);
            func_800F82D4(character_getActiveIndex(), 1);
        }
        break;
    case 6:
        if (func_80101DDC(arg0) != 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x100B, 0xE, p, 0x64);
            arg0->unk64_19 = 0;
            func_80102424(arg0, 7);
            arg0->position[0] -= 175.0f;
            arg0->position[2] -= -33.0f;
        }
        break;
    case 7:
        if (func_80101E14(arg0, 0.999f) != 0) {
            if (arg0->unk64_19) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_80102424(arg0, 8);
                func_80105A9C(arg0, 500.0f);
            }
        }
        break;
    case 8:
        func_80105834(arg0);
        func_800A54C0(p);
        if (func_80105998(arg0, 0.84f) != 0) {
            func_80102424(arg0, 9);
        }
        break;
    case 9:
        func_800A54C0(p);
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 10);
        }
        break;
    case 10:
        func_80105834(arg0);
        if (func_80105A5C(arg0) != 0) {
            _capod_entrypoint_22();
            func_800FFA88(arg0->unk0);
        }
        break;
    case 12:
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 13);
        }
        break;
    case 13:
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 12);
        }
        break;
    case 3:
    case 4:
    case 11:
        break;
    }
    func_80800A1C_chcaptainblubber(arg0);
    func_8080143C_chcaptainblubber(arg0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800580_chcaptainblubber.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800A1C_chcaptainblubber.s")

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ChCaptainBlubberUnk;

extern ChCaptainBlubberUnk D_80801654_chcaptainblubber[];
void _chbadshad_entrypoint_1(Actor*, f32*, f32);

void func_8080143C_chcaptainblubber(Actor* arg0)
{
    f32 sp24[3];

    if (D_80801654_chcaptainblubber[arg0->unk70_10].unk0 == 0x1C0) {
        _subaddieskeleton_entrypoint_0(arg0, 3, sp24);
        sp24[1] = 0.0f;
    } else {
        ml_vec3f_assign_value(sp24, arg0->position[0], 0.0f, arg0->position[2]);
    }
    _chbadshad_entrypoint_1(arg0, sp24, arg0->scale * 2.0f);
}

void func_808014C8_chcaptainblubber(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
extern ActorData D_8080176C_chcaptainblubber;
ActorData* chcaptainblubber_entrypoint_0()
{
    return &D_8080176C_chcaptainblubber;
}
