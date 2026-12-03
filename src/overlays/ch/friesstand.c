#include "ch/friesstand.h"
#include "core2/1EDA900.h"

extern ActorData D_80800EC8_chfriesstand;
ActorData* chfriesstand_entrypoint_0()
{
    return &D_80800EC8_chfriesstand;
}
extern ActorData D_80800F10_chfriesstand;
ActorData* chfriesstand_entrypoint_1()
{
    return &D_80800F10_chfriesstand;
}
extern ActorData D_80800F58_chfriesstand;
ActorData* chfriesstand_entrypoint_2()
{
    return &D_80800F58_chfriesstand;
}
extern ActorData D_80800FA0_chfriesstand;
ActorData* chfriesstand_entrypoint_3()
{
    return &D_80800FA0_chfriesstand;
}
void func_80800030_chfriesstand(Actor* arg0)
{
    Actor* other;

    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(arg0, 5);
    } else {
        arg0->unk64_16 = flag_getValue(0xA0);
    }
    func_80103110(arg0, arg0->unk64_16);
    other = _subaddiefind_entrypoint_2(0x331, 0);
    if (other != 0) {
        ml_vec3f_copy((f32 *)arg0->actorData, other->position);
        ((f32 *)arg0->actorData)[1] = arg0->position[1];
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friesstand/func_808000C4_chfriesstand.s")

void func_80800398_chfriesstand(Actor* arg0)
{
    func_80800970_chfriesstand(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friesstand/func_808003B8_chfriesstand.s")

extern u32 D_80801000_chfriesstand;
extern u32 D_8080100C_chfriesstand;
void func_808005F0_chfriesstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80801000_chfriesstand, &D_8080100C_chfriesstand);
}

extern u32 D_8080102C_chfriesstand;
extern u32 D_80801038_chfriesstand;
extern u32 D_80801044_chfriesstand;
extern u32 D_80801050_chfriesstand;
extern u32 D_8080101C_chfriesstand;
extern u32 D_8080105C_chfriesstand;
void func_80800620_chfriesstand(Actor* arg0)
{
    f32* pos;

    pos = arg0->position;
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_8080102C_chfriesstand, 0.08f);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80801038_chfriesstand, 0.23f);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80801044_chfriesstand, 0.34f);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80801050_chfriesstand, 0.42f);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_8080101C_chfriesstand, &D_8080105C_chfriesstand);
}

extern s32 D_8080106C_chfriesstand[];
s32 _subaddieskeleton_entrypoint_3(Unk80132ED0 *, s32, f32 *);
s32 func_800B53A4(s32);
void func_800BA22C(s32, s32);
void func_800BA610(s32, s32, s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friesstand/func_808006D4_chfriesstand.s")
#else
// NONMATCHING: only scheduling differs: `move s0,v0` (handle) lands one slot before `sw t6,16(sp)` in both blocks
void func_808006D4_chfriesstand(Actor *arg0) {
    f32 sp3C[3];
    s32 handle;

    if (func_80101E14(arg0, 0.345f)) {
        if (!_subaddieskeleton_entrypoint_3(arg0->unk0, 4, sp3C)) {
            return;
        }
        ml_translateAngleDist(sp3C, arg0->rotation[1], 20.0f);
        handle = func_800B53A4(0xC);
        func_800BABB8(handle, sp3C, NULL, arg0->scale, D_8080106C_chfriesstand);
        func_800BA610(handle, -0x64, -0x64);
        func_800BA994((unkStruct800BA198 *)handle, 0xF, arg0->rotation[1] - 50.0f, arg0->scale * 300.0f,
                      0x14, arg0->rotation[1] + 50.0f, arg0->scale * 450.0f);
        func_800BA22C(handle, 0xC);
    }
    if (func_80101E14(arg0, 0.43f)) {
        if (!_subaddieskeleton_entrypoint_3(arg0->unk0, 4, sp3C)) {
            return;
        }
        handle = func_800B53A4(5);
        func_800BABB8(handle, sp3C, NULL, arg0->scale * 1.2f, D_8080106C_chfriesstand);
        func_800BA610(handle, -0x320, -0x3E8);
        func_800BA994((unkStruct800BA198 *)handle, -0x19, (arg0->rotation[1] + 90.0f) - 10.0f, arg0->scale * 200.0f,
                      -0xF, (arg0->rotation[1] + 90.0f) + 10.0f, arg0->scale * 400.0f);
        func_800BA22C(handle, 5);
    }
}
#endif

void func_80800904_chfriesstand(Actor* arg0)
{
    void* mem;

    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_entrypoint_7(arg0, 1, 0x51);
        mem = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_12(mem, 50.0f, 20.0f);
        mem = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_17(mem, 0x3E8);
    }
}

void func_80800970_chfriesstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
extern u32 D_80801088_chfriesstand;
extern u32 D_80800E50_chfriesstand;
void func_808009A4_chfriesstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80801088_chfriesstand, (s32)&D_80800E50_chfriesstand, 5) != 0) {
        func_80090734(1, arg0->position);
    }
}

void func_808009F0_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x10E0:
            _capod_entrypoint_14();
            arg0->unk6C_0 = 0;
            func_80102424(arg0, 1);
            break;
        case 0x10FD:
        case 0x110B:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;
        default:
            if (arg0->unk3C != 0) {
                if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80800E50_chfriesstand, 5) == 2) {
                    func_80102424(arg0, 4);
                    func_80102424(func_80106790(arg0->unk3C), 2);
                    break;
                }
            }
            arg0->unk6C_0 = 0;
            func_80102424(arg0, 1);
            func_80090708(0);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friesstand/func_80800AEC_chfriesstand.s")
#else
// NONMATCHING: frame 8 bytes too small; the two f32[3] locals sit 8 bytes lower on the stack
void func_80800AEC_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk3C == 0) {
        return;
    }
    if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80800E50_chfriesstand, 5) != 2) {
        return;
    }
    func_8010D254(sp28);
    ml_vec3f_copy(sp34, arg0->position);
    ml_translateAngleDist(sp34, arg0->rotation[1], 255.0f);
    if (ml_vec3f_distance(sp28, sp34) < 50.0f) {
        func_80090708(0);
        func_8008F8B0();
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F990((s32)sp34, 170.0f);
    }
}
#endif

void func_80800BB0_chfriesstand(Actor* arg0)
{
    Actor* other;
    s32 sp20[3];

    other = func_801084B0(0x32E, &arg0);
    func_80102FDC(other, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, sp20);
    _subaddiefade_entrypoint_11(other, sp20);
    arg0->unk3C = other->unk0;
    other->unk64_16 = arg0->unk64_16;
}

void func_80800C34_chfriesstand(s32 arg0) 
{
}
void func_80800C3C_chfriesstand(Actor* arg0)
{
    s32 ret;

    if (map_getCurrent() == 0x124) {
        func_8010A624(arg0);
    }
    arg0->position[1] -= 225.0f;
    if (_glcutDll_entrypoint_20() != 0) {
        ret = -1;
        func_80101FDC(arg0, 4);
    } else {
        ret = 0xA0;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, ret) != 0) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800CF0_chfriesstand(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_0A0_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 _chswitch_entrypoint_10(Actor*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friesstand/func_80800D1C_chfriesstand.s")
#else
// NONMATCHING: return value kept in $v1 with a move at the end, and a final b/lw epilogue swap
s32 func_80800D1C_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg1 == 7) {
        event_sendToActorsOfType(0x331, 7, 0);
        event_sendToActorsOfType(0x32D, 0xA, 0);
        ret = 1;
    } else {
        ret = _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return ret;
}
#endif
