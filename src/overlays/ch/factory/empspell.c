#include "common.h"

extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800C8B84(s32);
extern void func_800CE8D8(s32, f32, s32);
extern void func_800CE928(s32, s32, s32);
extern void func_800CE88C(s32, s32);
extern void func_800C0534(u32, u32, f32*, Unk80132ED0*, s32, s32, s32, s32);
extern s32 flag_getValue(s32);
extern void flag_setValueFalse(s32);
extern s32 map_getCurrent(void);
extern void _chmrtannoy_entrypoint_0(void);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern s8 _subaddieaudioloop_entrypoint_3(u8);
extern void _sumumbofx_entrypoint_1(Actor*, s32);
extern s16 _chmumbopad_entrypoint_0(s32);
extern void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
extern void _sumumbofx_entrypoint_2(void*);
extern void _sumumbofx_entrypoint_24(void*, s32);
extern void _sumumbofx_entrypoint_25(void*, s32, s32*);
extern void _sumumbofx_entrypoint_28(void*, f32*, s32, s32);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern f32 ml_mapNormal_f(f32, f32, f32);
extern f32 rand_f(void);
extern void func_800C31DC(u8, f32);
extern s32 D_80802408_chfactoryempspell;

void func_80801038_chfactoryempspell(Actor*);
void chfactoryempspell_entrypoint_0(s32, s32);
void func_80801AB4_chfactoryempspell(Actor*);
void func_80801E48_chfactoryempspell(Actor*);
void func_80801E9C_chfactoryempspell(Actor*, s32);
void func_80801F30_chfactoryempspell(Actor*);
void func_80801B2C_chfactoryempspell(Actor*);
void func_808016AC_chfactoryempspell(Actor*);
void func_80801FE0_chfactoryempspell(Actor*);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800000_chfactoryempspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800630_chfactoryempspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800A08_chfactoryempspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800C7C_chfactoryempspell.s")

extern void _chfactoryempspell_entrypoint_0(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801038_chfactoryempspell.s")
#else
// NONMATCHING: register numbers only in the 0x65 byte RMW (t9/t0 vs t0/t1)
void func_80801038_chfactoryempspell(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800CE8D8(0, 45.0f, 45);
        func_800CE928(0, (s32)_chfactoryempspell_entrypoint_0, (s32)arg0->unk0);
        func_800CE88C(0, 1);
    } else {
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    }
}
#endif

void chfactoryempspell_entrypoint_0(s32 arg0, s32 arg1)
{
    if (!flag_getValue(0x329)) {
        _chmrtannoy_entrypoint_0();
        func_800C0534(0x133A, 4, 0, 0, 0, 0, 0, 0xA3);
    }
    if (map_getCurrent() != 0x10B) {
        flag_setValueFalse(0x9DE);
    }
    flag_setValueFalse(0xA05);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801130_chfactoryempspell.s")
#else
// NONMATCHING: the sp44 temp lands at sp+0x4C instead of sp+0x44 (same 0x50 frame)
extern void func_800E3980(f32*);
extern void _sumumbofx_entrypoint_6(void*, f32, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
extern void _sumumbofx_entrypoint_14(void*);
extern Vec3f D_808021BC_chfactoryempspell[];
extern Vec3f D_808021D4_chfactoryempspell[];
extern Vec3f D_808021EC_chfactoryempspell[];
extern Vec3f D_80802204_chfactoryempspell[];
extern Vec3f D_8080221C_chfactoryempspell;
extern Vec3f D_80802228_chfactoryempspell;
extern Vec3f D_80802234_chfactoryempspell;

void func_80801130_chfactoryempspell(s32 arg0, void* arg1, f32 arg2)
{
    f32 sp44;
    f32 dist;
    s32 idx;

    func_800E3980(&sp44);
    idx = (sp44 < 0.0f) ? 0 : 1;
    dist = 500.0f * arg2;
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 0, 10,
        &D_8080221C_chfactoryempspell, &D_808021BC_chfactoryempspell[idx], &D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 10, 20,
        &D_8080221C_chfactoryempspell, &D_808021D4_chfactoryempspell[idx], &D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 20, 30,
        &D_8080221C_chfactoryempspell, &D_808021EC_chfactoryempspell[idx], &D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 30, 40,
        &D_8080221C_chfactoryempspell, &D_80802204_chfactoryempspell[idx], &D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_14(arg1);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_808012C0_chfactoryempspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_808016AC_chfactoryempspell.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801844_chfactoryempspell.s")

typedef struct {
    /* 0x0 */ u8 pad0[8];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 pad9[3];
    /* 0xC */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
} EmpSpell3;

void func_80801AB4_chfactoryempspell(Actor* arg0)
{
    EmpSpell3* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 3; i++)
    {
        if (mem[i].unkC != 0) {
            func_800C8B84(mem[i].unkC);
        }
        mem[i].unk8 = _subaddieaudioloop_entrypoint_3(mem[i].unk8);
        mem[i].unk10 &= 0xFF01;
    }
}

extern s32 func_800C8A98(void);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8FB0(s32, u32, u32, u32);
extern void func_800C8F64(s32, s32);
extern void func_800C8CB8(s32, f32*);
extern u32 character_getActiveIndex(void);
extern void character_getCoords(s32, f32*);

typedef struct {
    /* 0x0 */ s32 unk0[15];
    /* 0x3C */ s32 unk3C;
} EmpSpell4;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801B2C_chfactoryempspell.s")
#else
// NONMATCHING: coord array at sp+0x3C not sp+0x44; two initial moves swapped
void func_80801B2C_chfactoryempspell(Actor* arg0)
{
    EmpSpell4* s0;
    s32 s1;
    f32 sp44[3];

    s0 = actor_getAdditionalMem(arg0, 1);
    s1 = 0;
    do
    {
        character_getCoords(character_getActiveIndex(), sp44);
        s0->unk3C = func_800C8A98();
        func_800C8E54(s0->unk3C, 300.0f, 400.0f);
        func_800C8FB0(s0->unk3C, 0x50, 0xFF, 0xFF);
        func_800C8F64(s0->unk3C, 1);
        func_800C8CB8(s0->unk3C, sp44);
        s1 += 4;
        s0 = (EmpSpell4*)((u8*)s0 + 4);
    } while (s1 != 0x10);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801C00_chfactoryempspell.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801E48_chfactoryempspell.s")
#else
// NONMATCHING: $s0/$s1 swapped for counter/pointer, prologue save order
typedef struct {
    /* 0x0 */ u8 pad0[0x3C];
    /* 0x3C */ s32 unk3C;
} EmpSpell1;

void func_80801E48_chfactoryempspell(Actor* arg0)
{
    s32 s0;
    EmpSpell1* s1;

    s0 = 0;
    s1 = actor_getAdditionalMem(arg0, 1);
    do
    {
        func_800C8B84(s1->unk3C);
        s0 += 4;
        s1 = (EmpSpell1*)((u8*)s1 + 4);
    } while (s0 != 0x10);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801E9C_chfactoryempspell.s")
#else
// NONMATCHING: f32 temp at sp+0x2C not sp+0x28; 0.1f as .rodata not R_80802168
void func_80801E9C_chfactoryempspell(Actor* arg0, s32 arg1)
{
    f32 sp28;

    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x28), arg0->position, 1, &D_80802408_chfactoryempspell, arg0->unk70_0);
    sp28 = ml_mapNormal_f(*(f32*)&arg1, 1.0f, 0.8f);
    func_800C31DC(*(u8*)((u8*)arg0 + 0x28), sp28 + rand_f() * 0.1f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801F30_chfactoryempspell.s")
#else
// NONMATCHING: stack slots only (zero array at sp+0x2C, mem ptr at sp+0x24)
void func_80801F30_chfactoryempspell(Actor* arg0)
{
    void* mem;
    s32 sp2C[3];

    sp2C[0] = 0;
    sp2C[1] = 0;
    sp2C[2] = 0;
    _sumumbofx_entrypoint_0(arg0, 0, 0x28, (s16)_chmumbopad_entrypoint_0(0xB));
    mem = actor_getAdditionalMem(arg0, 0);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 0x3F000000);
    _sumumbofx_entrypoint_25(mem, 0x8C, sp2C);
    func_80801B2C_chfactoryempspell(arg0);
    func_808016AC_chfactoryempspell(arg0);
    _sumumbofx_entrypoint_28(mem, arg0->position, 0x457A0000, 0x459C4000);
}
#endif

void func_80801FE0_chfactoryempspell(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_2(arg0);
    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x28));
    func_80801AB4_chfactoryempspell(arg0);
    if (*(s16*)((u8*)arg0 + 0x82) != 0) {
        _sumumbofx_entrypoint_1(arg0, 0);
    }
}

extern ActorData D_80802414_chfactoryempspell;
ActorData* chfactoryempspell_entrypoint_1()
{
    return &D_80802414_chfactoryempspell;
}
