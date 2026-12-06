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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nutsnbolts/func_80800080_chnutsnbolts.s")
#else
// NONMATCHING: jump table and float constants in .rodata not own labels; call-arg scheduling for _subaddierouteDll_entrypoint_7 and mem reload registers
extern s32 func_8010B990(Actor*, s32);
extern f32 rand_fBounded(f32, f32);
extern void func_8010D254(f32*);
extern s32 func_801072A8(Actor*);
extern s32 func_801072E4(Actor*);
extern void func_8010D690(Actor*);
extern s32 timer_reachedZero_dupe(f32*);
extern s32 timer_reachedZero(f32*);
extern s32 func_800BFA1C(f32*);
extern void actor_mark_delete(Actor*);
extern void func_8010AA54(f32*);
extern void func_800EFDE8(f32*, f32*, f32*);
extern f32 ml_vec2f_magnitude(f32*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, u32*);
extern s32 func_80800A88_chnutsnbolts(Actor*, s32, s32);
extern void func_80800B80_chnutsnbolts(Actor*);
extern void func_80800BD4_chnutsnbolts(Actor*);
extern void func_80800C04_chnutsnbolts(Actor*);
extern s32 func_80101DDC(Actor*);
extern f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
extern void func_80102BF8(Actor*, f32, f32, f32);
extern f32 func_80101F24(Actor*);
extern f32 func_800F3780(f32, u32*, s32);
extern void func_8010C3A8(Actor*, u32, f32);
extern s32 _subaddierouteDll_entrypoint_4(Actor*);
extern f32 func_80102D78(Actor*, f32*);
extern void _subaddierouteDll_entrypoint_5(Actor*, void*, s32, f32, f32, f32);
extern void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 time_getDelta(void);
extern s32 rand_percentChance(f32);
extern s32 func_8010C9B0(f32*, u32);
extern s32 func_8010C500(Actor*);
extern s32 func_800F6478(s32);
extern u32 character_getActiveIndex(void);
extern void _subaddiefx_entrypoint_0(Actor*, s32, void*);
extern void _subaddiefx_entrypoint_1(Actor*, void*);
extern u32 D_80800F00_chnutsnbolts[];
extern u32 D_80800F14_chnutsnbolts[];

#define NB_F(o) (*(f32*)((u8*)arg0 + (o)))

void func_80800080_chnutsnbolts(Actor* arg0)
{
    u8* mem;
    s32 timerDone;
    s32 r;
    f32 sp40[3];
    f32 sp3C;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk7A_2) {
        return;
    }
    func_8010D254((f32*)arg0->actorData);
    if (func_801072A8(arg0) == 0 || func_801072E4(arg0) != 0) {
        func_8010D690(arg0);
    }
    timerDone = timer_reachedZero_dupe(&arg0->unk58);
    switch (arg0->unk70_10) {
    case 1:
        NB_F(0x2C) = NB_F(0x2C) - time_getDelta() * 1000.0f;
        r = func_8010B990(arg0, 0x400027);
        if (func_800BFA1C(arg0->position) == 0) {
            actor_mark_delete(arg0);
            return;
        }
        if (r & 0x20) {
            func_8010AA54(sp40);
            func_800EFDE8(&NB_F(0x28), &NB_F(0x28), sp40);
            NB_F(0x28) = NB_F(0x28) * 0.8f;
            NB_F(0x2C) = NB_F(0x2C) * 0.4f;
            NB_F(0x30) = NB_F(0x30) * 0.8f;
            if (ml_vec2f_magnitude(&NB_F(0x28)) < 50.0f) {
                func_8010B990(arg0, 0x1000);
                func_8080092C_chnutsnbolts(arg0, 3);
                return;
            }
            if (timerDone != 0) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F00_chnutsnbolts);
                arg0->unk58 = 0.6f;
            }
        }
        break;
    case 2:
        func_80800A88_chnutsnbolts(arg0, 0, 3);
        break;
    case 3:
        func_80800B80_chnutsnbolts(arg0);
        if (func_80101DDC(arg0) != 0) {
            func_8080092C_chnutsnbolts(arg0, 4);
        }
        break;
    case 4:
        if (arg0->unk64_29) {
            sp3C = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            NB_F(0x24) = *(f32*)(mem + 0x1C);
            func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
            func_8010C3A8(arg0, 0x205025, func_800F3780(func_80101F24(arg0), D_80800F14_chnutsnbolts, 3) * sp3C);
        } else {
            if (mem[0x16] == 0) {
                if (_subaddierouteDll_entrypoint_4(arg0) != 0) {
                    _subaddierouteDll_entrypoint_7(arg0, mem + 8, NB_F(0x48), arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData), 200.0f, 0x5800);
                    *(u16*)(mem + 0x14) = *(u16*)(mem + 0xE);
                }
                _subaddierouteDll_entrypoint_5(arg0, mem + 8, *(s16*)(mem + 0x14), 0.15f, 8.0f, 200.0f);
            } else {
                arg0->unk54 = func_80102D78(arg0, (f32*)arg0->actorData);
                func_80102BF8(arg0, 0.15f, 8.0f, 200.0f);
            }
            NB_F(0x24) = func_800F15F8(NB_F(0x24), *(f32*)(mem + 0x1C), time_getDelta() * 400.0f);
            func_8010C3A8(arg0, 0x305425, func_800F3780(func_80101F24(arg0), D_80800F14_chnutsnbolts, 3));
            if (mem[0x16] == 0) {
                if (_subaddierouteDll_entrypoint_4(arg0) != 0 && rand_percentChance(0.2f) != 0) {
                    if (func_8010C9B0(arg0->position, 0x5DC) == 0 || func_8010C500(arg0) == 0) {
                        func_8080092C_chnutsnbolts(arg0, 6);
                    }
                }
            } else {
                if (func_800F6478(character_getActiveIndex()) == 0) {
                    func_8080092C_chnutsnbolts(arg0, 5);
                }
            }
        }
        func_80800BD4_chnutsnbolts(arg0);
        break;
    case 5:
        func_80800BD4_chnutsnbolts(arg0);
        if (func_800F6478(character_getActiveIndex()) != 0) {
            if (func_80800A88_chnutsnbolts(arg0, 1, 4) == 0) {
                func_8080092C_chnutsnbolts(arg0, 6);
            }
        }
        break;
    case 6:
        func_80800C04_chnutsnbolts(arg0);
        if (func_80101DDC(arg0) != 0) {
            func_8080092C_chnutsnbolts(arg0, 2);
            arg0->unk58 = rand_fBounded(1.5f, 2.0f);
        }
        break;
    case 7:
        if (mem[0x16] == 0) {
            _subaddiefx_entrypoint_0(arg0, 4, mem);
        }
        if (timer_reachedZero((f32*)(mem + 0x18)) != 0) {
            _subaddiefx_entrypoint_1(arg0, mem);
            if (func_80800A88_chnutsnbolts(arg0, 1, 4) == 0) {
                func_8080092C_chnutsnbolts(arg0, 6);
            }
        }
        break;
    case 8:
        if (mem[0x16] == 0) {
            _subaddiefx_entrypoint_0(arg0, 4, mem);
        }
        break;
    }
}
#undef NB_F
#endif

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
