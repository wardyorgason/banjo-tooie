#include "common.h"

extern ActorData D_80800280_chicestationbits;
ActorData* chicestationbits_entrypoint_0()
{
    return &D_80800280_chicestationbits;
}
extern ActorData D_808002C8_chicestationbits;
ActorData* chicestationbits_entrypoint_1()
{
    return &D_808002C8_chicestationbits;
}
extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);
extern void _chswitch_entrypoint_9(Actor*);

void func_80800018_chicestationbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0x1CF);
    _chswitch_entrypoint_9(arg0);
    _chswitch_entrypoint_8(arg0, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/icestationbits/func_80800050_chicestationbits.s")
#else
// NONMATCHING: ret is allocated to v1 instead of v0 (li v1 / move v1,zero, plus a final move v0,v1)
extern s32 _chswitch_entrypoint_10(Actor*, s32, s32);
extern void _glcutDll_entrypoint_6(u32, u32);
extern u32 character_getActiveIndex(void);
extern s32 func_800F6B94(s32);

s32 func_80800050_chicestationbits(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    switch (arg1) {
    case 7:
        _glcutDll_entrypoint_6(0x12A, 0x48);
        ret = 1;
        break;
    case 0x91:
        if (func_800F6B94(character_getActiveIndex()) == 0) {
            ret = 0;
            break;
        }
    default:
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return ret;
}
#endif

extern void ml_vec3f_clear(f32*);
extern void func_80103014(Actor*);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_6(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);
extern void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
extern void _chdoormake_entrypoint_12(Actor*, s32, s32);
extern s32 flag_getValue(s32);
extern s32 _glcutDll_entrypoint_19(u32);

void func_808000D4_chicestationbits(Actor* arg0)
{
    f32 temp_f0;

    temp_f0 = arg0->rotation[1];
    if (arg0->unk74_7 == 0x32) {
        temp_f0 += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, temp_f0, 0.0f, 600.0f, 0x20, 0x1CF) != 0) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 0.5f);
        _chdoormake_entrypoint_12(arg0, 0, 0x48);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 9);
            _chdoormake_entrypoint_9(arg0, 0, 0, 0x900);
        }
    }
    if (flag_getValue(0x1CF) != 0) {
        if (_glcutDll_entrypoint_19(0x48) == 0) {
            actor_mark_delete(arg0);
        }
    }
}



extern void func_80103140(Actor*, u16, u16);
extern s32 _chdoor_entrypoint_1(Actor*, s32, s32);

void func_808001E0_chicestationbits(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    switch (arg1) {
    case 0x95:
        temp_v0 = (arg0->unk74_7 == 0x32) ? 0x872 : 0x873;
        func_80103140(arg0, temp_v0, arg0->unk0->unk16);
        break;
    case 0x9D:
        actor_mark_delete(arg0);
        break;
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}


