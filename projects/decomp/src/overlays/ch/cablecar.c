/* core2/1ECE0B0.h declares func_800F4F34 void; the function returns a value. */
#define func_800F4F34 func_800F4F34_void_proto
#include "common.h"
#include "ch/switch.h"
#include "core2/1EB5980.h"
#include "core2/1ED8C80.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core1/1E2D890.h"
#include "gameflags.h"
#undef func_800F4F34
s32 func_800F4F34(s32, f32*, f32, f32);

extern f32 D_80800F40_chcablecar[3];
extern s16 D_80800F4C_chcablecar[];
extern s16 D_80800F58_chcablecar[];
extern u32 D_80800F68_chcablecar[];

void _mlwave_entrypoint_0(void*, f32, f32);
void _mlwave_entrypoint_1(void*);
f32 _mlwave_entrypoint_5(void*, f32, f32);
void ml_vec3s_assign_value(s16*, s16, s16, s16);
s32 func_8080070C_chcablecar(Actor*, f32);
void func_80800598_chcablecar(Actor*);
void func_8080069C_chcablecar(Actor*);
void func_808005E0_chcablecar(Actor*);
void func_808007C8_chcablecar(Actor*, s32, s32);
s32 func_80800BD0_chcablecar(Actor*);
void func_80800AF4_chcablecar(Actor*, s32);
void func_80800D14_chcablecar(Actor*, s32);
void func_80800914_chcablecar(Actor*);
void func_808004EC_chcablecar(Actor*);
void func_80800B74_chcablecar();
void func_80800DC8_chcablecar(Actor*);
void _susubgame_entrypoint_8(Actor*, void*, s32, s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
} cablecarEventArgs;

typedef struct {
    s16 unk0[3];
    s16 unk6[3];
    f32 unkC;
    u8 unk10;
} cablecarMemory;

extern ActorData D_80800EB0_chcablecar;
ActorData* chcablecar_entrypoint_0()
{
    return &D_80800EB0_chcablecar;
}
extern ActorData D_80800EF8_chcablecar;
ActorData* chcablecar_entrypoint_1()
{
    return &D_80800EF8_chcablecar;
}
void func_80800018_chcablecar(Actor* arg0)
{
    cablecarMemory* mem;
    f32 dt;
    s32 flag;
    f32 vB[3];
    f32 vA[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    flag = 0;
    func_80800598_chcablecar(arg0);
    func_8080069C_chcablecar(arg0);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0xD4)) {
            func_808007C8_chcablecar(arg0, 1, 4);
        }
        func_808005E0_chcablecar(arg0);
        break;
    case 2:
        if (func_80800BD0_chcablecar(arg0)) {
            func_808007C8_chcablecar(arg0, 2, 5);
        }
        func_808005E0_chcablecar(arg0);
        break;
    case 3:
        if (!arg0->unk0->unk28_12) {
            func_8010D254(vB);
            ml_vec3f_copy(vA, arg0->position);
            vA[1] -= 400.0f;
            if (ml_vec3f_distance_sq(vA, vB) > 3062500.0f) {
                flag_setValueFalse(0x67E);
                func_80101FDC(arg0, 6);
            }
        } else if (func_80800BD0_chcablecar(arg0)) {
            func_808007C8_chcablecar(arg0, 4, 4);
        }
        func_808005E0_chcablecar(arg0);
        break;
    case 4:
        flag = 1;
        if (func_8080070C_chcablecar(arg0, mem->unkC - dt * 0.045f)) {
            _susubgame_entrypoint_4(arg0, (u8*)mem + 0x2C);
            flag_setValueFalse(0x67E);
            func_80800AF4_chcablecar(arg0, 2);
        }
        break;
    case 5:
        flag = 1;
        if (func_8080070C_chcablecar(arg0, mem->unkC + dt * 0.045f)) {
            _susubgame_entrypoint_4(arg0, (u8*)mem + 0x2C);
            flag_setValueTrue(0x67E);
            func_80800AF4_chcablecar(arg0, 3);
            _subaddieDll_entrypoint_4(arg0, 1);
        }
        break;
    case 6:
        flag = 1;
        if (func_8080070C_chcablecar(arg0, mem->unkC - dt * 0.045f)) {
            _subaddieDll_entrypoint_4(arg0, 0);
            func_80101FDC(arg0, 2);
        }
        break;
    case 7:
        func_808005E0_chcablecar(arg0);
        break;
    default:
        break;
    }
    func_80800D14_chcablecar(arg0, flag);
    func_80800914_chcablecar(arg0);
    arg0->unk0->unk28_12 = 0;
}

void func_808002E0_chcablecar(Actor* arg0)
{
    cablecarMemory* mem;
    s32 sp20;
    s32 sp24;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, (u8*)mem + 0x2C, 0);
    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        func_8010A624(arg0);
        *(u8*)((u8*)arg0 + 0x7E) &= ~0x40;
    }
    ml_vec3f_to_vec3s(mem->unk0, arg0->position);
    ml_vec3s_assign_value(mem->unk6, -0x206C, 0xA73, 0);
    arg0->actorData[4] = 0;
    sp20 = flag_getValue(FLAG2_67E_UNK);
    sp24 = flag_getValue(0xD4);
    if (sp20 == 0 && sp24 != 0) {
        mem->unkC = 0.0f;
        func_8080070C_chcablecar(arg0, mem->unkC);
        func_80101FDC(arg0, 2);
    } else if (sp20) {
        mem->unkC = 1.0f;
        func_8080070C_chcablecar(arg0, mem->unkC);
        func_80101FDC(arg0, 3);
        _subaddieDll_entrypoint_4(arg0, 1);
    } else {
        mem->unkC = 0.1f;
        func_8080070C_chcablecar(arg0, mem->unkC);
    }
    _mlwave_entrypoint_0((u8*)mem + 0x10, 100.0f, 15.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablecar/func_80800424_chcablecar.s")
#else
// NONMATCHING: only temp register numbers differ in the 0x91 case (t6/t7 vs t7/t8)
s32 func_80800424_chcablecar(Actor* arg0, s32 arg1, cablecarEventArgs arg2)
{
    switch (arg1) {
    case 0x3D:
        func_80800DC8_chcablecar(arg0);
        return 1;
    case 0x2E:
        func_80800B74_chcablecar(arg0, arg2.unk0, arg2.unk2);
        return 1;
    case 0x1F:
        func_808004EC_chcablecar(arg0);
        return 1;
    case 0x95:
        if (map_getCurrent() == MAP_D6_WW_WITCHYWORLD) {
            func_80108B04(arg0, 0);
        }
        return 1;
    case 0x91:
        *(u8*)((u8*)arg0->unk0 + 0x2A) |= 0x10;
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_808004EC_chcablecar(Actor* arg0)
{
    cablecarMemory* mem;
    s32 alpha;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkC < 0.4f) {
        alpha = 0;
    } else if (mem->unkC > 0.6f) {
        alpha = 0xFF;
    } else {
        alpha = ml_map_f(mem->unkC, 0.4f, 0.6f, 0.0f, 255.0f);
    }
    func_801015D0(arg0);
    func_800DF6BC(alpha, 0xFF);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablecar/func_80800598_chcablecar.s")
#else
// NONMATCHING: temp spill slot is 0x1C where the original has 0x18 (same frame size, same code)
void func_80800598_chcablecar(Actor* arg0)
{
    void* temp;

    temp = (u8*)actor_getAdditionalMem(arg0, 0) + 0x10;
    _mlwave_entrypoint_1(temp);
    arg0->rotation[0] = _mlwave_entrypoint_5(temp, -5.0f, 5.0f);
}
#endif

void func_808005E0_chcablecar(Actor* arg0) {
    void* temp_a0;
    cablecarMemory* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_a0 = &temp_v0->unk10;
    if (temp_v0->unkC < 0.5f) {
        if ((_mlwave_entrypoint_9(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F4C_chcablecar);
        }
    } else if ((_mlwave_entrypoint_9(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F58_chcablecar);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablecar/func_8080069C_chcablecar.s")
#else
// NONMATCHING: only a dead `b` to the next instruction (before `move a2,zero`) is missing
void func_8080069C_chcablecar(Actor* arg0)
{
    s32 cond;

    cond = 1;
    switch (arg0->unk70_10) {
    case 4:
    case 5:
    case 6:
        break;
    default:
        cond = 0;
        break;
    }
    if (cond || (!cond && arg0->unk5F)) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, cond, D_80800F68_chcablecar);
    }
}
#endif

s32 func_8080070C_chcablecar(Actor* arg0, f32 arg1)
{
    cablecarMemory* mem;
    s32 ret;
    f32 sp2C[3];
    f32 sp20[3];

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 0;
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
        ret = 1;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
        ret = 1;
    }
    ml_vec3s_to_vec3f(sp2C, mem->unk6);
    ml_vec3s_to_vec3f(sp20, mem->unk0);
    func_800EFE50(arg0->position, sp20, sp2C, arg1);
    mem->unkC = arg1;
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablecar/func_808007C8_chcablecar.s")
#else
// NONMATCHING: state kept in $s1 instead of the 0x34($sp) slot; branch-likely/scheduling only
void func_808007C8_chcablecar(Actor* arg0, s32 arg1, s32 arg2)
{
    cablecarMemory* mem;
    s32 code;
    s32 state;

    state = arg1;
    mem = actor_getAdditionalMem(arg0, 0);
    _subaddieDll_entrypoint_4(arg0, 1);
    func_801039E4(arg0->unk0);
    func_80103D48(arg0);
    if (state == 2) {
        if (func_800DA9E4(0xBF, 1)) {
            state = 3;
        }
    }
    switch (state) {
    case 3:
        _susubgame_entrypoint_8(arg0, (u8*)mem + 0x2C, 0x2F, 0x10010, 0);
        break;
    case 4:
        _susubgame_entrypoint_8(arg0, (u8*)mem + 0x2C, 0x2E, 0x10010, 0);
        break;
    default:
        if (state == 1) {
            code = 0x1D;
        } else {
            code = 0x21;
        }
        func_80015178(3);
        *(u8*)((u8*)arg0->unk0 + 0x2A) |= 0x20;
        _susubgame_entrypoint_6(arg0, (u8*)mem + 0x2C, code, 0x10070, 0);
        break;
    }
    arg0->actorData[4] = state;
    func_80101FDC(arg0, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablecar/func_80800914_chcablecar.s")
#else
// NONMATCHING: temp register numbers and the float reloc spelling (.rodata+0x40 == R_80800EA0)
void func_80800914_chcablecar(Actor* arg0)
{
    cablecarMemory* mem;
    s32 index;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    index = character_getActiveIndex();
    switch (arg0->actorData[4]) {
    case 3:
        if (mem->unkC > 0.15f) {
            if (!arg0->unk64_19) {
                func_8080070C_chcablecar(arg0, 0.85f);
                *(u8*)((u8*)arg0 + 0x65) |= 0x8;
                _susubgame_entrypoint_8(arg0, (u8*)mem + 0x2C, 0x2E, 0x12010, 0);
                ml_vec3f_assign_value(sp54, -80.0f, -425.0f, 0.0f);
                ml_vec3f_add(sp54, arg0->position);
                func_800F8294(index, sp54);
                ml_vec3f_assign_value(sp48, 0.0f, 270.0f, 0.0f);
                func_800F8444(index, sp48);
            }
        }
        break;
    case 4:
        if (mem->unkC < 0.85f) {
            if (!arg0->unk64_19) {
                func_8080070C_chcablecar(arg0, 0.15f);
                *(u8*)((u8*)arg0 + 0x65) |= 0x8;
                _susubgame_entrypoint_8(arg0, (u8*)mem + 0x2C, 0x2F, 0x12010, 0);
                ml_vec3f_assign_value(sp3C, 60.0f, -425.0f, 0.0f);
                ml_vec3f_add(sp3C, arg0->position);
                func_800F8294(index, sp3C);
                ml_vec3f_assign_value(sp30, 0.0f, 90.0f, 0.0f);
                func_800F8444(index, sp30);
            }
        }
        break;
    }
}
#endif

s32 func_80103D70(Actor*);

void func_80800AF4_chcablecar(Actor* arg0, s32 arg1)
{
    _subaddieDll_entrypoint_4(arg0, 0);
    func_80103D70(arg0);
    func_80101FDC(arg0, arg1);
    if (arg0->unk0->unk28_13) {
        func_80015178(2);
        *(u8*)((u8*)arg0->unk0 + 0x2A) &= ~0x20;
    }
    arg0->actorData[4] = 0;
    arg0->unk64_19 = 0;
}

void func_80800B74_chcablecar(Actor* arg0, s32 arg1, s32 arg2)
{
    if (!flag_getValue(FLAG2_67E_UNK)) {
        func_80101FDC(arg0, 2);
    } else {
        func_80101FDC(arg0, 3);
        _subaddieDll_entrypoint_4(arg0, 1);
    }
}

s32 func_800F6B40(s32);

s32 func_80800BD0_chcablecar(Actor* arg0)
{
    s32 index;

    index = character_getActiveIndex();
    if (!func_800F6438(index) || !arg0->unk0->unk28_12 || !character_isStable(index)) {
        return 0;
    }
    if (!flag_getValue(FLAG2_67F_UNK)) {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10BA, 0xE, NULL, 0x22);
        func_80101FDC(arg0, 7);
        flag_setValueTrue(FLAG2_67F_UNK);
        return 0;
    }
    if (func_80016B30(0, 1) != 1) {
        return 0;
    }
    if (func_800F6B40(index)) {
        return 0;
    }
    if (!func_800F4BB8(index, -1, 0)) {
        return 0;
    }
    if (character_getTransform(index) != 1) {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10B9, 0xF, NULL, 0x22);
        func_80101FDC(arg0, 7);
        return 0;
    }
    return 1;
}

void func_80800D14_chcablecar(Actor* arg0, s32 arg1)
{
    Actor* temp;
    u32 index;

    if (arg0->unk3C == NULL) {
        return;
    }
    index = character_getActiveIndex();
    temp = func_80106790(arg0->unk3C);
    temp->rotation[0] = arg0->rotation[0];
    ml_vec3f_copy(temp->position, arg0->position);
    func_80103014(temp);
    _subaddieDll_entrypoint_4(temp, arg0->unk7C);
    if (func_800F6C88(index) != 0) {
        if (func_800F4F34(index, temp->position, 0.0f, 80.0f) != 0) {
            if (arg1 != 0) {
                func_800F76B0(index, 0xA, temp->unk0);
            }
        }
    }
}

void func_80800DC8_chcablecar(Actor* arg0)
{
    Actor* temp;

    temp = func_801084B0(0x33F, &arg0);
    func_80102FDC(temp, arg0->scale);
    _subaddieDll_entrypoint_4(temp, arg0->unk7C);
    temp->rotation[0] = arg0->rotation[0];
    arg0->unk3C = temp->unk0;
}

void func_80800E30_chcablecar(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, 0xD4);
    _chswitch_entrypoint_9(arg0);
}
