#include "common.h"

extern s32 flag_getValue(s32 index);
extern void actor_mark_delete(Actor*);
extern void func_80105A9C(Actor*, f32);
extern void func_80102FDC(Actor*, f32);
extern void _capod_entrypoint_22();
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_80101FDC(Actor*, u32);
extern void _suexpression_entrypoint_12(void*, f32, f32);
extern s32 _suexpression_entrypoint_7(Actor*, u32, s16);
extern void _suexpression_entrypoint_14(s32, f32, f32);
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern f32 D_80800458_chgobiwitchy[];
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern s32 _subaddiedialog_entrypoint_8(Actor*, f32[3], s32, s32, s32);
extern void _capod_entrypoint_21(Unk80132ED0*, s32, s32, s32);
extern int func_800DB9B0(void);
extern u32 character_getActiveIndex(void);
extern void func_800F82D4(s32, s32);
extern void flag_setValueFalse(s32);
extern s32 D_80800468_chgobiwitchy;
extern s32 D_808003C0_chgobiwitchy;
extern void _chgobicommon_entrypoint_0(Actor*);
extern void _chbadshad_entrypoint_2(Actor*, s32, f32, s32);
extern void func_8008FB10(f32*, f32, f32, f32);
extern void func_80105834(Actor*);
extern s32 func_80105A5C(Actor*);
extern void _capod_entrypoint_14(void);
extern u32 _gclevel_entrypoint_3(u32);
extern void _glcutDll_entrypoint_6(u32, u32);
void func_808002DC_chgobiwitchy(Actor*);

void func_8080024C_chgobiwitchy(Actor*, s32, s32);
extern ActorData D_80800410_chgobiwitchy;
ActorData* chgobiwitchy_entrypoint_0()
{
    return &D_80800410_chgobiwitchy;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_8080000C_chgobiwitchy.s")
#else
// NONMATCHING: switch value loaded into v0 instead of v1 (register only)
void func_8080000C_chgobiwitchy(Actor* arg0)
{
    s32 state;

    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(), arg0->unk0, 0);
    _chgobicommon_entrypoint_0(arg0);
    func_8008FB10(arg0->position, 240.0f, 0.0f, 150.0f);

    state = arg0->unk70_10;
    switch (state) {
    case 1:
        func_808002DC_chgobiwitchy(arg0);
        break;
    case 2:
        break;
    case 4:
        func_80105834(arg0);
        if (func_80105A5C(arg0) != 0) {
            actor_mark_delete(arg0);
            _capod_entrypoint_14();
            if (_gclevel_entrypoint_3(0x17) != 0) {
                _glcutDll_entrypoint_6(0x127, 0x47);
            }
        }
        break;
    }

    _chbadshad_entrypoint_2(arg0, 1, arg0->scale * 2.4f, 0);
}
#endif

s32 func_80800104_chgobiwitchy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    switch (arg1) {
    case 0x2E:
        func_8080024C_chgobiwitchy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_80800458_chgobiwitchy, arg0->scale);
        break;
    case 0x95:
        temp_v0 = _suexpression_entrypoint_7(arg0, 1, 0x38);
        _suexpression_entrypoint_12(temp_v0, 40.0f, 60.0f);
        _suexpression_entrypoint_14(temp_v0, 1.0f, 1.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_808001C8_chgobiwitchy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
typedef struct {
    u8 pad[0x95];
    u8 unk95;
} ChGobiWitchyLocal;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gobi/witchy/func_808001E8_chgobiwitchy.s")
#else
// NONMATCHING: temp registers one lower (t6/t7 vs original t7/t8) for the byte OR
void func_808001E8_chgobiwitchy(Actor* arg0)
{
    if (flag_getValue(0x97)) {
        actor_mark_delete(arg0);
    } else {
        func_80105A9C(arg0, 500.0f);
        func_80102FDC(arg0, 0.25f);
        ((ChGobiWitchyLocal*)arg0)->unk95 |= 1;
    }
}
#endif

void func_8080024C_chgobiwitchy(Actor* arg0, s32 arg1, s32 arg2)
{
    _capod_entrypoint_22();
    if (arg1 == 0x107B) {
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 0.0f, 0.0f);
        func_80101FDC(arg0, 4);
        _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2031);
    } else {
        func_80101FDC(arg0, 1);
    }
}
void func_808002DC_chgobiwitchy(Actor* arg0)
{
    s32 ret = 0;

    if (flag_getValue(0x97)) {
        if (func_800DB9B0() == 0) {
            func_800F82D4(character_getActiveIndex(), 0);
            flag_setValueFalse(0x87);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x107B, 0xE, 0, 0x38);
            func_80101FDC(arg0, 3);
            ret = 1;
        }
    } else {
        ret = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80800468_chgobiwitchy, (s32)&D_808003C0_chgobiwitchy, 5);
    }

    if (ret) {
        _capod_entrypoint_21(arg0->unk0, 0, 0xA, 0);
    }
}
