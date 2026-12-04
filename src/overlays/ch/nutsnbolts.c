#include "common.h"

extern ActorData D_80800E28_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_0()
{
    return &D_80800E28_chnutsnbolts;
}
extern ActorData D_80800E70_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_1()
{
    return &D_80800E70_chnutsnbolts;
}
extern ActorData D_80800EB8_chnutsnbolts;
ActorData* chnutsnbolts_entrypoint_2()
{
    return &D_80800EB8_chnutsnbolts;
}
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
void func_8080092C_chnutsnbolts(Actor*, s32);

void func_80800024_chnutsnbolts(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, (u8*)mem + 8, arg0->position);
    func_8080092C_chnutsnbolts(arg0, 2);
    *(f32*)((u8*)mem + 0x1C) = 0.0f;
    *(f32*)&arg0->actorData[3] = 0.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_80800080_chnutsnbolts.s")

extern s32 _subaddieDll_entrypoint_3(Actor*);
extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern s32 func_80107070(Actor*, s32);
extern void _subaddiefade_entrypoint_3(Actor*);
extern void func_80101038(f32*);
extern void func_80101074(void*);
extern void func_80103DFC(Actor*, f32*);
extern s32 func_8010A430(Actor*);
extern Actor* _subaddiefind_entrypoint_2(s32, s32*);
extern Actor* _subaddiefind_entrypoint_3(s32, s32*);
extern void _subaddierouteDll_entrypoint_1(Actor*);
extern void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern s32 _chbaddiesetup_entrypoint_10[];
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_set_length(f32*, f32);
extern f32 rand_fBounded(f32, f32);
extern s32 actor_disableCollision(Actor*);
extern void func_80102424(Actor*, s32);
extern s32 D_80800E04_chnutsnbolts[];
extern s32 D_80800E10_chnutsnbolts[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_808005D0_chnutsnbolts.s")
#else
// NONMATCHING: stack frame 112 vs 104 / local slot order, slti vs sltiu on state compare, delay-slot/likely-branch fill; same operations
s32 func_808005D0_chnutsnbolts(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    s32 found;
    s32 tmp;
    f32 vec[3];
    f32 diff[3];
    Actor* a;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x3E:
        if (arg0->unk64_29) {
            return 1;
        }
        if (arg0->unk70_10 == 4) {
            func_8080092C_chnutsnbolts(arg0, 5);
        }
        return 1;
    case 0x3F:
        if (arg0->unk7A_2) {
            return 0;
        }
        if (arg0->unk70_10 != 7) {
            func_8080092C_chnutsnbolts(arg0, 7);
        }
        return 1;
    case 0x40:
        func_80103DFC(arg0, vec);
        if (mem[0x16] == 0) {
            if (func_8010A430(arg0) != 0) {
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, *(s32*)&vec[0], *(s32*)&vec[1], *(s32*)&vec[2], *(s32*)&arg0->rotation[1]);
            }
        } else {
            found = 1;
            for (i = 0x43E; i < 0x441; i++) {
                a = _subaddiefind_entrypoint_2(i, &tmp);
                while (a != NULL) {
                    if (a != arg0 && a->unk70_10 < 8) {
                        found = 0;
                        goto done;
                    }
                    a = _subaddiefind_entrypoint_3(i, &tmp);
                }
            }
done:
            if (found != 0) {
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 3, *(s32*)&vec[0], *(s32*)&vec[1], *(s32*)&vec[2], *(s32*)&arg0->rotation[1]);
            }
        }
        func_8080092C_chnutsnbolts(arg0, 8);
        return 1;
    case 2:
        if (_subaddieDll_entrypoint_3(arg0) == 0 && func_80107070(arg0, 1) == 0) {
            func_8080092C_chnutsnbolts(arg0, 0xA);
            _subaddiefade_entrypoint_3(arg0);
            arg0->unk70_16 = 0;
            arg0->unk64_31 = arg0->unk70_16;
            arg0->unk64_24 = arg0->unk70_16;
        }
        return 1;
    case 0x8E:
        func_80101038(diff);
        ml_getdiff_vec3f((f32*)((u8*)arg0 + 0x28), diff, arg0->position);
        ml_vec3f_set_length((f32*)((u8*)arg0 + 0x28), rand_fBounded(1800.0f, 2000.0f));
        func_8080092C_chnutsnbolts(arg0, 1);
        _subaddieDll_entrypoint_4(arg0, 1);
        mem[0x16] = 1;
        arg0->unk58 = 0.0f;
        return 1;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        return 1;
    case 0x38:
        if (arg0->unk6C_9 == 0x440) {
            func_80101074(D_80800E10_chnutsnbolts);
            return 2;
        }
        func_80101074(D_80800E04_chnutsnbolts);
        return 1;
    }
    return 0;
}
#endif

extern void _subaddiefx_entrypoint_1(Actor*, void*);

void func_808008FC_chnutsnbolts(Actor* arg0)
{
    _subaddiefx_entrypoint_1(arg0, actor_getAdditionalMem(arg0, 0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_8080092C_chnutsnbolts.s")
#else
// NONMATCHING: jump table in .rodata not own label; case 8 load/store scheduling of the 0x64 bitfield differs
void func_8080092C_chnutsnbolts(Actor* arg0, s32 arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 1:
        arg0->unk64_24 = 0;
        break;
    case 2:
        arg0->unk64_24 = 1;
        break;
    case 4:
        *(f32*)(mem + 0x1C) = rand_fBounded(700.0f, 800.0f);
        *(f32*)((u8*)arg0 + 0x24) = 0.0f;
        break;
    case 3:
    case 5:
    case 6:
        break;
    case 7:
        *(f32*)(mem + 0x18) = rand_fBounded(3.0f, 4.0f);
        break;
    case 8:
        arg0->unk70_4 = 0;
        arg0->unk70_25 = arg0->unk70_4;
        arg0->unk70_16 = 0;
        arg0->unk64_31 = arg0->unk70_16;
        arg0->unk64_24 = arg0->unk70_16;
        if (func_80107070(arg0, 2) == 0) {
            actor_disableCollision(arg0);
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    }
}
#endif

extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern s32 rand_percentChance(f32);
extern s32 func_8010C9B0(f32*, u32);
extern s32 func_8010C500(Actor*);

s32 func_80800A88_chnutsnbolts(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_29) {
        func_8080092C_chnutsnbolts(arg0, arg2);
        return 1;
    }
    if (0.0f < arg0->unk58) {
        return 0;
    }
    if (mem[0x16] != 0) {
        func_8080092C_chnutsnbolts(arg0, arg2);
        return 1;
    }
    if (arg1 != 0 || (_subaddierouteDll_entrypoint_4(arg0) != 0 && rand_percentChance(0.2f) != 0)) {
        if (func_8010C9B0(arg0->position, 0x5DC) != 0 && func_8010C500(arg0) != 0) {
            func_8080092C_chnutsnbolts(arg0, arg2);
            return 1;
        }
    }
    return 0;
}

extern u32 D_80800CC0_chnutsnbolts[];
extern u32 D_80800F2C_chnutsnbolts[];
extern u32 D_80800F3C_chnutsnbolts[];
extern u32 D_80800F48_chnutsnbolts[];
extern u32 D_80800F58_chnutsnbolts[];

extern void _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);

void func_80800B80_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F3C_chnutsnbolts);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F2C_chnutsnbolts, 0.2f);
}

void func_80800BD4_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800CC0_chnutsnbolts, 0.65f);
}

void func_80800C04_chnutsnbolts(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800F48_chnutsnbolts, 0.7f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800CC0_chnutsnbolts, D_80800F58_chnutsnbolts);
}
