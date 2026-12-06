#include "ch/aliendad.h"
#include "su/baddieaudioquick.h"
#include "su/baddieaudioloop.h"
#include "core2/1EDCA30.h"
#include "su/baddiedialog.h"
#include "ca/pod.h"
#include "core2/1ED8C80.h"
#include "core2/1EB2840.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "su/expression.h"
#include "su/baddiefind.h"

extern ActorData D_80802674_chaliendad;
extern ActorData D_808026BC_chaliendad;
extern ActorData D_80802704_chaliendad;
extern s32 D_8080281C_chaliendad;
extern s32 D_80802834_chaliendad;
extern s32 D_80802824_chaliendad;
extern s32 D_808025C0_chaliendad;
extern s32 D_808025E4_chaliendad;
extern s32 D_808025D8_chaliendad;

void func_80801E80_chaliendad(Actor*);
void func_80800F28_chaliendad(Actor*);
void func_80801110_chaliendad(Actor*, s32, s32);
void func_80801220_chaliendad(Actor*, s32, s32*);
s32 func_80801254_chaliendad(Actor*, s32, s32);
void func_80801C60_chaliendad(Actor*);
void func_80801E28_chaliendad(Actor*);
void func_80801B9C_chaliendad(Actor*);
void func_808012AC_chaliendad(Actor*);
void func_808022CC_chaliendad(Actor*);
void _chbadshad_entrypoint_2(Actor*, s32, f32, s32);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern u32 D_80802764_chaliendad;
extern u32 D_80802774_chaliendad;
extern u32 D_80802784_chaliendad;
extern u32 D_80802794_chaliendad;
extern u32 D_808027A4_chaliendad;
extern s32 D_808027B4_chaliendad;
extern u32 D_8080274C_chaliendad;
extern u32 D_808027C0_chaliendad;
extern s32 D_808027CC_chaliendad;
extern s32 D_808027D4_chaliendad;
extern s32 D_808027FC_chaliendad;
extern s32 D_80802808_chaliendad;
extern s32 D_80802814_chaliendad;
Unk80132ED0* _chlifeforcespell_entrypoint_1(Actor**, f32*, s32, f32, s32);
void func_80801C9C_chaliendad(Actor*, s32, s32);
void func_80801324_chaliendad(Actor*, s32);
void func_8080142C_chaliendad(Actor*);
void func_8080152C_chaliendad(Actor*);
void func_80801868_chaliendad(Actor*);
s32 func_80801DD0_chaliendad(void);
void func_80801D40_chaliendad(Actor*, s32, s32, s32);
void func_80802218_chaliendad(Actor*);
void func_80802284_chaliendad(Actor*);
void func_80801BD4_chaliendad(Actor*);
void* func_80105494(Actor*);
void func_800E39A8(s32, s32);
void func_800DF744(s32, s32);
void ml_translateAngleDist_3D(f32*, f32, f32, f32);
void _subaddiefade_entrypoint_9(Actor*, s32*);
void _subaddiefade_entrypoint_11(Actor*, s32*);
void _chlifeforcespell_entrypoint_2(Actor*, Unk80132ED0*, s32*);
void func_80101870(Actor*, void*);

ActorData* chaliendad_entrypoint_0(void) {
    return &D_80802674_chaliendad;
}

ActorData*chaliendad_entrypoint_1(void) {
    return &D_808026BC_chaliendad;
}

ActorData* chaliendad_entrypoint_2(void) {
    return &D_80802704_chaliendad;
}
void func_80800024_chaliendad(Actor* arg0)
{
    s16* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_to_vec3s(mem, arg0->position);
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
    mem[3] = (s16)(*(f32*)((u8*)arg0 + 0x48));
    func_80801324_chaliendad(arg0, 0);
    if (func_80801DD0_chaliendad() == 3)
    {
        actor_mark_delete(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_808000AC_chaliendad.s")
#else
// NONMATCHING: mem/mem2 kept in saved regs instead of stack slots (frame 112 vs 120, local slots), loop stepping (i<3 vs pointer step by 4), jtbl/R_ rodata labels
void func_808000AC_chaliendad(Actor* arg0)
{
    u8* mem;
    void* mem2;
    Actor* found;
    s32 count;
    s32 i;
    f32 sp60[3];
    f32 sp40[3];
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    mem2 = actor_getAdditionalMem(arg0, 1);
    if (mem2 != 0) {
        if (func_801022E4(arg0) != 0x367) {
            _suexpression_entrypoint_18((s32)mem2, 1);
        }
        _suexpression_entrypoint_10(mem2, arg0->unk0, 0);
    }
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 2:
        ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802764_chaliendad, 0.55f)) {
            func_80018820(0, 0.7f, 0.3f);
        }
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802774_chaliendad, 0.71f)) {
            func_80018820(0, 1.0f, 0.3f);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802784_chaliendad, 0.92f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802794_chaliendad, 0.56f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808027A4_chaliendad, 0.75f);
        mem[0x39] = _subaddieaudioloop_entrypoint_7(mem[0x39], arg0->position, func_80102320(arg0, 0.25f, 0.9f), &D_808027B4_chaliendad, *(u32*)((u8*)arg0 + 0x70) & 1);
        if (func_80101DDC(arg0)) {
            ml_vec3s_to_vec3f(arg0->position, (s16*)mem);
            arg0->position[1] += 6500.0f;
            *(f32*)((u8*)arg0 + 0x48) = (f32)((s16*)mem)[3];
            func_80102424(arg0, 3);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1288, 0x44, arg0->position, 0x62);
            func_80801D40_chaliendad(arg0, 7, 0x31, 0);
            *(f32*)((u8*)arg0 + 0x24) = 800.0f;
            found = _subaddiefind_entrypoint_2(0x45B, 0);
            func_80102424(found, 4);
            *(u8*)((u8*)found + 0x65) |= 1;
        }
        break;
    case 3:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_8080274C_chaliendad, 0.4f);
        *(f32*)((u8*)arg0 + 0x24) += time_getDelta() * 600.0f;
        arg0->position[1] -= time_getDelta() * *(f32*)((u8*)arg0 + 0x24);
        break;
    case 4:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_8080274C_chaliendad, 0.4f);
        *(f32*)((u8*)arg0 + 0x24) += time_getDelta() * 400.0f;
        arg0->position[1] -= time_getDelta() * *(f32*)((u8*)arg0 + 0x24);
        break;
    case 5:
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808027C0_chaliendad, 0.155f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808027CC_chaliendad);
            func_80018820(0, 2.0f, 0.3f);
            ml_vec3f_copy(sp60, arg0->position);
            ml_translateAngleDist(sp60, *(f32*)((u8*)arg0 + 0x48), -100.0f);
            func_800BBCB8(sp60, 0, 1.2f, 1, &D_808027D4_chaliendad);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1289, 0x44, arg0->position, 0x62);
        }
        if (func_80101E14(arg0, 0.9f)) {
            func_80801324_chaliendad(arg0, 1);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 6);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    case 7:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 8);
        }
        break;
    case 8:
        if (func_80101E14(arg0, 0.1f)) {
            func_80801324_chaliendad(arg0, 3);
        }
        if (func_80101DDC(arg0)) {
            flag_setValueTrue(0x376);
            func_80801C9C_chaliendad(arg0, 3, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1287, 0xE, arg0->position, 0x62);
            func_80102424(arg0, 0xA);
        }
        break;
    case 0xB:
        if (func_80101E14(arg0, 0.2f)) {
            func_80108B04(arg0, 3);
        }
        if (func_80101DDC(arg0)) {
            if (timer_reachedZero(&arg0->unk58)) {
                func_80801C60_chaliendad(arg0);
                func_8010114C(*(Unk80132ED0**)(mem + 0x28), 0x4A, 0);
                func_80102424(arg0, 9);
            }
        }
        break;
    case 9:
        func_80801B9C_chaliendad(arg0);
        break;
    case 0xC:
        count = 0;
        for (i = 0; i < 3; i++) {
            if (timer_reachedZero((f32*)(mem + 0xC) + i)) {
                func_8010114C(*(Unk80132ED0**)(mem + i * 4 + 0x28), 0x4E, 0);
                mem[i + 8] = 1;
                mem[0xB] = 1;
            }
            if (mem[i + 8]) {
                count++;
            }
        }
        if (count == 3) {
            func_80801D40_chaliendad(arg0, 0x41, 0x30, 0);
            func_80102424(arg0, 0xD);
            func_80108B04(arg0, 2);
            arg0->unk58 = 2.0f;
        }
        break;
    case 0xD:
        if (func_80101DDC(arg0)) {
            if (timer_reachedZero(&arg0->unk58)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808027FC_chaliendad);
                func_80102424(arg0, 0xE);
                arg0->unk58 = 4.0f;
                *(f32*)((u8*)arg0 + 0x24) = 50.0f;
                *(f32*)((u8*)arg0 + 0x18) = 0.5f;
            }
        }
        break;
    case 0xE:
        r = timer_reachedZero(&arg0->unk58);
        *(f32*)((u8*)arg0 + 0x24) += time_getDelta() * 100.0f;
        arg0->position[1] += time_getDelta() * *(f32*)((u8*)arg0 + 0x24);
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x18))) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802808_chaliendad);
        }
        if (r) {
            found = _subaddiefind_entrypoint_2(0x45B, 0);
            func_8010114C(arg0->unk3C, 0x4F, 0);
            arg0->unk3C = 0;
            collectable_spawnItem(0x45, 1, arg0->position, 0, 0);
            func_80801D40_chaliendad(arg0, 0x47, 0x31, (s32)found->unk0);
            func_808022CC_chaliendad(found);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
            func_80102424(arg0, 0xF);
        }
        break;
    case 6:
    case 0xA:
        break;
    }
    mem[0x38] = _subaddieaudioloop_entrypoint_7(mem[0x38], arg0->position, mem[0xB], &D_80802814_chaliendad, *(u32*)((u8*)arg0 + 0x70) & 1);
    if (_subaddieskeleton_entrypoint_0(arg0, 0x2C, sp40)) {
        _sudeflect_entrypoint_0(sp40, 0, 125.0f, 2);
    }
    if (_subaddieskeleton_entrypoint_0(arg0, 1, sp40)) {
        _sudeflect_entrypoint_0(sp40, 0, 125.0f, 2);
    }
    func_808012AC_chaliendad(arg0);
    if (arg0->unk7C_12) {
        _chbadshad_entrypoint_2(arg0, 3, arg0->scale + arg0->scale, 0);
    }
}
#endif

void func_808008C8_chaliendad(Actor* arg0)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[0x38] = _subaddieaudioloop_entrypoint_3(mem[0x38]);
    mem[0x39] = _subaddieaudioloop_entrypoint_3(mem[0x39]);
    func_80801E80_chaliendad(arg0);
}

void func_80800918_chaliendad(Actor* arg0, s32 arg1)
{
    void* mem;
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 2)
    {
        func_800E39A8((s32)arg0->position, (s32)sp40);
        ml_translateAngleDist_3D((f32*)arg0->position, sp40[0], sp40[1], -1000.0f);
        *(f32*)((u8*)arg0 + 0x48) = sp40[1];
        *(f32*)((u8*)arg0 + 0x44) = sp40[0] + 15.0f;
        func_800DF744(3, 1);
    }
    else
    {
        func_800DF744(3, 0);
    }
    func_800DF744(1, ((*(u32*)((u8*)arg0 + 0x78) << 20) >> 29) + 1);
    func_800DF744(2, ((*(u32*)((u8*)arg0 + 0x78) << 20) >> 29) + 1);
    if (*(s32*)((u8*)mem + 0x34))
    {
        _subaddiefade_entrypoint_9(arg0, sp28);
        _chlifeforcespell_entrypoint_2(arg0, *(Unk80132ED0**)((u8*)mem + 0x34), (s32*)sp34);
        _subaddiefade_entrypoint_11(arg0, (s32*)sp34);
        func_80101870(arg0, (void*)arg1);
        _subaddiefade_entrypoint_11(arg0, sp28);
    }
    else
    {
        func_80101870(arg0, (void*)arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80800A54_chaliendad.s")
#else
// NONMATCHING: jtbl/R_ rodata labels, addiu scheduling, one unreachable b/li pair differs
s32 func_80800A54_chaliendad(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp34[4];
    f32 sp24[4];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    default:
    case 0x29 + 2:
    case 0x29 + 4:
    case 0x29 + 7:
    case 0x29 + 9:
    case 0x29 + 10:
    case 0x29 + 11:
    case 0x29 + 12:
    case 0x29 + 13:
    case 0x29 + 14:
    case 0x29 + 15:
    case 0x29 + 16:
    case 0x29 + 17:
    case 0x29 + 18:
    case 0x29 + 19:
    case 0x29 + 21:
    case 0x29 + 22:
    case 0x29 + 23:
    case 0x29 + 24:
    case 0x29 + 25:
    case 0x29 + 26:
    case 0x29 + 27:
    case 0x29 + 28:
    case 0x29 + 29:
    case 0x29 + 30:
    case 0x29 + 31:
    case 0x29 + 32:
    case 0x29 + 33:
    case 0x29 + 36:
    case 0x29 + 37:
    case 0x29 + 38:
    case 0x29 + 39:
    case 0x29 + 40:
    case 0x29 + 42:
    case 0x29 + 43:
    case 0x29 + 44:
    case 0x29 + 45:
        return 0;
    case 0x95:
        func_80800F28_chaliendad(arg0);
        return 1;
    case 0x2E:
        func_80801110_chaliendad(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x2F:
        func_80801220_chaliendad(arg0, ((s16*)&arg2)[0], (s32*)(s32)((s16*)&arg2)[1]);
        return 1;
    case 0x3D:
        switch (arg2) {
        case 0:
            ml_vec3f_copy(sp50, arg0->position);
            sp50[1] += 60.0f;
            *(Unk80132ED0**)(mem + 0x34) = _chlifeforcespell_entrypoint_1(&arg0, sp50, 0x96, 3.2f, 0x12);
            break;
        case 1:
            ml_vec3f_copy(sp44, arg0->position);
            sp44[1] += 2000.0f;
            func_80108528(0x45B, sp44, 0, &arg0);
            return 1;
        case 2:
            arg0->unk3C = func_80108528(0x466, arg0->position, 0, &arg0)->unk0;
            break;
        case 3:
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp34)) {
                func_80108528(0x467, sp34, 0, &arg0)->unk3C = arg0->unk0;
            }
            break;
        default:
            return 1;
        }
        break;
    case 0x4B:
        func_80108B04(arg0, 0);
        func_80801D40_chaliendad(arg0, 0x15, 0x30, 0);
        func_80102424(arg0, 7);
        arg0->unk58 = 6.0f;
        break;
    case 0x4C:
        *(s32*)(mem + 0x34) = 0;
        break;
    case 0xB:
        switch (arg2) {
        default:
            return 3;
        case 7:
            ml_vec3s_to_vec3f(arg0->position, (s16*)mem);
            arg0->position[1] += 6500.0f;
            func_80102424(arg0, 4);
            func_80801D40_chaliendad(arg0, 0x2D, 0x31, 0);
            *(f32*)((u8*)arg0 + 0x24) = 800.0f;
            return 4;
        case 0x2D:
            ml_vec3s_to_vec3f(arg0->position, (s16*)mem);
            func_80801D40_chaliendad(arg0, 0x27, 0x30, 0);
            func_80102424(arg0, 5);
            return 4;
        case 0x27:
            func_80801C60_chaliendad(arg0);
            if (_glcutDll_entrypoint_19(0x4A)) {
                _glcutDll_entrypoint_17();
            }
            flag_setValueTrue(0x375);
            return 4;
        }
        return 3;
    case 0xE:
        if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 2) {
            func_800E39A8((s32)arg0->position, (s32)sp24);
            ml_translateAngleDist_3D((f32*)arg0->position, sp24[0], sp24[1], -1000.0f);
            *(f32*)((u8*)arg0 + 0x48) = sp24[1];
            *(f32*)((u8*)arg0 + 0x44) = sp24[0] + 15.0f;
        }
        return 3;
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32*)&D_808025E4_chaliendad, arg0->scale);
        return 1;
    case 0x57:
        return func_80801254_chaliendad(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0x31:
        if (arg2 == 0x45B) {
            func_80801D40_chaliendad(arg0, 0x1A, 0x30, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12AA, 7, arg0->position, 0x62);
            func_80102424(arg0, 0xA);
            return 1;
        }
        if (func_80801DD0_chaliendad() == 3) {
            func_80108B04(arg0, 1);
            func_80801D40_chaliendad(arg0, 0x45, 0x2030, 0);
            return 1;
        }
        break;
    case 0x29:
        func_80801E28_chaliendad(arg0);
        return 1;
    case 0x2A:
        func_80801E80_chaliendad(arg0);
        return 1;
    case 0x2C:
        func_80801C60_chaliendad(arg0);
        actor_mark_delete(arg0);
        return 1;
    case 0xB8:
        return 0x12A9 - func_80801DD0_chaliendad();
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80800F28_chaliendad.s")
#else
// NONMATCHING: frame 80 vs 88 (one spilled local fewer), flag set via move vs branch+li, temp registers
void func_80800F28_chaliendad(Actor* arg0)
{
    void* mem;
    Actor* found;
    Actor* a;
    s32 cut;
    s32 unk3C;
    s32 i;
    s32 flag;

    mem = actor_getAdditionalMem(arg0, 0);
    found = _subaddiefind_entrypoint_2(0x45B, 0);
    *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
    if (!flag_getValue(0x375)) {
        cut = _glcutDll_entrypoint_19(0x4A);
        flag = 0;
        unk3C = 0x30;
        if (cut == 0 && func_800DB9B0() == 0) {
            if (flag_getValue(0xB6) != 0) {
                i = func_800EA090();
                flag = (i != 0xA) && (i != 6);
            }
        } else {
            unk3C = 0x2830;
        }
        if (cut != 0 || flag != 0) {
            *(u8*)((u8*)arg0 + 0x65) |= 0x10;
            func_80102424(arg0, 1);
            func_80101FDC(found, 2);
            *(u8*)((u8*)arg0 + 0x65) &= ~1;
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12A0, 0x44, arg0->position, 0x62);
            func_80801D40_chaliendad(arg0, 0x2A, unk3C, (s32)found->unk0);
        }
    }
    for (i = 0; i < 3; i++) {
        a = _subaddiefind_entrypoint_2(i + 0x456, 0);
        if (a != 0) {
            ((Unk80132ED0**)mem)[i + 10] = a->unk0;
        } else {
            ((Unk80132ED0**)mem)[i + 10] = NULL;
        }
    }
    if (!arg0->unk64_20) {
        actor_mark_delete(found);
        if (!flag_getValue(0x375)) {
            actor_mark_delete(arg0);
        } else if (!flag_getValue(0x376)) {
            func_80801324_chaliendad(arg0, 2);
            func_80102424(arg0, 6);
        }
    }
}
#endif

void func_80801110_chaliendad(Actor* arg0, s32 arg1, s32 arg2)
{
    f32* mem;
    f32* src;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1287:
        func_80102424(arg0, 0xB);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x12B4, 0x144, arg0->position, 0x62);
        func_80801D40_chaliendad(arg0, 0x37, 0x30, 0);
        arg0->unk58 = 1.5f;
        break;
    case 0x12AA:
        func_80801D40_chaliendad(arg0, 0x49, 0x30, 0);
        func_80102424(arg0, 0xC);
        src = (f32*)&D_808025D8_chaliendad;
        for (i = 0; i < 3; i++) {
            mem[i + 3] = src[i];
        }
        break;
    default:
        if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_808025C0_chaliendad, 3)) {
            func_80102424(arg0, 9);
        }
        break;
    }
}

void func_80801220_chaliendad(Actor* arg0, s32 arg1, s32* arg2)
{
    if (arg1 == 0x12A0)
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080281C_chaliendad);
    }
}

s32 func_80801254_chaliendad(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2))
    {
        if (arg0->actorData[1] != 2)
        {
            func_80801C9C_chaliendad(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808012AC_chaliendad(Actor* arg0)
{
    s16 state;

    state = *(s16*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18);
    switch (state)
    {
    case 0:
        func_8080142C_chaliendad(arg0);
        break;
    case 1:
        func_8080152C_chaliendad(arg0);
        break;
    case 3:
        func_80801868_chaliendad(arg0);
        break;
    }
}

void func_80801324_chaliendad(Actor* arg0, s32 arg1)
{
    f32* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(s16*)((u8*)mem + 0x18) = arg1;
    switch (arg1)
    {
    case 0:
        *(u8*)((u8*)arg0 + 0x7A) &= ~0x30;
        *(u8*)((u8*)arg0 + 0x7A) &= 0xF1;
        break;
    case 1:
        *(u8*)((u8*)arg0 + 0x7A) &= ~0x30;
        *(u8*)((u8*)arg0 + 0x7A) &= 0xF1;
        mem[8] = 0.8f;
        mem[9] = 0.8f;
        mem[7] = 6.0f;
        break;
    case 2:
        *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & ~0xE) | 6;
        mem[8] = 0.4f;
        mem[9] = 0.4f;
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & ~0x30) | 0x20;
        *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xF1) | 6;
        mem[8] = 0.3f;
        mem[9] = 0.3f;
        mem[7] = 5.0f;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_8080142C_chaliendad.s")
#else
// NONMATCHING: v0/v1 swapped for the flags word, operand order and scheduling of the or/andi pairs, 0.03f from .rodata instead of R_ label
void func_8080142C_chaliendad(Actor* arg0)
{
    u32 flags;

    flags = *(u32*)((u8*)arg0 + 0x78);
    switch ((flags << 18) >> 30) {
    case 0:
        if (rand_f() < 0.03f) {
            *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFFCF) | 0x10;
        }
        break;
    case 1:
        if (((flags << 20) >> 29) == 3) {
            *(u8*)((u8*)arg0 + 0x7A) |= 0x30;
        } else {
            *(u8*)((u8*)arg0 + 0x7A) = ((((flags << 20) >> 29) + 1) << 1 & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        }
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x7A) = ((((flags << 20) >> 29) - 1) << 1 & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        if (((*(u32*)((u8*)arg0 + 0x78) << 20) >> 29) == 0) {
            *(u8*)((u8*)arg0 + 0x7A) &= 0xCF;
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_8080152C_chaliendad.s")
#else
// NONMATCHING: 0.0f kept in saved fp reg (frame 96 vs 88), scheduling, temp regs, .rodata vs R_ labels
void func_8080152C_chaliendad(Actor* arg0)
{
    u8* mem;
    f32* t;
    f32 sp50;
    f32 sp4C;
    s32 sp48;
    u32 flags;
    s32 idx;
    f32 fr;

    mem = actor_getAdditionalMem(arg0, 0);
    timer_reachedZero_dupe((f32*)(mem + 0x1C));
    t = (f32*)(mem + 0x20);
    sp48 = timer_reachedZero_dupe(t);
    sp50 = ml_map_f(*(f32*)(mem + 0x1C), 0.0f, 6.0f, 1.0f, 0.0f);
    sp4C = ml_map_f(*(f32*)(mem + 0x20), 0.0f, *(f32*)(mem + 0x24), 1.0f, 0.0f);
    flags = *(u32*)((u8*)arg0 + 0x78);
    switch ((flags << 18) >> 30) {
    case 0:
        if (timer_reachedZero_dupe(t)) {
            *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFFCF) | 0x10;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.1f, 0.8f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
        }
        break;
    case 1:
        if (((flags << 20) >> 29) == 3) {
            if (timer_reachedZero_dupe(t)) {
                *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFFCF) | 0x20;
                fr = ml_map_f(sp50, 0.0f, 1.0f, 0.0f, 0.8f);
                *(f32*)(mem + 0x24) = fr;
                *(f32*)(mem + 0x20) = fr;
            }
        } else {
            *(u8*)((u8*)arg0 + 0x7A) = ((((flags << 20) >> 29) + 1) << 1 & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(t)) {
            *(u8*)((u8*)arg0 + 0x7A) |= 0x30;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.1f, 0.8f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
        }
        break;
    case 3:
        idx = (s32)ml_map_f(sp50, 0.0f, 1.0f, 0.0f, 2.0f);
        *(u8*)((u8*)arg0 + 0x7A) = (((u32)ml_map_f(sp4C, 0.0f, 1.0f, (f32)idx, 3.0f) << 1) & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        if (sp48) {
            *(u8*)((u8*)arg0 + 0x7A) = ((idx << 1) & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xF1);
            *(u8*)((u8*)arg0 + 0x7A) &= 0xCF;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.8f, 0.01f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
            if (sp50 == 1.0f) {
                func_80801324_chaliendad(arg0, 2);
            }
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80801868_chaliendad.s")
#else
// NONMATCHING: 0.0f kept in saved fp reg (frame 96 vs 88), scheduling, temp regs, .rodata vs R_ labels
void func_80801868_chaliendad(Actor* arg0)
{
    u8* mem;
    f32* t;
    f32 sp50;
    f32 sp4C;
    s32 sp48;
    u32 flags;
    s32 idx;
    f32 fr;

    mem = actor_getAdditionalMem(arg0, 0);
    timer_reachedZero_dupe((f32*)(mem + 0x1C));
    t = (f32*)(mem + 0x20);
    sp48 = timer_reachedZero_dupe(t);
    sp50 = ml_map_f(*(f32*)(mem + 0x1C), 0.0f, 6.0f, 1.0f, 0.0f);
    sp4C = ml_map_f(*(f32*)(mem + 0x20), 0.0f, *(f32*)(mem + 0x24), 1.0f, 0.0f);
    flags = *(u32*)((u8*)arg0 + 0x78);
    switch ((flags << 18) >> 30) {
    case 0:
        if (timer_reachedZero_dupe(t)) {
            *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFFCF) | 0x10;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.8f, 0.1f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
        }
        break;
    case 1:
        if (((flags << 20) >> 29) == 3) {
            if (timer_reachedZero_dupe(t)) {
                *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFFCF) | 0x20;
                fr = ml_map_f(sp50, 0.0f, 1.0f, 0.8f, 0.0f);
                *(f32*)(mem + 0x24) = fr;
                *(f32*)(mem + 0x20) = fr;
            }
        } else {
            *(u8*)((u8*)arg0 + 0x7A) = ((((flags << 20) >> 29) + 1) << 1 & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(t)) {
            *(u8*)((u8*)arg0 + 0x7A) |= 0x30;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.8f, 0.1f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
        }
        break;
    case 3:
        idx = (s32)ml_map_f(sp50, 0.0f, 1.0f, 2.0f, 0.0f);
        *(u8*)((u8*)arg0 + 0x7A) = (((u32)ml_map_f(sp4C, 0.0f, 1.0f, (f32)idx, 3.0f) << 1) & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xFFF1);
        if (sp48) {
            *(u8*)((u8*)arg0 + 0x7A) = ((idx << 1) & 0xE) | (*(u8*)((u8*)arg0 + 0x7A) & 0xF1);
            *(u8*)((u8*)arg0 + 0x7A) &= 0xCF;
            fr = ml_map_f(sp50, 0.0f, 1.0f, 0.01f, 0.08f);
            *(f32*)(mem + 0x24) = fr;
            *(f32*)(mem + 0x20) = fr;
            if (sp50 == 1.0f) {
                func_80801324_chaliendad(arg0, 0);
            }
        }
        break;
    }
}
#endif

void func_80801B9C_chaliendad(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80802824_chaliendad, (s32)&D_808025C0_chaliendad, 3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80801BD4_chaliendad.s")
#else
// NONMATCHING: temporary registers differ (t6/t7 and t8/t9 swapped)
void func_80801BD4_chaliendad(Actor* arg0)
{
    Actor* found;

    *(u8*)((u8*)arg0 + 0x65) |= 0x1;
    _subaddieDll_entrypoint_4(arg0, 1);
    func_80102424(arg0, 2);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0x12B3, 0x44, arg0->position, 0x62);
    func_80801D40_chaliendad(arg0, 0x22, 0x30, 0);
    found = _subaddiefind_entrypoint_2(0x45B, 0);
    *(u8*)((u8*)found + 0x65) &= ~0x1;
}
#endif

void func_80801C60_chaliendad(Actor* arg0)
{
    if (arg0->actorData[1] != 0)
    {
        _capod_entrypoint_3(0);
        arg0->actorData[1] = 0;
    }
}

void func_80801C9C_chaliendad(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[1])
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xD, 0);
        /* fallthrough */
    case 1:
        _capod_entrypoint_8(1);
        arg0->actorData[1] = 2;
        _gcdialogcamera_entrypoint_3((f32*)&D_808025E4_chaliendad, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
        /* fallthrough */
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_80801D40_chaliendad(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (arg3 == 0)
    {
        arg3 = arg0->unk0;
    }
    switch (arg0->actorData[1])
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xD, arg2);
        /* fallthrough */
    case 2:
        arg0->actorData[1] = 1;
        /* fallthrough */
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

s32 func_80801DD0_chaliendad(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 3; i++)
    {
        if (flag_getValue(i + 0x372))
        {
            count++;
        }
    }
    return count;
}

void func_80801E28_chaliendad(Actor* arg0)
{
    s32 temp;

    if (actor_getAdditionalMem(arg0, 1) == 0)
    {
        temp = _suexpression_entrypoint_7(arg0, 1, 0x62);
        _suexpression_entrypoint_12((void*)temp, 60.0f, 15.0f);
        _suexpression_entrypoint_17(temp, 1000);
    }
}

void func_80801E80_chaliendad(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80801EB4_chaliendad(Actor* arg0)
{
    f32* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[2] = *(f32*)((u8*)arg0 + 0x48);
    if (func_80105494(arg0))
    {
        mem[0] = 100.0f;
        mem[1] = 100.0f;
        func_80105A9C(arg0, 1200.0f);
        if (func_80801DD0_chaliendad() == 3)
        {
            actor_mark_delete(arg0);
        }
    }
    else
    {
        mem[1] = 100.0f;
        mem[0] = 10.0f;
        ml_vec3f_copy(arg0->position + 9, arg0->position);
        ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
        *(f32*)((u8*)arg0 + 0x1C) = 1000.0f;
        func_80101FDC(arg0, 5);
        arg0->unk58 = 6.0f;
    }
}

void func_80801F98_chaliendad(Actor* arg0)
{
    func_80802218_chaliendad(arg0);
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10)
    {
    case 2:
        func_80105834(arg0);
        if (func_80105998(arg0, 0.8f))
        {
            func_80102424(arg0, 3);
            func_80801BD4_chaliendad(_subaddiefind_entrypoint_2(0x45A, 0));
        }
        break;
    case 3:
        break;
    case 4:
        func_80105834(arg0);
        if (func_80105A5C(arg0))
        {
            actor_mark_delete(arg0);
        }
        break;
    }
    func_80802284_chaliendad(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80802058_chaliendad.s")
#else
// NONMATCHING: frame size 56 vs 48 and the two timer spill slots 8 bytes lower (52/44 vs 44/40)
void func_80802058_chaliendad(Actor* arg0)
{
    s32 r5;
    s32 r7;

    func_80802218_chaliendad(arg0);
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10)
    {
    case 5:
        r5 = timer_reachedZero(&arg0->unk58);
        func_800EFE50(arg0->position, (f32*)((u8*)arg0 + 0x28), (f32*)((u8*)arg0 + 0x18),
            func_800F12D4(arg0->unk58, 0.0f, 6.0f, 1.0f, 0.0f));
        if (r5)
        {
            event_sendToActorsOfType(0x45A, 0x31, (*(u32*)((u8*)arg0 + 0x6C) << 11) >> 20);
            func_80102424(arg0, 6);
        }
        break;
    case 6:
        break;
    case 7:
        r7 = timer_reachedZero(&arg0->unk58);
        *(f32*)((u8*)arg0 + 0x24) += time_getDelta() * 300.0f;
        *(f32*)((u8*)arg0 + 8) += *(f32*)((u8*)arg0 + 0x24) * time_getDelta();
        if (r7)
        {
            event_sendToActorsOfType(0x45A, 0x2C, 0);
            actor_mark_delete(arg0);
        }
        break;
    }
    func_80802284_chaliendad(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80802188_chaliendad.s")
#else
// NONMATCHING: stack spill slots allocated in a different order (48/40 vs 44/48)
void func_80802188_chaliendad(Actor* arg0, s32 arg1)
{
    f32 sp34[3];
    f32* p;
    void* mem;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80101970(arg0);
    ml_vec3f_assign_value(sp34, arg0->rotation[0], *(f32*)((u8*)mem + 8), arg0->rotation[2]);
    func_800DF47C(func_801015D0, arg0);
    p = func_801018D8(arg0);
    r = func_8010347C(arg0->unk0);
    func_800DE448(arg0->position, sp34, arg0->scale, p, r);
}
#endif

void func_80802218_chaliendad(Actor* arg0)
{
    f32* mem;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    mem[1] = func_800F15F8(mem[1], mem[0], dt * 15.0f);
    mem[2] += mem[1] * dt;
}

void func_80802284_chaliendad(Actor* arg0)
{
    f32 sp1C[3];

    func_80103DFC(arg0, sp1C);
    _subaddieaudioloop_entrypoint_4(arg0, sp1C, (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 != 1, &D_80802834_chaliendad);
}

void func_808022CC_chaliendad(Actor* arg0)
{
    f32* mem;
    f32 c;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, 7);
    c = 100.0f;
    *(f32*)((u8*)arg0 + 0x24) = c;
    arg0->unk58 = 5.0f;
    mem[0] = c;
    mem[1] = 10.0f;
}

void func_80802330_chaliendad(Actor* arg0)
{
    arg0->unk58 = 0.85f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/aliendad/func_80802340_chaliendad.s")
#else
// NONMATCHING: only the 0.08f/0.2f float literals resolve to .rodata instead of R_808025A8/AC/B0 (earlier float users in this file are still pragmas)
void func_80802340_chaliendad(Actor* arg0)
{
    s32 r;

    _subaddieskeleton_entrypoint_2(arg0->unk3C, 4, arg0->position);
    switch ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10)
    {
    case 1:
        r = timer_reachedZero(&arg0->unk58);
        func_80102FDC(arg0, func_800F12D4(arg0->unk58, 0.0f, 0.85f, 0.2f, 0.08f));
        if (r)
        {
            func_80102424(arg0, 2);
            arg0->unk58 = 2.5f;
        }
        break;
    case 2:
        *(f32*)((u8*)arg0 + 0x24) += time_getDelta() * 800.0f;
        func_80102FDC(arg0, func_800138D0(*(f32*)((u8*)arg0 + 0x24)) * 0.080000006f + 0.2f);
        if (timer_reachedZero(&arg0->unk58))
        {
            func_80102424(arg0, 3);
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    case 3:
        break;
    }
}
#endif
