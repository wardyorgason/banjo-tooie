#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u8 unk12;
    u8 unk13;
} PlateEntry;

PlateEntry* func_80800FCC_chbilldrillplate(void);
PlateEntry* func_80801020_chbilldrillplate(void);

extern ActorData D_808010DC_chbilldrillplate;
ActorData* chbilldrillplate_entrypoint_0()
{
    return &D_808010DC_chbilldrillplate;
}
extern ActorData D_80801124_chbilldrillplate;
ActorData* chbilldrillplate_entrypoint_1()
{
    return &D_80801124_chbilldrillplate;
}
extern ActorData D_8080116C_chbilldrillplate;
ActorData* chbilldrillplate_entrypoint_2()
{
    return &D_8080116C_chbilldrillplate;
}
void actor_mark_delete(Actor*);
int rand_percentChance(f32);

void func_80800024_chbilldrillplate(Actor* arg0)
{
    if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC)) {
        actor_mark_delete(arg0);
        return;
    }
    _subaddiefade_entrypoint_14(arg0);
    *(f32*)((u8*)arg0 + 0x28) = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * 200.0f;
}

extern s32 D_808011B4_chbilldrillplate[];
void _chbounce_entrypoint_3(f32);
void func_8010A624(Actor*);
s32 timer_reachedZero(f32*);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
void func_808002A0_chbilldrillplate(Actor* arg0);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);

typedef struct {
    u32 pad : 28;
    u32 flag3 : 1;
} BillPlateFlags;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillplate/func_808000B0_chbilldrillplate.s")
#else
// NONMATCHING: float register numbers, fadd operand order, rodata offset (earlier float functions still asm)
void func_808000B0_chbilldrillplate(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x2C))) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011B4_chbilldrillplate);
            *(f32*)((u8*)arg0 + 0x2C) = 0.4f;
        }
        arg0->rotation[1] = ml_normalizeAngle_f(time_getDelta() * 600.0f + arg0->rotation[1]);
        arg0->position[1] = arg0->position[1] + time_getDelta() * 50.0f;
        if (_subaddieDll_entrypoint_6(arg0, 0xB)) {
            _chbounce_entrypoint_3(arg0->rotation[1]);
            _chbounce_entrypoint_5(0x1B, (s32)arg0);
            func_80101FDC(arg0, 3);
            func_8010A624(arg0);
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011B4_chbilldrillplate);
            *(f32*)((u8*)arg0 + 0x30) = 1.2f;
        }
        break;
    case 3:
        arg0->rotation[0] = ml_normalizeAngle_f(*(f32*)((u8*)arg0 + 0x28) * time_getDelta() + arg0->rotation[0]);
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x30))) {
            func_808002A0_chbilldrillplate(arg0);
        }
        if (!((BillPlateFlags*)((u8*)arg0 + 0x78))->flag3) {
            _subaddiefade_entrypoint_3(arg0);
            func_80101FDC(arg0, 4);
            func_80103110(arg0, 0);
        }
        break;
    }
}
#endif

s32 func_80800240_chbilldrillplate(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3F:
        if (_subaddieDll_entrypoint_5(arg0, *(s32*)&arg2) != 0) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);

void func_808002A0_chbilldrillplate(Actor* arg0)
{
    Actor* arr[4];
    s32 n;
    s32 i;
    s32 count;
    PlateEntry* e;

    n = _subaddiefind_entrypoint_4(0x3DC, arr, 4);
    count = n;
    for (i = 0; i < n; i++) {
        if ((s32)arr[i]->unk70_10 >= 3) {
            count--;
        }
    }
    if (count == 3 || count == 0) {
        e = func_80800FCC_chbilldrillplate();
        if (count == 0) {
            flag_setValueTrue(e->unkC);
        }
        _glcutDll_entrypoint_6(e->unk2, e->unkE);
    }
}

void func_80800358_chbilldrillplate(Actor* arg0)
{
    PlateEntry* e;
    f32* mem;

    e = func_80801020_chbilldrillplate();
    mem = actor_getAdditionalMem(arg0, 0);
    *(f32*)((u8*)arg0 + 0x34) = 600.0f;
    *(f32*)((u8*)arg0 + 0x28) = arg0->position[1];
    arg0->position[1] = arg0->position[1] + (f32)(u32)e->unk4;
    _subaddielink_entrypoint_0((s32*)mem);
    _subaddiefade_entrypoint_14(arg0);
    if (e->unk10) {
        mem[2] = 25.0f;
    }
}

extern s32 D_808011C4_chbilldrillplate[];
extern s32 D_808011D4_chbilldrillplate[];
extern s32 D_808011E0_chbilldrillplate[];
extern s32 D_808011F0_chbilldrillplate[];
void _subaddieDll_entrypoint_7(Actor*, s32);
s32 _subaddielink_entrypoint_2(s32*);
Actor* _subaddielink_entrypoint_4(s32*);
s32 func_800E15CC(s32, f32, f32);
void func_80018820(s32, f32, f32);
void func_80103014(Actor*);
void func_80800B9C_chbilldrillplate(Actor*);
s32 func_80800C98_chbilldrillplate(Actor*, f32*, f32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
f32 rand_fBounded(f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillplate/func_80800408_chbilldrillplate.s")
#else
// NONMATCHING: stack slots of handle/sp48 (+8), fadd operand order, rodata offset; same operations
void func_80800408_chbilldrillplate(Actor* arg0)
{
    f32* mem;
    f32 sp58;
    f32 sp48[3];
    s32 handle;
    s32 i;
    f32 t;
    Actor* link;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        if (!arg0->unk64_20) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011C4_chbilldrillplate);
            arg0->unk64_20 = 1;
        }
        _subaddieDll_entrypoint_7(arg0, 8);
        if (_subaddielink_entrypoint_2((s32*)mem)) {
            _subaddieDll_entrypoint_7(_subaddielink_entrypoint_4((s32*)mem), 8);
        }
        if (timer_reachedZero(&arg0->unk58)) {
            func_80800B9C_chbilldrillplate(arg0);
            func_80101FDC(arg0, 4);
        }
        break;
    case 3:
        if (!arg0->unk64_20) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011C4_chbilldrillplate);
            arg0->unk64_20 = 1;
        }
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x30))) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011D4_chbilldrillplate);
        }
        _subaddieDll_entrypoint_7(arg0, 8);
        if (_subaddielink_entrypoint_2((s32*)mem)) {
            _subaddieDll_entrypoint_7(_subaddielink_entrypoint_4((s32*)mem), 8);
        }
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
            func_80103110(arg0, 0);
        }
        break;
    case 4:
        t = time_getDelta();
        arg0->position[1] = arg0->position[1] - *(f32*)((u8*)arg0 + 0x34) * t;
        *(f32*)((u8*)arg0 + 0x34) += 2500.0f * t;
        func_80800C98_chbilldrillplate(arg0, &sp58, *(f32*)((u8*)arg0 + 0x34) * t);
        if (arg0->position[1] < sp58) {
            arg0->position[1] = sp58;
            *(f32*)((u8*)arg0 + 0x34) = 600.0f;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808011E0_chbilldrillplate);
            handle = func_800B53A4(8);
            for (i = 0; i < 8; i++) {
                ml_vec3f_copy(sp48, arg0->position);
                ml_translateAngleDist(sp48, i * 45.0f, rand_fBounded(100.0f, 120.0f));
                func_800BABB8(handle, sp48, arg0->position, 1.5f, D_808011F0_chbilldrillplate);
            }
            func_800E15CC(0, 30.0f, 0.9f);
            func_80018820(0, 2.0f, 0.3f);
            func_80101FDC(arg0, 5);
            func_80103110(arg0, 0);
        }
        if (_subaddielink_entrypoint_2((s32*)mem)) {
            link = _subaddielink_entrypoint_4((s32*)mem);
            link->position[1] = arg0->position[1] + mem[2];
            func_80103014(link);
        }
        break;
    }
}
#endif

Actor* func_80800978_chbilldrillplate(Actor*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _subaddieDll_entrypoint_0(Actor*);
Actor* _subaddiefind_entrypoint_0(f32*, s32, s32, s32);
void _subaddielink_entrypoint_1(s32*, s32);
s32 _glcutDll_entrypoint_19(u32);
void func_80103140(Actor*, u32, u16);
void func_800FC660(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillplate/func_80800738_chbilldrillplate.s")
#else
// NONMATCHING: stack slot assignment of e2/mem swapped, beqzl scheduling, fadd operand order; same operations
s32 func_80800738_chbilldrillplate(Actor* arg0, s32 arg1, s32 arg2)
{
    PlateEntry* e;
    PlateEntry* e2;
    s32 id;
    f32* mem;
    Actor* link;
    Actor* r;

    if (arg1 == 0x49) {
        e = func_80801020_chbilldrillplate();
        if (arg2 == e->unkE) {
            func_80103110(arg0, 1);
            if (flag_getValue(e->unkC)) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = 1.0f;
                func_800FC660(0x10);
                r = func_80800978_chbilldrillplate(arg0);
                *(s32*)((u8*)r + 0x2C) = 0;
                _capod_entrypoint_13(r->unk0, NULL, e->unk8, 0x900);
            } else {
                *(s32*)((u8*)arg0 + 0x2C) = 1;
                *(f32*)((u8*)arg0 + 0x30) = 0.5f;
                func_80101FDC(arg0, 3);
                arg0->unk58 = 1.0f;
                _capod_entrypoint_13(arg0->unk0, NULL, e->unkA, 0x900);
            }
            return 1;
        }
    }
    if (arg1 == 0x95) {
        mem = actor_getAdditionalMem(arg0, 0);
        e2 = func_80801020_chbilldrillplate();
        if (e2->unk12 != 0) {
            _subaddieDll_entrypoint_0(arg0);
        }
        func_80103140(arg0, e2->unk6, arg0->unk0->unk16);
        _subaddielink_entrypoint_0((s32*)mem);
        id = e2->unk10;
        if (id != 0) {
            r = _subaddiefind_entrypoint_0(arg0->position, id, -1, 0);
            if (r != NULL) {
                _subaddielink_entrypoint_1((s32*)mem, *(s32*)r);
            }
        }
        if (_glcutDll_entrypoint_19(e2->unkE) == 0) {
            if (flag_getValue(e2->unkC)) {
                *(s32*)((u8*)arg0 + 0x2C) = 0;
                arg0->position[1] = *(f32*)((u8*)arg0 + 0x28);
            } else {
                *(s32*)((u8*)arg0 + 0x2C) = 1;
            }
        }
        link = _subaddielink_entrypoint_4((s32*)mem);
        if (link != NULL) {
            link->position[1] = arg0->position[1] + mem[2];
            func_80103014(link);
        }
    }
    return 0;
}
#endif

void func_80800924_chbilldrillplate(Actor* arg0, void* arg1)
{
    func_800DF744(1, func_80801020_chbilldrillplate()->unk13 ? 0 : *(s32*)((u8*)arg0 + 0x2C));
    func_80101870(arg0, arg1);
}

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
Actor* func_80108528(s32, f32[3], s32, Actor**);

Actor* func_80800978_chbilldrillplate(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    switch (map_getCurrent()) {
    case 0x101:
        ml_vec3f_assign_value(sp34, 180.0f, 480.0f, 180.0f);
        ml_vec3f_add(sp34, arg0->position);
        func_80108528(0x473, sp34, 0, &arg0);
        ml_vec3f_assign_value(sp34, -180.0f, 480.0f, 180.0f);
        ml_vec3f_add(sp34, arg0->position);
        func_80108528(0x473, sp34, 0, &arg0);
        ml_vec3f_assign_value(sp34, 180.0f, 480.0f, -180.0f);
        ml_vec3f_add(sp34, arg0->position);
        func_80108528(0x473, sp34, 0, &arg0);
        ml_vec3f_assign_value(sp34, -180.0f, 480.0f, -180.0f);
        ml_vec3f_add(sp34, arg0->position);
        func_80108528(0x473, sp34, 0, &arg0);
        break;
    case 0x107:
        ml_vec3f_assign_value(sp28, 130.0f, 20.0f, 130.0f);
        ml_vec3f_add(sp28, arg0->position);
        func_80108528(0x473, sp28, 0, &arg0);
        ml_vec3f_assign_value(sp28, -130.0f, 20.0f, 130.0f);
        ml_vec3f_add(sp28, arg0->position);
        func_80108528(0x473, sp28, 0, &arg0);
        ml_vec3f_assign_value(sp28, 130.0f, 20.0f, -130.0f);
        ml_vec3f_add(sp28, arg0->position);
        func_80108528(0x473, sp28, 0, &arg0);
        ml_vec3f_assign_value(sp28, -130.0f, 20.0f, -130.0f);
        ml_vec3f_add(sp28, arg0->position);
        func_80108528(0x473, sp28, 0, &arg0);
        break;
    }
    return arg0;
}

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_80101010(f32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80801220_chbilldrillplate[];

void func_80800B9C_chbilldrillplate(Actor* arg0)
{
    f32 sp2C[3];
    f32 sp20[3];

    switch (map_getCurrent()) {
    case 0x101:
        ml_vec3f_assign_value(sp2C, 180.0f, 680.0f, 180.0f);
        ml_vec3f_add(sp2C, arg0->position);
        func_80101010(sp2C);
        event_sendToActorsOfType(0x473, 5, 0);
        _subaddieaudioquick_entrypoint_2(arg0, sp2C, D_80801220_chbilldrillplate);
        break;
    case 0x107:
        ml_vec3f_assign_value(sp20, 130.0f, 220.0f, 130.0f);
        ml_vec3f_add(sp20, arg0->position);
        func_80101010(sp20);
        event_sendToActorsOfType(0x473, 5, 0);
        _subaddieaudioquick_entrypoint_2(arg0, sp20, D_80801220_chbilldrillplate);
        break;
    }
}

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
void func_8010A624(Actor*);
void func_8010A63C(Actor*);

s32 func_80800C98_chbilldrillplate(Actor* arg0, f32* arg1, f32 arg2)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];
    s32 ret;

    ml_vec3f_copy(sp3C, arg0->position);
    ml_vec3f_copy(sp30, arg0->position);
    sp3C[1] += 20.0f + arg2;
    sp30[1] -= 20.0f;
    func_8010A624(arg0);
    if (func_800C6A7C(sp3C, sp30, sp24, 0x20020)) {
        ret = 1;
    } else {
        ret = 0;
    }
    func_8010A63C(arg0);
    if (ret) {
        *arg1 = sp30[1];
    }
    return ret;
}

void actor_mark_delete(Actor*);

void func_80800D5C_chbilldrillplate(Actor* arg0)
{
    if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC)) {
        actor_mark_delete(arg0);
    } else {
        _subaddiefade_entrypoint_14(arg0);
    }
}

s32 timer_reachedZero(f32*);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
f32 rand_fBounded(f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
void _chexploder_entrypoint_3(void*, void*, u32);
extern s32 D_80801234_chbilldrillplate[];
extern s32 D_80801244_chbilldrillplate[];

void func_80800DA4_chbilldrillplate(Actor* arg0)
{
    f32 sp7C[3];
    f32 sp70[3];
    s32 i;
    s32 handle;

    if (arg0->unk70_10 == 2) {
        if (timer_reachedZero(&arg0->unk58)) {
            ml_vec3f_copy(sp7C, arg0->position);
            sp7C[1] -= 150.0f;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801234_chbilldrillplate);
            handle = func_800B53A4(5);
            for (i = 0; i < 5; i++) {
                ml_vec3f_copy(sp70, arg0->position);
                ml_translateAngleDist(sp70, i * 72.0f, rand_fBounded(100.0f, 120.0f));
                func_800BABB8(handle, sp70, sp7C, 1.4f, D_80801244_chbilldrillplate);
            }
            _chexploder_entrypoint_3(arg0, sp7C, 8);
        }
    }
}

void _chexploder_entrypoint_6(Actor*, f32, f32);

s32 func_80800F24_chbilldrillplate(Actor* arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x95:
        if (flag_getValue(func_80800FCC_chbilldrillplate()->unkC)) {
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.16f;
            func_80103110(arg0, 1);
        }
        break;
    case 0x90:
        _chexploder_entrypoint_6(func_80106790(func_80101080()), 500.0f, 600.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

extern PlateEntry D_808010A0_chbilldrillplate[];

PlateEntry* func_80800FCC_chbilldrillplate(void)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 3; i++) {
        if (D_808010A0_chbilldrillplate[i].unk0 == map) {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}

PlateEntry* func_80801020_chbilldrillplate(void)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 3; i++) {
        if (D_808010A0_chbilldrillplate[i].unk2 == map) {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}
