#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 unk10;
} ChMineProspectorMem;

#define VEC28(a) ((f32 *)&(a)->actorData[4])

void *actor_getAdditionalMem(Actor *, u32);
void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_3(u32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_8(Actor *, u32);
void _suexpression_entrypoint_12(void *, f32, f32);
int rand_percentChance(f32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
void _subaddieaudioquick_entrypoint_3(Actor *, f32 *, s32 *, f32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, s32 *, s32 *);
void func_80101870(Actor *, void *);
s32 func_80104130(void);
void func_800DBEFC(s32, s32, f32 *);
s32 _subaddiedialog_entrypoint_9();
s32 _subaddiedialog_entrypoint_10(s32);
void func_80108B04(Actor *, u32);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
Actor *func_8010856C(s32, void *, f32 *);
Actor *func_80106790(Unk80132ED0 *);
void func_80108944(Actor *, Actor *);
void func_80105A9C(Actor *, f32);
void func_80800A64_chmineprospector(Actor *arg0, s32 arg1, s32 arg2);
void ml_vec3f_copy(f32 *, f32 *);
s32 _subaddiemarker_entrypoint_0(Actor *, s32, f32 *, s32);
s32 _glcutDll_entrypoint_20(void);
s32 flag_getValue(s32);
void func_80102424(Actor *, s32);
s32 _subaddiedialog_entrypoint_8(Actor *, f32 *, s32 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_3(s32 *, f32);
void _gcdialogcamera_entrypoint_4(f32 *);
void _gcdialogcamera_entrypoint_5(f32 *);
void _gcdialogcamera_entrypoint_8(void);
typedef struct {
    u8 pad0[0x78];
    u32 pad78_6 : 26;
    u32 unk78_5 : 1;
    u32 unk78_0 : 5;
} ChMineProspectorActor78;

typedef struct {
    u32 unk0_11 : 21;
    s32 unk0_1 : 10;
    u32 unk0_0 : 1;
} ChMineProspector80105494;

ChMineProspector80105494 *func_80105494(Actor *);
void *func_800D7520(s32);
void func_800C7A68(void *, f32, f32 *);
void actor_mark_delete(Actor *);
void _suexpression_entrypoint_10(void *, Unk80132ED0 *, u32);
void func_8008FB10(f32 *, f32, f32, f32);
void func_80105834(Actor *);
s32 func_80105998(Actor *, f32);
s32 func_80105A5C(Actor *);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void func_80800D34_chmineprospector(Actor *arg0);
void func_80800D8C_chmineprospector(Actor *arg0);
extern u8 D_8080111A_chmineprospector;
void _glcutDll_entrypoint_6(u32, u32);
void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void func_80800970_chmineprospector(Actor *arg0);
void func_8080068C_chmineprospector(Actor *arg0);
s32 func_80102320(Actor *, f32, f32);
s32 func_80800540_chmineprospector(Actor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_808005F0_chmineprospector(Actor *arg0);
void func_80800638_chmineprospector(Actor *arg0);
extern s32 D_80801104_chmineprospector[];
void _chbadshad_entrypoint_1(Actor *, f32 *, f32);
void func_8008FB10(f32 *, f32, f32, f32);
void func_808008A4_chmineprospector(Actor *arg0);
void func_808006EC_chmineprospector(Actor *arg0, s32 arg1, s32 arg2);
void func_8080084C_chmineprospector(Actor *arg0, s32 arg1, s32 arg2);
s32 func_80800910_chmineprospector(Actor *arg0, s32 arg1, s32 arg2);
extern s32 D_80800F20_chmineprospector[];
extern s32 D_80800F90_chmineprospector[];
extern s32 D_80800FBC_chmineprospector[];
extern s32 D_8080110C_chmineprospector[];
void func_808009B0_chmineprospector(Actor *arg0, s32 arg1, s32 arg2);
extern s32 D_80800F58_chmineprospector[];
extern s32 D_80800FB0_chmineprospector[];
extern s32 D_8080111C_chmineprospector[];
extern s32 D_80801128_chmineprospector[];
extern s32 D_80801134_chmineprospector[];
extern s32 D_80801144_chmineprospector[];
extern s32 D_80801168_chmineprospector[];
extern s32 D_80801178_chmineprospector[];
extern s32 D_80801184_chmineprospector[];
extern s32 D_80801194_chmineprospector[];
extern s32 D_808011A0_chmineprospector[];
extern s32 D_808011AC_chmineprospector[];

extern ActorData D_8080102C_chmineprospector;
ActorData* chmineprospector_entrypoint_0()
{
    return &D_8080102C_chmineprospector;
}
extern ActorData D_80801074_chmineprospector;
ActorData* chmineprospector_entrypoint_1()
{
    return &D_80801074_chmineprospector;
}
extern ActorData D_808010BC_chmineprospector;
ActorData* chmineprospector_entrypoint_2()
{
    return &D_808010BC_chmineprospector;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/prospector/func_80800024_chmineprospector.s")
#else
// NONMATCHING: stack slots/frame size (72 vs 64), delay-slot scheduling, jump table label
void func_80800024_chmineprospector(Actor *arg0)
{
    f32 *sp28;
    f32 sp34[3];

    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    sp28 = VEC28(arg0);
    ml_vec3f_copy(sp34, sp28);
    sp34[1] = arg0->position[1];
    func_8008FB10(sp34, 200.0f, -20.0f, ((s32)arg0->unk70_10 < 5) ? 120.0f : 80.0f);
    if (arg0->unk7C_12)
    {
        _chbadshad_entrypoint_1(arg0, sp34, arg0->scale);
    }
    switch (arg0->unk70_10)
    {
    case 1:
        _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        func_808005F0_chmineprospector(arg0);
        if (flag_getValue(0x5C))
        {
            func_80800540_chmineprospector(arg0, (s32)D_80800F58_chmineprospector, 7, 2);
        }
        else
        {
            func_80800540_chmineprospector(arg0, (s32)D_80800F20_chmineprospector, 7, 2);
        }
        break;
    case 2:
        if (func_80101DDC(arg0))
        {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        if (func_80102320(arg0, 0.38f, 0.8f) == 0)
        {
            _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        }
        func_80800638_chmineprospector(arg0);
        break;
    case 4:
        if (func_80101DDC(arg0))
        {
            func_80102424(arg0, 1);
        }
        break;
    case 5:
        if (func_80101DDC(arg0))
        {
            func_808009B0_chmineprospector(arg0, 3, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF90, 0xE, sp28, 0x3F);
            func_80102424(arg0, 7);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801104_chmineprospector, 0.8f);
        break;
    case 6:
        func_8080068C_chmineprospector(arg0);
        func_80800540_chmineprospector(arg0, (s32)D_80800F90_chmineprospector, 4, 7);
        break;
    case 7:
        func_8080068C_chmineprospector(arg0);
        break;
    case 8:
        func_8080068C_chmineprospector(arg0);
        break;
    default:
        break;
    }
}
#endif

void func_8080029C_chmineprospector(Actor *arg0)
{
    f32 sp28[6];
    ChMineProspectorMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(VEC28(arg0), arg0->position);
    if (_subaddiemarker_entrypoint_0(arg0, 0x152, sp28, 1))
    {
        ml_vec3f_copy(mem->unk0, sp28);
        mem->unkC = sp28[4];
    }
    if (_glcutDll_entrypoint_20())
    {
        func_80102424(arg0, 8);
    }
    else if (flag_getValue(0x83))
    {
        func_80102424(arg0, 6);
    }
}

void func_80800340_chmineprospector(Actor *arg0, void *arg1)
{
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12)
    {
        func_800DBEFC(func_80104130(), 4, VEC28(arg0));
        VEC28(arg0)[1] = arg0->position[1];
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/prospector/func_80800398_chmineprospector.s")
#else
// NONMATCHING: jump table label/rodata and placement of the tail li v0,1
s32 func_80800398_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    ChMineProspectorMem *mem;

    switch (arg1)
    {
    case 0xB:
        if (arg2 == 8)
        {
            func_80800970_chmineprospector(arg0);
            return 4;
        }
        return 3;
    case 0x2E:
        func_808006EC_chmineprospector(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x2F:
        func_8080084C_chmineprospector(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x31:
        flag_setValueTrue(0x83);
        func_80102424(arg0, 5);
        return 1;
    case 0x3D:
        func_808008A4_chmineprospector(arg0);
        return 1;
    case 0x54:
        _gcdialogcamera_entrypoint_3(D_80800FBC_chmineprospector, arg0->scale);
        _gcdialogcamera_entrypoint_4(VEC28(arg0));
        return 1;
    case 0x57:
        return func_80800910_chmineprospector(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        mem = actor_getAdditionalMem(arg0, 0);
        _suexpression_entrypoint_7(arg0, 1, 0x3F);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        mem->unk10 = 0;
        break;
    case 0x30:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x55:
    case 0x56:
    default:
        return 0;
    }
    return 1;
}
#endif

s32 func_80800540_chmineprospector(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 v;

    D_8080111A_chmineprospector = arg3;
    v = _subaddiedialog_entrypoint_8(arg0, VEC28(arg0), D_8080110C_chmineprospector, arg1, arg2);
    if (v == 0)
    {
        return 0;
    }
    switch (_subaddiedialog_entrypoint_9(arg0, v, arg1, arg2))
    {
    case 1:
        func_808009B0_chmineprospector(arg0, 3, 0);
        break;
    case 2:
        func_808009B0_chmineprospector(arg0, 3, 1);
        break;
    }
    return 1;
}

void func_808005F0_chmineprospector(Actor *arg0)
{
    if (rand_percentChance(0.2f))
    {
        _subaddieaudioquick_entrypoint_3(arg0, VEC28(arg0), D_80800FB0_chmineprospector, 0.8f);
    }
}

void func_80800638_chmineprospector(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, VEC28(arg0), D_8080111C_chmineprospector, 0.03f);
    _subaddieaudioquick_entrypoint_3(arg0, VEC28(arg0), D_80800FB0_chmineprospector, 0.65f);
}

void func_8080068C_chmineprospector(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, VEC28(arg0), D_80801128_chmineprospector, D_80801144_chmineprospector);
    if (rand_percentChance(0.3f))
    {
        _subaddieaudioquick_entrypoint_3(arg0, VEC28(arg0), D_80801134_chmineprospector, 0.5f);
    }
}

void func_808006EC_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 next;

    if (arg1 == 0xF90)
    {
        collectable_spawnItem(0x10, 1, 0, 1, 0);
        func_80800A64_chmineprospector(arg0, 8, 0x30);
        func_80102424(arg0, 6);
        return;
    }
    sp34 = _subaddiedialog_entrypoint_9(arg0, arg1, D_80800F20_chmineprospector, 7);
    sp30 = _subaddiedialog_entrypoint_9(arg0, arg1, D_80800F58_chmineprospector, 7);
    sp2C = _subaddiedialog_entrypoint_9(arg0, arg1, D_80800F90_chmineprospector, 4);
    if (_subaddiedialog_entrypoint_10(sp2C))
    {
        func_80800970_chmineprospector(arg0);
        func_80102424(arg0, 6);
        return;
    }
    if (sp34 == 1)
    {
        func_80800970_chmineprospector(arg0);
        func_80102424(arg0, 4);
        _glcutDll_entrypoint_6(0xB9, 0xC);
        return;
    }
    if (!_subaddiedialog_entrypoint_10(sp30))
    {
        next = (arg0->unk70_10 == 7) ? 6 : 4;
        func_80800970_chmineprospector(arg0);
        func_80102424(arg0, next);
    }
}

void func_8080084C_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_subaddiedialog_entrypoint_10(_subaddiedialog_entrypoint_9(arg0, arg1, D_80800F58_chmineprospector, 7)))
    {
        func_80800A64_chmineprospector(arg0, 1, 0x30);
        func_80108B04(arg0, 0);
    }
}

void func_808008A4_chmineprospector(Actor *arg0)
{
    Actor *spawned;
    Unk80132ED0 *unk;
    ChMineProspectorMem *mem;
    f32 sp20[2];

    unk = arg0->unk0;
    mem = actor_getAdditionalMem(arg0, 0);
    sp20[0] = 0.0f;
    sp20[1] = mem->unkC;
    spawned = func_8010856C(0x152, mem, sp20);
    func_80108944(spawned, func_80106790(unk));
    func_80105A9C(spawned, 450.0f);
}

s32 func_80800910_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2))
    {
        if (((ChMineProspectorMem *)actor_getAdditionalMem(arg0, 0))->unk10 != 2)
        {
            func_808009B0_chmineprospector(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800970_chmineprospector(Actor *arg0)
{
    ChMineProspectorMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk10 != 0)
    {
        _capod_entrypoint_3(0);
        mem->unk10 = 0;
    }
}

void func_808009B0_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    ChMineProspectorMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk10)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xF, 0);
    case 1:
        _capod_entrypoint_8(1);
        mem->unk10 = 2;
        _gcdialogcamera_entrypoint_3(D_80800FBC_chmineprospector, arg0->scale);
        _gcdialogcamera_entrypoint_4(VEC28(arg0));
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_80800A64_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    ChMineProspectorMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk10)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0xF, arg2);
    case 2:
        mem->unk10 = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/prospector/func_80800AF0_chmineprospector.s")
#else
// NONMATCHING: the state load lands in $v0 where the original uses $v1
void func_80800AF0_chmineprospector(Actor *arg0)
{
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_8008FB10(arg0->position, 60.0f, 0.0f, 40.0f);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80105834(arg0);
        if (func_80105998(arg0, 0.2f))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF91, 6, arg0->position, 0x32);
        }
        if (func_80105998(arg0, 0.6f))
        {
            event_sendToActorsOfType(0x143, 0x31, 0);
        }
        if (func_80105A5C(arg0))
        {
            func_80102424(arg0, 2);
        }
        func_80800D34_chmineprospector(arg0);
        break;
    case 2:
        func_80800D8C_chmineprospector(arg0);
        break;
    }
}
#endif

void func_80800BF4_chmineprospector(Actor *arg0)
{
    if (!flag_getValue(0x5C) && !_glcutDll_entrypoint_20())
    {
        actor_mark_delete(arg0);
        return;
    }
    if (flag_getValue(0x83) || _glcutDll_entrypoint_20())
    {
        func_800C7A68(func_800D7520(func_80105494(arg0)->unk0_1), 0.999f, arg0->position);
        func_80102424(arg0, 2);
    }
    else if (((ChMineProspectorActor78 *)arg0)->unk78_5)
    {
        actor_mark_delete(arg0);
        return;
    }
    func_80105A9C(arg0, 450.0f);
}

s32 func_80800CD4_chmineprospector(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x95:
        _suexpression_entrypoint_7(arg0, 1, 0x32);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800D34_chmineprospector(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801168_chmineprospector, 0.5f);
    if (rand_percentChance(0.1f))
    {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801178_chmineprospector);
    }
}

void func_80800D8C_chmineprospector(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801184_chmineprospector, D_808011AC_chmineprospector);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801194_chmineprospector, 0.75f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011A0_chmineprospector, 0.6f);
}

void func_80800DF8_chmineprospector(s32 arg0) 
{
}
void func_80800E00_chmineprospector(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1))
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
