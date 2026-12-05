#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/anctrl.h"
#include "core2/1EE1510.h"
#include "core2/1EE4270.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/subgame.h"

/* ---- prototypes and data for this unit ---- */
void _susubgame_entrypoint_11(s32);
void _gspropctrl_entrypoint_10(Prop *, s16 *);
void _capod_entrypoint_19(f32 *);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
f32 _dbskeleton_entrypoint_1(void *);
f32 func_800BED50(f32 *);
void _fxsplash_entrypoint_0(s32, s32);
void func_8080076C_chfishshootgame(Actor *, s32, s32);

extern s32 D_808018B0_chfishshootgame[];
extern s32 D_80801908_chfishshootgame[];
extern s32 D_80801910_chfishshootgame[];
extern s32 D_80801934_chfishshootgame[];
extern s32 D_80801A48_chfishshootgame[];
extern s32 D_80801A64_chfishshootgame[];
extern s32 D_80801A6C_chfishshootgame[];
extern s32 D_80801A74_chfishshootgame[];

extern ActorData D_808018C0_chfishshootgame;
s32 func_8008C27C(s32);
void func_800DFC20(s32, s32, f32 *);
void func_80801424_chfishshootgame(Actor *, s32);
void func_808003B0_chfishshootgame(Actor *, void *);
s32 func_80800C24_chfishshootgame(Actor *);
s32 func_80801110_chfishshootgame(Actor *, s32, s32);
ActorData* chfishshootgame_entrypoint_0()
{
    return &D_808018C0_chfishshootgame;
}

typedef struct
{
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 pad30[2];
    s16 unk32;
    s16 unk34;
    s16 unk36[20][3];
    u8 padAE[2];
    u8 unkB0;
} FishMem8080000C_chfishshootgame;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_8080000C_chfishshootgame.s")
#else
// NONMATCHING: stack slots (props array at sp+76 vs sp+72) and register allocation only
void func_8080000C_chfishshootgame(Actor *arg0)
{
    FishMem8080000C_chfishshootgame *mem;
    Prop *props[20];
    Prop **p;
    s16 *prop;
    f32 *pos;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    if (collectable_isSpawned(0x21, 1))
    {
        if (!_glcutDll_entrypoint_20())
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    pos = arg0->position;
    ml_vec3f_copy(mem->unk0, pos);
    mem->unk34 = _gccubesearch_entrypoint_9(0x1C0, props, 0x14);
    mem->unk32 = -1;
    p = props;
    prop = mem->unk36[0];
    for (i = 0; i < mem->unk34; i++)
    {
        _gspropctrl_entrypoint_10(*p, prop);
        p++;
        prop += 3;
    }
    props[0] = _gccubesearch_entrypoint_0(0x1C1, arg0);
    _gspropctrl_entrypoint_11(props[0], mem->unkC);
    mem->unk20 = func_800BED50(pos);
    mem->unk28 = _dbskeleton_entrypoint_1(func_800B27E0(func_801039E4(arg0->unk0)));
    mem->unk2C = 32000.0f;
    func_80108B04(arg0, 1);
    _susubgame_entrypoint_0(arg0, &mem->unkB0, 0);
    _susubgame_entrypoint_12((s32)&mem->unkB0, D_808018B0_chfishshootgame);
}
#endif

extern s32 D_80801978_chfishshootgame[];
s32 func_80102F18(Actor*);

void func_80800178_chfishshootgame(Actor *arg0)
{
    void *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    if (func_800FCCD4(0x53))
    {
        func_800FCAE0(0x53, 0, 0xFA0);
        func_800FCA90(0x53);
    }
    if (_susubgame_entrypoint_2(arg0, (u8 *)sp1C + 0xB0))
    {
        _susubgame_entrypoint_4(arg0, (u8 *)sp1C + 0xB0);
    }
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808001F0_chfishshootgame.s")
#else
// NONMATCHING: attempt below
void func_808001F0_chfishshootgame(Actor *arg0)
{
    FishMem8080000C_chfishshootgame *mem;
    f32 sp38[3];
    f32 sp2C[3];
    s32 obj;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] = mem->unk20;
    func_800BBCB8(sp38, 0, 1.0f, 1, D_80801910_chfishshootgame);
    obj = func_800B5BE4(1);
    func_800BA4D0(obj, (s16)(s32)sp38[1]);
    func_800BA544(obj, (s32)&_fxsplash_entrypoint_0);
    ml_vec3f_copy(sp2C, sp38);
    sp2C[1] -= 200.0f;
    func_800BABB8(obj, sp38, sp2C, 1.0f, D_80801934_chfishshootgame);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801908_chfishshootgame);
}
#endif

void func_808002E8_chfishshootgame(Actor *arg0, f32 arg1)
{
    func_800C4B64(arg1);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801978_chfishshootgame);
}
void func_80800320_chfishshootgame(Actor *arg0)
{
    void *mem;
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(sp28, arg0->position);
    sp28[1] -= 100.0f;
    collectable_spawnItem(0x21, 1, arg0->position, 4, arg0->unk0);
    _susubgame_entrypoint_6(arg0, (u8 *)mem + 0xB0, 0, 0x2090, 0);
}

void func_80800A90_chfishshootgame(Actor *, f32 *);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800FC6B0(u32);
void func_800FCA90(u32);
void func_800FCAE0(u32, u32, u32);
void _gcdialogcamera_entrypoint_4(f32 *);
s32 func_80090270(void);
extern s32 D_80801984_chfishshootgame[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808003B0_chfishshootgame.s")
#else
// NONMATCHING: instruction scheduling of two stores; .rodata labels
void func_808003B0_chfishshootgame(Actor *arg0, void *arg1)
{
    FishMem8080000C_chfishshootgame *mem;
    s32 a;
    s32 b;
    f32 sp34[4];

    mem = actor_getAdditionalMem(arg0, 0);
    a = 0;
    b = 0;
    if ((s32)arg1 == arg0->unk70_10) {
        return;
    }
    switch ((s32)arg1) {
    case 13:
        _susubgame_entrypoint_4(arg0, (u8 *)mem + 0xB0);
        func_808002E8_chfishshootgame(arg0, 0.8f);
        actor_mark_delete(arg0);
        func_800FFA88(arg0->unk3C);
        return;
    case 2:
        if (arg0->unk70_10 != 1) {
            _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 3, 1, 0);
            a = 0xFEF;
        }
        break;
    case 10:
        mem->unk18 = 0.0f;
        mem->pad30[0] = 0;
        mem->unk1C = 0.05f;
        flag_setValue(0, 0);
        break;
    case 12:
        if (arg0->unk70_10 == 4) {
            func_800FC6B0(0x16);
            func_800FCAE0(0x53, 0, 0xFA0);
            func_800FCA90(0x53);
            flag_setValue(0, 1);
            a = 0x1024;
            _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 3, 1, 0);
            func_80800A90_chfishshootgame(arg0, sp34);
            sp34[1] -= 60.0f;
            _gcdialogcamera_entrypoint_4(sp34);
        } else {
            a = 0x1023;
            func_808002E8_chfishshootgame(arg0, 1.2f);
            _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 5, 1, 0);
        }
        break;
    case 11:
        _susubgame_entrypoint_6(arg0, (u8 *)mem + 0xB0, 0xB, 0x2090, 0);
        flag_setValue(0, 1);
        break;
    case 4:
        _susubgame_entrypoint_4(arg0, (u8 *)mem + 0xB0);
        arg0->unk58 = 0.0f;
        func_800CE8D8(0, 60.0f, 0x3C);
        func_800CE88C(0, 1);
        func_800FC6B0(0x53);
        break;
    case 5:
        func_800CE88C(0, 0);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801984_chfishshootgame);
        mem->pad30[0] = 1;
        b = 1;
        break;
    case 7:
        b = 1;
        func_808001F0_chfishshootgame(arg0);
        break;
    case 3:
        func_808002E8_chfishshootgame(arg0, 1.0f);
        break;
    case 6:
        mem->unk1C = 0.1f;
        if (mem->unk18 < 0.5f) {
            mem->unk18 = 1.0f - mem->unk18;
        }
        break;
    case 8:
        a = 0xFEE;
        _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 3, 1, 0);
        break;
    case 9:
        mem->unkC[1] = mem->unk0[1];
        mem->unk18 = 0.5f;
        mem->unk0[1] = mem->unk0[1] + 900.0f;
        mem->unk1C = 0.1f;
        _susubgame_entrypoint_6(arg0, (u8 *)mem + 0xB0, 4, 0x2090, 0);
        break;
    }
    func_80102424(arg0, (s32)arg1);
    func_80102424(func_80106790(arg0->unk3C), (s32)arg1);
    if (a != 0) {
        if (func_80090270() == 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, a, 0xA, arg0->position, 0x63);
        }
    }
    if (b != 0) {
        flag_setValueTrue(0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_8080076C_chfishshootgame.s")
#else
// NONMATCHING: register allocation / scheduling of the local c (original forwards it in a1 and skips one dead store); .rodata labels
void func_8080076C_chfishshootgame(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 c;
    s32 b;
    s32 a;
    void *mem;

    a = 0xE;
    b = 0;
    c = 0;
    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xFEC:
        b = 0x105E;
        a = 0x4E;
        break;
    case 0x105E:
        flag_setValueTrue(0x449);
    case 0xFED:
        if (arg2 == 1) {
            b = 0x1025;
        } else {
            b = 0x1026;
        }
        break;
    case 0xFEE:
        func_80800320_chfishshootgame(arg0);
        break;
    case 0xFEF:
        _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 5, 1, 0);
        b = 0x105F;
        a = 0x4E;
        break;
    case 0x105F:
        if (arg2 == 1) {
            b = 0x1025;
        } else {
            b = 0x1026;
        }
        a = 0xE;
        break;
    case 0xFF0:
        c = 9;
        break;
    case 0x1023:
        c = 4;
        break;
    case 0x1024:
        c = 0xB;
        break;
    case 0x1025:
        if (_susubgame_entrypoint_2(arg0, (u8 *)mem + 0xB0)) {
            _susubgame_entrypoint_4(arg0, (u8 *)mem + 0xB0);
        }
        c = 3;
        break;
    case 0x1026:
        if (_susubgame_entrypoint_2(arg0, (u8 *)mem + 0xB0)) {
            _susubgame_entrypoint_4(arg0, (u8 *)mem + 0xB0);
        }
        c = 1;
        break;
    case 0x1060:
        c = 1;
        break;
    }
    if (c != 0) {
        func_808003B0_chfishshootgame(arg0, (void *)c);
    }
    if (b != 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, b, a, arg0->position, 0x63);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808009C0_chfishshootgame.s")
#else
// NONMATCHING: original re-materialises %hi(D_808019A0) per access (lui+lhu, lui at+sh); IDO here keeps a lui/addiu base
extern u16 D_808019A0_chfishshootgame;
extern s32 D_8080198C_chfishshootgame[];

void func_808009C0_chfishshootgame(Actor *arg0)
{
    if (flag_getValue(0x449))
    {
        D_808019A0_chfishshootgame |= 0x42;
    }
    else
    {
        D_808019A0_chfishshootgame &= ~0x40;
    }
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_8080198C_chfishshootgame);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800A28_chfishshootgame.s")
#else
// NONMATCHING: stack slots / order of the two lwc1 differ
void func_80800A28_chfishshootgame(Actor *arg0)
{
    void *mem;
    f32 sp20[3];
    s32 x;

    x = func_8008C27C(func_8008AEDC(func_80104248(arg0)));
    mem = actor_getAdditionalMem(arg0, 0);
    func_800DFC20(x, 0x5D, sp20);
    *(f32 *)((u8 *)mem + 0x24) = sp20[1] * *(f32 *)((u8 *)mem + 0x28);
}
#endif

void func_80800A90_chfishshootgame(Actor *arg0, f32 *arg1)
{
    void *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(arg1, arg0->position);
    arg1[1] += *(f32 *)((u8 *)sp1C + 0x24) + 60.0f;
}

void func_80800AF0_chfishshootgame(Actor *arg0)
{
    arg0->unk3C = func_80108528(0x1D0, arg0->position, 0, &arg0)->unk0;
}

typedef struct
{
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u8 pad14[4];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0xE];
    s16 unk32;
    u8 pad34[2];
    s16 unk36[1][3];
} FishMemB30_chfishshootgame;

void func_80800B30_chfishshootgame(Actor *arg0)
{
    f32 sp24[3];
    Actor *a;
    FishMemB30_chfishshootgame *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3s_to_vec3f(sp24, mem->unk36[mem->unk32]);
    sp24[1] = arg0->position[1] + rand_fBounded(-200.0f, 0.0f);
    if (sp24[1] < mem->unk10)
    {
        sp24[1] = mem->unk10;
    }
    else if (mem->unk4 < sp24[1])
    {
        sp24[1] = mem->unk4;
    }
    a = func_80108528(0x1BF, sp24, 0, &arg0);
    a->unk3C = arg0->unk0;
    a->unk58 = mem->unk18 * 100.0f + 100.0f;
    a->unk50 = mem->unk20;
}

extern s16 D_808019A8_chfishshootgame[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800C24_chfishshootgame.s")
#else
// NONMATCHING: actor pointer reloaded into t7 instead of v1
s32 func_80800C24_chfishshootgame(Actor *arg0)
{
    u8 var;

    var = arg0->unk5F;
    if (var == 0)
    {
        var = func_800C4350(0, 0, D_808019A8_chfishshootgame);
        arg0->unk5F = var;
    }
    return func_800C4350(var, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800C78_chfishshootgame.s")
#else
// NONMATCHING: last add.s has operand order reversed ($f0,$f10 vs $f10,$f0)
typedef struct
{
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u8 pad14[4];
    f32 unk18;
    f32 unk1C;
} FishShootMem_chfishshootgame;

void func_80800C78_chfishshootgame(Actor *arg0, void *arg1, f32 arg2)
{
    FishShootMem_chfishshootgame *mem;
    f32 var;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk18 += mem->unk1C * time_getDelta();
    if (arg2 < mem->unk18)
    {
        mem->unk18 = arg2;
        func_808003B0_chfishshootgame(arg0, arg1);
    }
    if (mem->unk18 > 0.5f)
    {
        var = 1.0f - mem->unk18;
    }
    else
    {
        var = mem->unk18;
    }
    arg0->position[1] = mem->unk4 + (mem->unk10 - mem->unk4) * (var + var);
    func_80800C24_chfishshootgame(arg0);
}
#endif

void func_80800C78_chfishshootgame(Actor *, void *, f32);
void func_808009C0_chfishshootgame(Actor *);
void func_80800A28_chfishshootgame(Actor *);
void func_8010C788(f32 *, f32, s32, f32);
f32 func_800CEA60(s32);
extern u32 D_808019C8_chfishshootgame[];
extern u32 D_808019B8_chfishshootgame[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800D48_chfishshootgame.s")
#else
// NONMATCHING: frame 8 bytes smaller (locals sit 8 lower); li a2,0 vs move a2,zero; .rodata labels
void func_80800D48_chfishshootgame(Actor *arg0)
{
    FishMem8080000C_chfishshootgame *mem;
    f32 delta;
    f32 sp44[3];
    f32 sp38[3];
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    func_80800A28_chfishshootgame(arg0);
    func_80800A90_chfishshootgame(arg0, sp44);
    sp44[1] -= 60.0f;
    ml_vec3f_assign_value(sp38, sp44[0] - 1.0f, sp44[1], sp44[2] - 17.0f);
    func_8010C788(sp38, 340.0f, 0, 160.0f);
    sp44[1] += 340.0f;
    func_8008FB10(sp44, 2500.0f, 0.0f, 10.0f);
    switch (arg0->unk70_10) {
    case 1:
        func_808009C0_chfishshootgame(arg0);
        break;
    case 4:
        if (func_800CEAD0(0)) {
            func_808003B0_chfishshootgame(arg0, (void *)12);
        } else {
            arg0->unk58 -= delta;
            if (arg0->unk58 < 0.0f) {
                do {
                    r = rand_iBounded(0, mem->unk34);
                } while (r == mem->unk32);
                mem->unk32 = r;
                func_80108B04(arg0, 0);
                arg0->unk58 = (1.0f - func_800CEA60(0) / 60.0f) * -1.5f + 4.0f;
            }
        }
        break;
    case 5:
        if (func_80101E14(arg0, 0.999f)) {
            func_800FC6B0(0x17);
            func_800FCAE0(0x53, 0, 0xFA0);
            func_800FCA90(0x53);
            func_808003B0_chfishshootgame(arg0, (void *)6);
        }
        break;
    case 6:
    case 11:
        func_80800C78_chfishshootgame(arg0, (void *)7, 1.0f);
        break;
    case 9:
        func_80800C78_chfishshootgame(arg0, (void *)13, 1.0f);
    case 8:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808019C8_chfishshootgame, D_808019B8_chfishshootgame);
        break;
    case 3:
        if (func_80101E14(arg0, 0.02f)) {
            func_808001F0_chfishshootgame(arg0);
        }
        if (func_80101E14(arg0, 0.8f)) {
            func_808002E8_chfishshootgame(arg0, 1.1f);
        }
        if (0.2f < func_80101F24(arg0)) {
            if (func_80101F24(arg0) < 0.8f) {
                func_80800C24_chfishshootgame(arg0);
            }
        }
        if (func_80101E14(arg0, 0.999f)) {
            func_808003B0_chfishshootgame(arg0, (void *)10);
        }
        break;
    case 10:
        func_80800C78_chfishshootgame(arg0, (void *)12, 0.5f);
        break;
    case 7:
        if (func_80101F24(arg0) < 0.8f) {
            func_80800C24_chfishshootgame(arg0);
        }
        if (func_80101E14(arg0, 0.9f)) {
            func_808002E8_chfishshootgame(arg0, 1.0f);
        }
        if (func_80101E14(arg0, 0.999f)) {
            func_808003B0_chfishshootgame(arg0, (void *)(mem->pad30[0] ? 2 : 8));
        }
        break;
    case 2:
        break;
    }
    if (arg0->unk3C != NULL) {
        ml_vec3f_copy(func_80106790(arg0->unk3C)->position, arg0->position);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80801110_chfishshootgame.s")
#else
// NONMATCHING: arg0 kept in s0 instead of reloaded from its stack slot (frame 72 vs 64); default-case tail shape
s32 func_80801110_chfishshootgame(Actor *arg0, s32 arg1, s32 arg2)
{
    FishMem8080000C_chfishshootgame *mem;
    FishMem8080000C_chfishshootgame *mem2;
    f32 sp30[3];
    s32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
        case 0x95:
            func_8080000C_chfishshootgame(arg0);
            if (_glcutDll_entrypoint_20() != 0)
            {
                func_80102424(arg0, 8);
            }
            return 1;
        case 0x3D:
            if (arg2 != 0)
            {
                if (arg2 == 1)
                {
                    func_80800AF0_chfishshootgame(arg0);
                }
            }
            else
            {
                func_80800B30_chfishshootgame(arg0);
            }
            return 1;
        case 0x2E:
            func_8080076C_chfishshootgame(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0xE:
            if (arg2 == 0)
            {
                mem2 = actor_getAdditionalMem(arg0, 0);
                v = func_800D0634(0x21, 1);
                if (v != 0)
                {
                    ml_vec3f_copy(sp30, func_80106790((Unk80132ED0 *)v)->position);
                    if (sp30[1] < mem2->unk2C)
                    {
                        mem2->unk2C = sp30[1];
                    }
                    sp30[1] = mem2->unk2C;
                }
                else
                {
                    ml_vec3f_copy(sp30, arg0->position);
                }
                _capod_entrypoint_19(sp30);
                return 3;
            }
            func_80800A90_chfishshootgame(arg0, sp30);
            _capod_entrypoint_19(sp30);
            return 3;
        case 0xB:
            if (arg2 == 0)
            {
                _susubgame_entrypoint_5(arg0, (s32)mem + 0xB0, 3, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xFF0, 0xE, arg0->position, 0x63);
                return 4;
            }
            return 3;
        case 0x52:
            _gcdialogcamera_entrypoint_3((f32 *)D_808018B0_chfishshootgame, arg0->scale);
            return 1;
        case 0x57:
            return _susubgame_entrypoint_3(arg0, (s32)mem + 0xB0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        default:
            return 0;
    }
}
#endif

extern ActorData D_80801A00_chfishshootgame;
ActorData* chfishshootgame_entrypoint_1()
{
    return &D_80801A00_chfishshootgame;
}
void func_80801358_chfishshootgame(Actor *arg0)
{
    f32 sp28[2];

    func_80800A90_chfishshootgame(func_80106790(arg0->unk3C), (f32 *)((u8 *)arg0 + 0x18));
    func_800F18FC(arg0->position, (f32 *)((u8 *)arg0 + 0x18), sp28);
    arg0->rotation[1] = sp28[1];
    arg0->rotation[0] = -sp28[0];
}

void func_808013B8_chfishshootgame(Actor *arg0)
{
    *(f32 *)((u8 *)arg0 + 0x24) = time_getDelta() * arg0->unk58;
    func_8010B990(arg0, 0x100008);
    if (arg0->unk50 < arg0->position[1] + 40.0f)
    {
        arg0->position[1] = arg0->unk50 - 40.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80801424_chfishshootgame.s")
#else
// NONMATCHING: frame 56 vs 48 (arg1 kept in s2 instead of spilled to its incoming arg slot), beq vs beql, scheduling only
void func_80801424_chfishshootgame(Actor *arg0, s32 arg1)
{
    f32 *pos;
    s32 i;

    i = 0;
    if (arg1 == arg0->unk70_10) {
        return;
    }
    pos = arg0->position;
    switch (arg1) {
    case 1:
        func_800BABB8(_fxairbub_entrypoint_1(pos, 40.0f, arg0->unk50, 4.0f), pos, NULL, 1.0f, D_80801A48_chfishshootgame);
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801A64_chfishshootgame);
        break;
    case 3:
        break;
    case 4:
        func_800BABB8(_fxairbub_entrypoint_1(pos, 30.0f, arg0->unk50, 4.0f), pos, NULL, 1.0f, D_80801A48_chfishshootgame);
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_80801A6C_chfishshootgame);
        i = 1;
        break;
    case 5:
        i = 1;
        _subaddiefade_entrypoint_3(arg0);
        break;
    }
    func_80102424(arg0, arg1);
    if (i != 0) {
        actor_disableCollision(arg0);
    }
}
#endif

void func_80801568_chfishshootgame(Actor *arg0)
{
    arg0->scale = 0.3f;
    if (arg0->unk58 < 100.0f)
    {
        arg0->unk58 = rand_fBounded(100.0f, 200.0f);
    }
    func_80801358_chfishshootgame(arg0);
    *(u8 *)((u8 *)arg0 + 0x72) &= 0xFF03;
    func_80801424_chfishshootgame(arg0, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808015DC_chfishshootgame.s")
#else
// NONMATCHING: attempt below
void func_808015DC_chfishshootgame(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
        case 1:
            func_80101FDC(arg0, 2);
            break;
        case 2:
            func_80801358_chfishshootgame(arg0);
            func_808013B8_chfishshootgame(arg0);
            if (flag_getValue(0))
            {
                func_80801424_chfishshootgame(arg0, 5);
                break;
            }
            if (ml_vec3f_distance(arg0->position, (f32 *)arg0->actorData) < 100.0f)
            {
                func_80801424_chfishshootgame(arg0, 3);
            }
            break;
        case 3:
            if (func_80101E14(arg0, 0.54f))
            {
                func_808003B0_chfishshootgame(func_80106790(arg0->unk3C), (void *)5);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801A74_chfishshootgame);
                actor_disableCollision(arg0);
            }
            if (func_80101E14(arg0, 0.999f))
            {
                _subaddiefade_entrypoint_3(arg0);
            }
            break;
        case 4:
            if (arg0->rotation[0] != 0.0f)
            {
                arg0->rotation[0] *= 0.75f;
            }
            if (func_80101E14(arg0, 0.999f))
            {
                _subaddiefade_entrypoint_3(arg0);
            }
            break;
    }
}
#endif

s32 func_80801768_chfishshootgame(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40)
    {
        func_80801424_chfishshootgame(arg0, 4);
        return 1;
    }
    return 0;
}

extern ActorData D_80801A7C_chfishshootgame;
ActorData* chfishshootgame_entrypoint_2()
{
    return &D_80801A7C_chfishshootgame;
}
