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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800580_chcaptainblubber.s")
#else
// NONMATCHING: only jump table / float constant .rodata labels (jtbl_, R_) differ
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_21(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 _capod_entrypoint_17(f32);
void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
void _suexpression_entrypoint_12(void*, f32, f32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
Actor* func_80108528(s32, f32[3], s32, Actor**);
extern f32 D_808016D8_chcaptainblubber[];
void func_80800078_chcaptainblubber(Actor*);

s32 func_80800580_chcaptainblubber(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* newActor;
    s32 dialogId;
    s32 speaker;

    switch (arg1) {
    case 0x95:
        _suexpression_entrypoint_7(arg0, 1, 0x64);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 30.0f, 15.0f);
        return 1;
    case 0x2E:
        switch (((s16*)&arg2)[0]) {
        case 0x106B:
        case 0x1006:
        case 0x1007:
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1008, 0x4E, arg0->position, 0x64);
            func_80102424(arg0, 2);
            return 1;
        case 0x1008:
            if (((s16*)&arg2)[1] > 0) {
                if (inventory_getValue(0x4E) <= 0) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x100A, 0xE, arg0->position, 0x64);
                } else {
                    func_80800078_chcaptainblubber(arg0);
                }
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1009, 0xE, arg0->position, 0x64);
            }
            return 1;
        case 0x1009:
        case 0x100A:
            func_80102424(arg0, 2);
            return 1;
        case 0x100B:
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x103F, 0x4E, arg0->position, 0x64);
            flag_setValueTrue(0xE0);
            inventory_addValue(0x4E, -1);
            return 1;
        case 0x103F:
            return 1;
        default:
            return 0;
        }
    case 0x30:
        if (((s16*)&arg2)[0] == 0x1006 || ((s16*)&arg2)[0] == 0x1007 || ((s16*)&arg2)[0] == 0x1008 || ((s16*)&arg2)[0] == 0x106B) {
            return 1;
        }
        return 0;
    case 0xE:
        if (_capod_entrypoint_17(0.3f) != 0) {
            func_80108B04(arg0, 0);
        }
        return 3;
    case 0xB:
        _capod_entrypoint_14();
        if (func_800C064C() != 0) {
            func_800C01A8(0x6B, 0);
            _capod_entrypoint_21(arg0->unk0, arg0->unk0, 4, 0x2011);
        }
        return 4;
    case 0x2F:
        switch (((s16*)&arg2)[0]) {
        case 0x100B:
            func_800C01A8(0x6B, 0);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0, 0x6010);
            func_800FC6B0(0xE);
            return 1;
        case 0x103F:
            arg0->unk64_19 = 1;
            break;
        default:
            break;
        }
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_808016D8_chcaptainblubber, arg0->scale);
        return 1;
    case 0x3D:
        newActor = func_80108528(0x1F0, (f32*)arg0->actorData, (s32)arg0->unk54, &arg0);
        newActor->unk74_7 = 0x33;
        if (func_800DB9B0() != 0) {
            _chappearfx_entrypoint_1(newActor, 0x20, 0, 1.0f);
        }
        if (arg2 != 0) {
            func_800FFA88(arg0->unk0);
        }
        return 1;
    case 0x32:
        dialogId = 0;
        speaker = 0xE;
        switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(0xDF) != 0) {
                dialogId = 0x1007;
            } else {
                flag_setValueTrue(0xDF);
                switch (character_getTransform(character_getActiveIndex())) {
                case 1:
                    dialogId = 0x1006;
                    break;
                case 0xA:
                    dialogId = 0x106B;
                    break;
                }
            }
            break;
        case 2:
            dialogId = 0x1008;
            speaker = 0x4E;
            break;
        }
        if (dialogId != 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, dialogId, speaker, arg0->position, 0x64);
        }
        arg0->unk64_20 = 0;
        return 1;
    case 0x31:
    case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C:
    case 0x3E: case 0x3F: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
    case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51:
    default:
        return 0;
    }
}
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} ChCaptainBlubberUnk;

typedef struct {
    f32 v[3];
} BlubberVec3;

typedef struct {
    f32 v[4];
} BlubberVec4;

typedef struct {
    f32 v[7];
} BlubberVec7;

extern ChCaptainBlubberUnk D_80801654_chcaptainblubber[];
extern BlubberVec4 D_808016E8_chcaptainblubber;
extern BlubberVec3 D_808016F8_chcaptainblubber;
extern BlubberVec3 D_80801704_chcaptainblubber;
extern BlubberVec3 D_80801710_chcaptainblubber;
extern BlubberVec7 D_8080171C_chcaptainblubber;
extern BlubberVec3 D_80801738_chcaptainblubber;
extern s32 D_80801744_chcaptainblubber;

void func_800C3F48(u32);
void func_800C4140(u32, f32 *, u32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/captainblubber/func_80800A1C_chcaptainblubber.s")
#else
// NONMATCHING: temp registers (switch value in v0 vs v1), the extra move before each sll 21, one spill slot 4 low (0x28 vs 0x2C), .rodata vs R_ labels
void func_80800A1C_chcaptainblubber(Actor *arg0)
{
    s32 flag = 0;
    BlubberVec4 sp9C;
    BlubberVec3 sp90;
    BlubberVec3 sp84;
    BlubberVec3 sp78;
    BlubberVec7 sp5C;
    BlubberVec3 sp50;
    BlubberVec3 sp44;
    BlubberVec3 sp38;
    s32 r;

    switch (D_80801654_chcaptainblubber[arg0->unk70_10].unk0) {
    case 0x159:
        sp9C = D_808016E8_chcaptainblubber;
        if (func_80101E4C(arg0, sp9C.v)) {
            func_800C4140((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f)) << 21) + 0x119564, arg0->position, 0x4B000FA);
            func_800C4140((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f)) << 21) + 0x119614, arg0->position, 0x4B000FA);
        }
        if (func_80101E14(arg0, 0.22f)) {
            func_800C4140(0x4CB194E3, arg0->position, 0x4B000FA);
        } else if (func_80101E14(arg0, 0.4f)) {
            func_800C4140(0x4CB194E4, arg0->position, 0x4B000FA);
        }
        break;
    case 0x1C0:
        if (func_80101E14(arg0, 0.14f)) {
            func_800C4140(0x7FF19612, arg0->position, 0x4B000FA);
        } else if (func_80101E14(arg0, 0.55f)) {
            flag = 1;
            func_800C4140((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x1B5C50, arg0->position, 0x4B000FA);
        }
        break;
    case 0x15A:
        sp90 = D_808016F8_chcaptainblubber;
        sp84 = D_80801704_chcaptainblubber;
        if (arg0->unk70_10 == 0xB) {
            if (func_80101E14(arg0, 0.24f)) {
                func_800C3F48((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x9C612);
            }
        } else if (func_80101E4C(arg0, sp90.v)) {
            if (arg0->unk70_10 == 9) {
                func_800C3F48(0x7FE7D612);
            } else {
                func_800C4140(0x7FE7D612, arg0->position, 0x4B000FA);
            }
        }
        if (func_80101E4C(arg0, sp84.v)) {
            flag = 1;
            func_800C4140((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x177450, arg0->position, 0x4B000FA);
        }
        break;
    case 0x1BF:
        sp78 = D_80801710_chcaptainblubber;
        if (func_80101E4C(arg0, sp78.v)) {
            flag = 1;
            func_800C4140((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x119451, arg0->position, 0x4B000FA);
        }
        break;
    case 0x17B:
        sp5C = D_8080171C_chcaptainblubber;
        sp50 = D_80801738_chcaptainblubber;
        if (func_80101E4C(arg0, sp5C.v)) {
            flag = 1;
            r = rand_iBounded(0x36B0, 0x3E81);
            func_800C4140(((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + ((((r >> 5) & 0x3FF)) << 11)) + 0x451,
                          arg0->position, 0x4B000FA);
        }
        break;
    case 0x16D:
        if (func_80101E14(arg0, 0.07f)) {
            func_800C4140(0x7FF19612, arg0->position, 0x4B000FA);
        } else if (func_80101E14(arg0, 0.9f)) {
            flag = 1;
            func_800C4140((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x9C451, arg0->position, 0x4B000FA);
        }
        break;
    }
    if (flag) {
        _subaddieskeleton_entrypoint_0(arg0, 0x14, sp38.v);
        _subaddieskeleton_entrypoint_0(arg0, 6, sp44.v);
        func_800BBCB8(sp38.v, 0, 1.0f, 1, &D_80801744_chcaptainblubber);
        func_800BBCB8(sp44.v, 0, 1.0f, 1, &D_80801744_chcaptainblubber);
    }
}
#endif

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
