#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EE5DF0.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"

s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_1(void*, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_8(void*, s32);
s32 _sumumbofx_entrypoint_10(void*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);
void func_80800150_chgoldstatue(Actor *, s32);

void func_80800000_chgoldstatue(Actor *arg0)
{
    void *mem;

    _sumumbofx_entrypoint_0(arg0, 1, 0x2D, (s16)_chmumbopad_entrypoint_0(2));
    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 0.65f);
    if (!flag_getValue(0x57C)) {
        _sumumbofx_entrypoint_15(mem, 3.0f);
    } else {
        _sumumbofx_entrypoint_15(mem, 0.25f);
    }
}

void func_80800094_chgoldstatue(s32 arg0)
{
    _sumumbofx_entrypoint_1(arg0,1);
}

void func_808000B4_chgoldstatue(Actor *arg0, s32 arg1)
{
    void *mem;
    s32 t;

    mem = actor_getAdditionalMem(arg0, 1);
    func_80101870(arg0, arg1);
    if (mem != NULL) {
        t = _sumumbofx_entrypoint_10(mem);
        _sumumbofx_entrypoint_8(mem, arg1);
        func_800DF5D8(0xFF, (s32)(t * 0.5f + 128.0f), 0xFF, 0xFF);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/statue/func_80800150_chgoldstatue.s")

void func_808002C8_chgoldstatue(Actor *arg0)
{
    _subaddieDll_entrypoint_1(arg0);
    if (func_8010D278() == 0xE) {
        func_80800150_chgoldstatue(arg0, 6);
    } else {
        flag_setValueFalse(0x9DE);
        if (_glcutDll_entrypoint_20()) {
            func_80800150_chgoldstatue(arg0, 7);
        }
    }
}

extern Vec3f D_80800910_chgoldstatue;
extern Vec3f D_8080091C_chgoldstatue;
extern Vec3f D_80800928_chgoldstatue;
extern Vec3f D_80800934_chgoldstatue;
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
s32 _sumumbofx_entrypoint_5(void*, f32);
void _sumumbofx_entrypoint_6(void*, f32, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
void _sumumbofx_entrypoint_14(void*);
void _sumumbofx_entrypoint_17(void*, f32);
f32 _sumumbofx_entrypoint_21(void*);

void func_8080032C_chgoldstatue(Actor *arg0)
{
    Vec3f sp64 = D_80800910_chgoldstatue;
    Vec3f sp58;
    Vec3f sp4C = D_8080091C_chgoldstatue;
    Vec3f sp40 = D_80800928_chgoldstatue;
    Vec3f sp34 = D_80800934_chgoldstatue;
    void *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 2, sp58.f);
        _sumumbofx_entrypoint_7(mem, 175.0f, 0, 0x14, &sp40, &sp58, &sp64);
        _sumumbofx_entrypoint_6(mem, 150.0f, 150.0f, 0x15, 0x23, &sp34, &sp58, &sp64);
        _sumumbofx_entrypoint_6(mem, 150.0f, 100.0f, 0x24, 0x2D, &sp4C, &sp58, &sp64);
        _sumumbofx_entrypoint_14(mem);
        if (arg0->unk70_10 == 2 && _sumumbofx_entrypoint_21(mem) == 0.0f && _sumumbofx_entrypoint_5(mem, 2.0f)) {
            _sumumbofx_entrypoint_17(mem, 1.0f);
            if (!flag_getValue(0x57C)) {
                func_80800150_chgoldstatue(arg0, 3);
            } else {
                func_80800150_chgoldstatue(arg0, 4);
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gold/statue/func_80800528_chgoldstatue.s")

extern ActorData D_80800990_chgoldstatue;
ActorData* chgoldstatue_entrypoint_0()
{
    return &D_80800990_chgoldstatue;
}
