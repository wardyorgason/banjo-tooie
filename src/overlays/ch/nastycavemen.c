#include "common.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "su/baddieaudioquick.h"

extern s32 func_8008FB10(f32*, f32, f32, f32);
extern s32 func_800902E4(f32*, f32, s32, Actor**);
extern s32 func_800F55FC(s32);
extern s32 _glcutDll_entrypoint_19(u32);
extern void _chbadshad_entrypoint_1(Actor*, f32*, f32);
extern s32 func_80101E14(Actor*, f32);

extern ActorData D_808010E8_chnastycavemen;
ActorData* chnastycavemen_entrypoint_0()
{
    return &D_808010E8_chnastycavemen;
}
extern s32 activePlayer_includedInTransformMask(s32);
extern s32 _character_findCharOfTransform(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_8080000C_chnastycavemen.s")
#else
// NONMATCHING: register choice (a0/v1 vs t6/t7/v0) and branch-likely vs plain branch differ
s32 func_8080000C_chnastycavemen(void)
{
    return activePlayer_includedInTransformMask(0x10000) && _character_findCharOfTransform(1) == -1 && _character_findCharOfTransform(0xB) == -1;
}
#endif

extern s32 func_8008FE14(void);
extern u32 character_getActiveIndex(void);
extern s32 func_800F640C(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800060_chnastycavemen.s")
#else
// NONMATCHING: register choice (v1/a0 vs t6/v0/t7) and one instruction order differ
s32 func_80800060_chnastycavemen(void)
{
    return func_8008FE14() == 0x1D9 || func_800F640C(character_getActiveIndex(), 0x1D9);
}
#endif

s32 func_808000AC_chnastycavemen(s32 arg0, s32* arg1, s32* arg2)
{
    switch (arg0) {
    case 1:
    default:
        *arg1 = 0xC5;
        *arg2 = 3;
        break;
    case 2:
        *arg1 = 0x112;
        *arg2 = 5;
        break;
    case 5:
        *arg1 = 0x112;
        *arg2 = 0xD;
        break;
    }
    return 1;
}

typedef struct {
    u8 pad[0x436];
    s16 unk436;
} Unk80127194_chnastycavemen;
extern Unk80127194_chnastycavemen D_80127194;
extern void func_800900D0(s32);
extern void func_800904C8(s32);
extern s32 activePlayer_getTransformation(void);
extern u32 _gcgoto_entrypoint_1(u32, u32);
s32 func_8080010C_chnastycavemen(Actor* arg0)
{
    s32 a;
    s32 b;

    if (func_80800060_chnastycavemen()) {
        func_800900D0(0x1D9);
    }
    switch (activePlayer_getTransformation()) {
    case 0xA:
    case 0xB:
        func_800904C8(0x97);
        break;
    case 0x11:
        break;
    default:
        func_808000AC_chnastycavemen(D_80127194.unk436, &a, &b);
        _gcgoto_entrypoint_1(a, b);
        break;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800194_chnastycavemen.s")
#else
// NONMATCHING: boolean result chain ends in v1 (+ move v0,v1) instead of v0; delay-slot/scheduling only
extern s32 func_800F56AC(s32);
extern s32 func_800F6478(s32);
extern s32 func_800F651C(u32);
extern s32 func_800F72DC(u32);
extern s32 character_includedInTransformMask(s32, s32);
extern s32 character_isStable(s32);

s32 func_80800194_chnastycavemen(Actor* arg0, s32 arg1)
{
    s32 f[5];

    f[4] = character_includedInTransformMask(arg1, 0x10000) == 0;
    f[3] = func_800F651C(arg1);
    f[2] = character_isStable(arg1);
    f[1] = func_800F72DC(arg1);
    f[0] = func_800F56AC(arg1) == 0x10;
    return func_800F6478(arg1) && f[4] && f[0] && (f[1] || (f[2] && (u32)f[3] < 1));
}
#endif

extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
extern void func_80102424(Actor*, s32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void ml_vec3f_copy(f32*, f32*);
extern s32 D_80801130_chnastycavemen;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800268_chnastycavemen.s")
#else
// NONMATCHING: stack slot of mem is 0x34 instead of 0x30; jtbl label vs .rodata
void func_80800268_chnastycavemen(Actor* arg0, s32 arg1, s32 arg2)
{
    f32* mem;
    s32 dlg;

    if (arg0->unk70_10 == arg1) {
        return;
    }
    switch (arg1) {
    case 2:
        if (arg2) {
            _capod_entrypoint_13(arg0->unk0, 0, 5, 0x2830);
        } else {
            _capod_entrypoint_13(arg0->unk0, 0, 1, 0x30);
        }
        break;
    case 3:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801130_chnastycavemen);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17EE, 8, arg0->position, 0x96);
        break;
    case 4:
        if (activePlayer_getTransformation() == 0xB) {
            dlg = 0x1805;
        } else if (func_80800060_chnastycavemen()) {
            dlg = 0x17DB;
        } else {
            dlg = 0x17DA;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, dlg, 0x6C, arg0->position, 0x96);
        break;
    case 5:
        mem = actor_getAdditionalMem(arg0, 0);
        ml_vec3f_copy(mem, arg0->position);
        ml_vec3f_copy(mem + 3, arg0->rotation);
        ml_vec3f_copy(mem + 6, mem);
        ml_vec3f_copy(mem + 9, mem + 3);
        break;
    case 6:
        arg0->unk64_20 = 1;
        break;
    default:
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808003FC_chnastycavemen.s")
#else
// NONMATCHING: frame size 0x30 vs 0x38 and stack slot offsets differ
extern void ml_vec3f_copy(f32*, f32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_80105BAC(Actor*);
extern void func_80105230(Actor*, s32);
extern void func_80105834(Actor*);
extern s32 func_80105A5C(Actor*);
extern void func_80800268_chnastycavemen(Actor*, s32, s32);
extern void _glcutDll_entrypoint_17();
void func_808003FC_chnastycavemen(Actor* arg0)
{
    f32* mem;
    f32* rot;

    mem = actor_getAdditionalMem(arg0, 0);
    rot = arg0->rotation;
    ml_vec3f_copy(arg0->position, mem + 6);
    ml_vec3f_copy(rot, mem + 9);
    func_80105BAC(arg0);
    func_80105230(arg0, 0);
    func_80105834(arg0);
    ml_vec3f_copy(mem + 6, arg0->position);
    ml_vec3f_copy(mem + 9, rot);
    ml_vec3f_copy(arg0->position, mem);
    ml_vec3f_copy(rot, mem + 3);
    if (func_80105A5C(arg0)) {
        func_80800268_chnastycavemen(arg0, 6, 1);
        _glcutDll_entrypoint_17();
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808004C4_chnastycavemen.s")
#else
// NONMATCHING: vec[] stack slot 0x34 vs 0x38 (frame 0x48 vs 0x48) and float literals land in .rodata vs their R_ labels
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern s32 func_8010262C(Unk80132ED0*, u32);
extern void func_800E0C20(void*, u8, f32, f32, f32, f32);
extern void func_800E0AFC(void*, u8, f32, f32, f32, f32);
extern f32 func_800F1DCC(f32, f32);
typedef struct {
    f32 unk0[6];
    f32 unk18[3];
    f32 unk24[3];
} LocalMem808004C4;
void func_808004C4_chnastycavemen(Actor* arg0)
{
    LocalMem808004C4* mem;
    void* anim;
    f32 vec[3];

    if ((s32)arg0->unk70_10 < 5) {
        return;
    }
    if (arg0->unk0->unk10 == 0) {
        return;
    }
    mem = actor_getAdditionalMem(arg0, 0);
    anim = (void*)func_8010262C(arg0->unk0, 6);
    ml_getdiff_vec3f(vec, mem->unk18, arg0->position);
    ml_vec3f_apply_scale(vec, 0.1f);
    func_800E0C20(anim, 3, 1.0f, vec[0], vec[1], vec[2]);
    vec[0] = func_800F1DCC(mem->unk24[0], arg0->rotation[0]);
    vec[1] = func_800F1DCC(mem->unk24[1], arg0->rotation[1]);
    vec[2] = func_800F1DCC(mem->unk24[2], arg0->rotation[2]);
    func_800E0AFC(anim, 3, 1.0f, vec[0], vec[1], vec[2]);
    func_800E0C20(anim, 0x56, -1.0f, -1.65625f, 20.34375f, -7.125f);
    func_800E0AFC(anim, 0x56, -1.0f, 10.59375f, 91.59375f, 0.0f);
    func_800E0C20(anim, 0x5A, -1.0f, -3.90625f, -13.9375f, 27.56325f);
    func_800E0AFC(anim, 0x5A, -1.0f, -91.203125f, -15.09375f, 13.09375f);
}
#endif

extern s32 D_80801138_chnastycavemen[];
extern s32 D_80801144_chnastycavemen[];
extern s32 D_80801150_chnastycavemen[];
extern s32 D_80801158_chnastycavemen[];
extern s32 D_80801164_chnastycavemen[];
extern s32 D_80801174_chnastycavemen[];
extern s32 D_8080117C_chnastycavemen[];
extern s32 D_8080118C_chnastycavemen[];

// NONMATCHING: see notes/ds1-func_80016C00.md (nastycavemen)
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_8080067C_chnastycavemen.s")
#else
// NONMATCHING: float literals land in .rodata vs R_808010A0 (the file's earlier functions are still asm) and the
// 0.0367f for func_80101E14 reloads from .rodata; jtbl label vs .rodata; registers/scheduling only otherwise, calls
// and their order identical
void func_8080067C_chnastycavemen(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    void* cut = (void*)_glcutDll_entrypoint_19(0x34);
    s32 state;
    s32 next;

    if (arg0->unk70_10 != 6) {
        func_8008FB10(arg0->position, 150.0f, 0.0f, 100.0f);
        if ((s32)(func_800F55FC(character_getActiveIndex()) << 4) < 0) {
            func_800902E4(arg0->position, -1.0f, 0x1D9, &arg0);
        }
    }
    state = arg0->unk70_10;
    switch (state) {
    case 1:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801138_chnastycavemen, 0.6f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801144_chnastycavemen, 0.05f);
        if (func_80800194_chnastycavemen(arg0, character_getActiveIndex())) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801150_chnastycavemen);
            func_80800268_chnastycavemen(arg0, 2, 0);
        }
        break;
    case 2:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801158_chnastycavemen, 0.01f);
        if (func_80101DDC(arg0)) {
            if (cut) {
                next = 4;
            } else {
                next = 3;
            }
            func_80800268_chnastycavemen(arg0, next, cut);
        }
        break;
    case 3:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801174_chnastycavemen, D_80801164_chnastycavemen);
        if ((s32)(*(u32*)((u8*)arg0 + 0x74) << 1) < 0 && (s32)(*(u32*)((u8*)arg0 + 0x74) << 2) < 0) {
            if (!func_8080010C_chnastycavemen(arg0)) {
                _capod_entrypoint_14();
            }
            *(u8*)((u8*)arg0 + 0x74) &= ~0x20;
            if (arg0->unk74_31) {
                arg0->unk74_30 = 1;
            } else {
                arg0->unk74_30 = 0;
            }
        }
        break;
    case 4:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080118C_chnastycavemen, D_8080117C_chnastycavemen);
        if (func_80101E14(arg0, 0.0367f)) {
            *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        }
        if (func_80101DDC(arg0)) {
            func_80800268_chnastycavemen(arg0, 5, cut);
        }
        break;
    case 5:
        func_808003FC_chnastycavemen(arg0);
        break;
    case 6:
        arg0->position[1] = -5000.0f;
        break;
    }
    func_808004C4_chnastycavemen(arg0);
    if (arg0->unk70_10 == 5) {
        _chbadshad_entrypoint_1(arg0, (f32*)(mem + 0x18), 1.0f);
    } else if (arg0->unk70_10 != 6) {
        _chbadshad_entrypoint_1(arg0, (f32*)(mem + 0x18), 1.0f);
    }
}
#endif

extern s32 func_800EA090(void);
extern s32 activePlayer_includedInTransformMask(s32);
void func_80800968_chnastycavemen(void)
{
    s32 val = func_800EA090();

    if (D_80127194.unk436 == 0 || (val != 0 && activePlayer_includedInTransformMask(0x10000) == 0)) {
        D_80127194.unk436 = val;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_808009BC_chnastycavemen.s")
#else
// NONMATCHING: scheduling only (lw ret and the bnez delay slot placement around the sb)
extern s32 _glcutDll_entrypoint_19(u32);
extern void func_80105A9C(Actor*, f32);
extern s32 flag_getValue(s32);
extern void func_800FFA88(Unk80132ED0*);
extern Prop* _gccubesearch_entrypoint_1(s32, f32*);
extern void _gspropctrl_entrypoint_11(Prop*, f32*);
extern void func_80108A30(s32, s32*, f32, s32);

s32 func_808009BC_chnastycavemen(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;
    Prop* prop;

    switch (arg1) {
    case 0x95:
        ret = _glcutDll_entrypoint_19(0x34);
        func_80800968_chnastycavemen();
        func_80105A9C(arg0, 440.0f);
        *(u8*)((u8*)arg0 + 0x95) |= 1;
        if (ret == 0) {
            if (flag_getValue(0x5A)) {
                func_800FFA88(arg0->unk0);
            } else if (!func_800F640C(character_getActiveIndex(), 0x1D9)) {
                prop = _gccubesearch_entrypoint_1(0x1C0, arg0->position);
                _gspropctrl_entrypoint_11(prop, arg0->actorData);
                func_80108A30(0x1D9, (s32*)arg0->actorData, (f32)prop->FlagOrRotation, 0);
            }
        } else {
            ((void (*)(Actor*, s32))func_80800268_chnastycavemen)(arg0, 2);
        }
        break;
    case 0xB:
        arg0->unk74_29 = 1;
        return 3;
    case 0x2E:
        arg0->unk74_30 = 1;
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern void func_800DF3E0();
extern void func_800DF440(s32);
extern void func_800DF744(s32, s32);
extern void func_80101870(Actor*, void*);
void func_80800B10_chnastycavemen(Actor* arg0, void* arg1)
{
    func_800DF3E0();
    func_800DF744(5, 2);
    func_800DF744(6, 2);
    func_800DF744(8, 1);
    func_800DF744(4, arg0->unk64_20 ? 0 : 2);
    func_800DF744(7, arg0->unk64_20 ? 2 : 0);
    if (arg0->unk70_10 == 5) {
        func_800DF440(0);
    }
    func_80101870(arg0, arg1);
}

extern ActorData D_808011BC_chnastycavemen;
ActorData* chnastycavemen_entrypoint_1()
{
    return &D_808011BC_chnastycavemen;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800BE0_chnastycavemen.s")
#else
// NONMATCHING: frame 0x48 vs 0x40, `dialog`/mem spill slots 8 bytes low, and two mul.s operand orders swapped
extern void _sudeflect_entrypoint_1(f32*, f32, f32, f32, s32);
extern s32 func_8010C9FC(f32*, s32, s32, s32);
extern s32 activePlayer_includedInTransformMask(s32);
extern s32 func_8008FF6C(void);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
extern s32 _subaddiedialog_entrypoint_5(f32*, s32, s32, s32);
extern f32 func_80101F24(Actor*);
extern f32 func_800F3780(f32, s32*, s32);
extern s32 D_80801204_chnastycavemen[];
extern void func_80105A9C(Actor*, f32);
extern void func_80105BAC(Actor*);
extern void func_80105834(Actor*);
extern void func_80105230(Actor*, s32);
extern s32 func_80105A5C(Actor*);
extern f32 func_800F1DCC(f32, f32);
extern void func_80090708(s32);
extern void func_80102424(Actor*, s32);
void func_80800BE0_chnastycavemen(Actor* arg0)
{
    void* mem;
    s32 dlg;
    f32 anim;

    mem = actor_getAdditionalMem(arg0, 1);
    _sudeflect_entrypoint_1(arg0->position, arg0->scale * 300.0f, 0.0f, arg0->scale * 150.0f, 0xE);
    _suexpression_entrypoint_10(mem, arg0->unk0, 0);
    switch (arg0->unk70_10) {
    case 1:
        if (func_8010C9FC(arg0->position, 0x190, 0x190, -0xC8)) {
            if (activePlayer_includedInTransformMask(0x10000) == 0) {
                if (func_80800060_chnastycavemen()) {
                    dlg = 0x17EF;
                } else if (func_8008FF6C() == 0xF) {
                    dlg = 0x17F0;
                } else {
                    dlg = 0x17F1;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, dlg, 0xA, arg0->position, 0x96);
                func_80102424(arg0, 2);
            }
        }
        break;
    case 2:
        break;
    case 3:
        anim = func_80101F24(arg0);
        anim = func_800F3780(anim, D_80801204_chnastycavemen, 5);
        func_80105A9C(arg0, anim * (150.0f * arg0->scale));
        func_80105BAC(arg0);
        func_80105834(arg0);
        func_80105230(arg0, 0);
        arg0->rotation[1] = func_800F1DCC(arg0->rotation[1], 180.0f);
        if (func_80105A5C(arg0)) {
            func_80090708(0);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        if (func_8010C9FC(arg0->position, 0x258, 0x190, -0xC8)) {
            if (activePlayer_includedInTransformMask(0x10000) == 0) {
                dlg = 0;
                if (func_80800060_chnastycavemen()) {
                    dlg = 0x17EF;
                } else if (func_8008FF6C() == 0xF) {
                    dlg = 0x17F0;
                } else if (_subaddiedialog_entrypoint_5(arg0->position, 0x190, 0x2D, 0)) {
                    dlg = 0x1804;
                }
                if (dlg != 0) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, dlg, 0xA, arg0->position, 0x96);
                    func_80102424(arg0, 2);
                }
            }
        }
        break;
    }
}
#endif

extern s32 func_801017D0(Actor*);
extern s32 func_80101808(Actor*, s32 (*)(Actor*));
void func_80800E68_chnastycavemen(Actor* arg0, s32 arg1)
{
    func_80101808(arg0, func_801017D0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nastycavemen/func_80800E90_chnastycavemen.s")
#else
// NONMATCHING: original keeps arg0 and temp on the stack (reloaded before each call); this keeps them in s0
extern s32 func_801015D0(Actor*);
extern void func_80102424(Actor*, s32);
extern void func_8010573C(Actor*, f32);
extern f32 func_800F1DCC(f32, f32);
extern void func_80090708(s32);
extern s32 flag_getValue(s32);
extern s32 func_800EA090(void);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800DF3E0();
extern void func_800DF744(s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
} NastyCavemenArg2;

s32 func_80800E90_chnastycavemen(Actor* arg0, s32 arg1, NastyCavemenArg2 arg2)
{
    void* temp;

    switch (arg1) {
    case 0x95:
        actor_getAdditionalMem(arg0, 1);
        func_80800968_chnastycavemen();
        if (func_8080000C_chnastycavemen()) {
            func_80102424(arg0, 1);
        } else if (flag_getValue(0x184)) {
            func_8010573C(arg0, 1.0f);
            arg0->rotation[1] = func_800F1DCC(arg0->rotation[1], 180.0f);
            func_80102424(arg0, 4);
        } else if (func_800EA090() == 5) {
            func_80102424(arg0, 1);
        }
        _suexpression_entrypoint_7(arg0, 1, 0x96);
        temp = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_12(temp, 60.0f, 15.0f);
        _suexpression_entrypoint_17((s32)temp, 0x320);
        break;
    case 0x2E:
        if (arg2.unk0 == 0x17EF || arg2.unk0 == 0x17F0) {
            func_8080010C_chnastycavemen(arg0);
        } else {
            func_80090708(arg2.unk0);
            func_80102424(arg0, 3);
        }
        break;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF3E0();
        func_800DF744(5, 2);
        func_800DF744(6, 2);
        func_800DF744(8, 2);
        func_800DF744(4, 3);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_8080103C_chnastycavemen(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}
