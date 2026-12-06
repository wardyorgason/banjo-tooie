#include "common.h"

extern ActorData D_80800B1C_chbadbeehive;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} chbadbeehive_local;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
} chbadbeehive_actor;

void* actor_getAdditionalMem(Actor*, u32);
void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
void ml_vec3f_copy(f32*, f32*);
f32 func_8080000C_chbadbeehive(void);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
s32 func_801022E4(Actor*);
s32 func_80101E14(Actor*, f32);
s32 func_80101E4C(Actor*, f32*);
f32 func_80101F24(Actor*);
void func_800C3CE8(s32);
void func_800C301C(s32, s32);
void func_800C3058(s32, s32);
void func_800C31DC(s32, f32);
void func_800C330C(s32, s32);
void func_800C3584(s32, f32, f32);
void func_800C35E8(s32, s32);
void func_800C3BDC(s32);
void func_80102424(Actor*, s32);
s32 _subaddierouteDll_entrypoint_4(Actor*);
s32 func_8010C9B0(f32*, u32);
s32 func_8010C500(Actor*);
s32 _suchase_entrypoint_1(Actor*);
void _chexploder_entrypoint_3(void*, void*, u32);
void _chexploder_entrypoint_15(s32, u32, f32);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void* func_80101080(void);
void func_80101074(void*);
Actor* func_80106790(Unk80132ED0*);
s32 _subaddieDll_entrypoint_3(Actor*);
void _subaddiefade_entrypoint_3(Actor*);
s32 func_80107070(Actor*, s32);
s32 func_801015D0(Actor*);
void func_800DF744(s32, s32);
u8 func_800C2E04(void);
void _subaddierouteDll_entrypoint_1(Actor*);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
void ml_vec3s_to_vec3f(f32*, s16*);
void func_808008F8_chbadbeehive(Actor*, s32);

extern s32 D_80800ABC_chbadbeehive[];
extern s32 D_80800AFC_chbadbeehive[];
extern s32 D_80800B0C_chbadbeehive[];
extern s32 D_80800BE4_chbadbeehive[];

extern f32 D_80800AEC_chbadbeehive[];
extern f32 D_80800B64_chbadbeehive[];
extern f32 D_80800B74_chbadbeehive[];

ActorData* chbadbeehive_entrypoint_0()
{
    return &D_80800B1C_chbadbeehive;
}
extern u8 D_8012762C;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_8080000C_chbadbeehive.s")
#else
// NONMATCHING: only jtbl/.rodata labels vs jtbl_80800A20 and R_80800A5x
f32 func_8080000C_chbadbeehive(void)
{
    switch (D_8012762C) {
        case 0x13:
            return 420.0f;
        case 0x10:
            return 440.0f;
        case 0xF:
            return 460.0f;
        case 0x12:
            return 480.0f;
        case 0x14:
            return 500.0f;
        case 0x15:
            return 550.0f;
        case 0x16:
            return 600.0f;
        case 0x17:
            return 650.0f;
        case 0x18:
            return 700.0f;
        case 0x19:
            return 630.0f;
        case 0x1A:
            return 700.0f;
        case 0x11:
        default:
            return 0.0f;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_808000EC_chbadbeehive.s")
#else
// NONMATCHING: frame 8 bytes too big, one spill at 44(sp) vs 36(sp)
void func_808000EC_chbadbeehive(Actor* arg0)
{
    void* mem;
    chbadbeehive_actor* self;
    f32* pos;

    mem = actor_getAdditionalMem(arg0, 0);
    self = (chbadbeehive_actor*)arg0;
    pos = arg0->position;
    _subaddierouteDll_entrypoint_3(arg0, mem, pos);
    self->unk24 = 0.0f;
    self->unk2C = 0.0f;
    ml_vec3f_copy((f32*)((u8*)mem + 0x10), pos);
    self->unk30 = func_8080000C_chbadbeehive();
}
#endif

void func_80800158_chbadbeehive(Actor* arg0)
{
    s32 flag;

    flag = 0;
    switch (func_801022E4(arg0)) {
        case 0x1C7:
            if (func_80101E14(arg0, 0.48f) || func_80101E14(arg0, 0.98f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AEC_chbadbeehive);
            }
            if (func_80101E4C(arg0, D_80800B74_chbadbeehive)) {
                flag = 1;
            }
            break;
        case 0x54:
            if (func_80101E4C(arg0, D_80800B64_chbadbeehive)) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        func_800C3CE8(arg0->unk5F);
        func_800C301C(arg0->unk5F, 0x447);
        func_800C3058(arg0->unk5F, 0x2EE0);
        func_800C31DC(arg0->unk5F, func_80101F24(arg0) + 0.5f);
        func_800C35E8(arg0->unk5F, (s32)arg0->position);
        func_800C3584(arg0->unk5F, 300.0f, 1500.0f);
        func_800C330C(arg0->unk5F, 3);
        func_800C3BDC(arg0->unk5F);
    }
}

typedef struct {
    s32 x, y, z;
} BeehiveV3;
extern s32 D_80800B90_chbadbeehive[];
extern BeehiveV3 D_80800BD8_chbadbeehive;
f32 func_800F3780(f32, s32*, s32);
void func_801026CC(Actor*, BeehiveV3, f32);
void func_8010D254(f32*);
f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
void func_8010C3A8(Actor*, u32, f32);
f32 func_80102D78(Actor*, f32*);
void _subaddierouteDll_entrypoint_7(Actor*, void*, f32, f32, f32, s32);
void _subaddierouteDll_entrypoint_5(Actor*, void*, s32, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
int rand_percentChance(f32);
int position_isWithinRangeOf(f32*, f32, f32*);
void func_8010C908(Actor*, f32*);
f32 time_getDelta(void);
s32 timer_reachedZero(f32*);
void func_80102BF8(Actor*, f32, f32, f32);
s32 func_80800990_chbadbeehive(Actor* arg0);
void func_80800158_chbadbeehive(Actor* arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_80800298_chbadbeehive.s")
#else
// NONMATCHING: frame 72 vs 64, (x&4) tested with andi/bnez vs sll/bltz, state kept in v1 vs a0, tail merge/branch shape; .rodata vs R_ labels
void func_80800298_chbadbeehive(Actor* arg0)
{
    u8* mem;
    f32 fval;
    f32 joy;
    f32* pos18;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    fval = func_800F3780(func_80101F24(arg0), D_80800B90_chbadbeehive, 9);
    if (*(u32*)((u8*)arg0 + 0x78) & 4) {
        return;
    }
    timer_reachedZero(&arg0->unk58);
    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
        case 1:
            if (arg0->unk64_29) {
                if (0.1f < _subaddiejoy_entrypoint_9(arg0, NULL, 0)) {
                    func_808008F8_chbadbeehive(arg0, 2);
                }
            } else {
                if (func_80800990_chbadbeehive(arg0)) {
                    func_808008F8_chbadbeehive(arg0, 2);
                }
            }
            state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            break;
        case 2:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, ((chbadbeehive_actor*)arg0)->unk24);
            pos18 = (f32*)((u8*)arg0 + 0x18);
            func_8010D254(pos18);
            if (arg0->unk64_29) {
                joy = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                ((chbadbeehive_actor*)arg0)->unk24 = ((chbadbeehive_actor*)arg0)->unk2C;
                func_80102BF8(arg0, 0.2f, 8.0f, 500.0f);
                func_8010C3A8(arg0, 0x205015, joy * fval);
                if (_subaddiejoy_entrypoint_9(arg0, NULL, 0) == 0.0f) {
                    func_808008F8_chbadbeehive(arg0, 1);
                }
                state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            } else {
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    arg0->unk54 = func_80102D78(arg0, pos18);
                    _subaddierouteDll_entrypoint_7(arg0, mem, *(f32*)((u8*)arg0 + 0x48), arg0->unk54, 200.0f, 0x5800);
                    *(s32*)(mem + 0xC) = *(u16*)(mem + 6);
                }
                _subaddierouteDll_entrypoint_5(arg0, mem, *(s32*)(mem + 0xC), 0.15f, 8.0f, 200.0f);
                ((chbadbeehive_actor*)arg0)->unk24 =
                    func_800F15F8(((chbadbeehive_actor*)arg0)->unk24, ((chbadbeehive_actor*)arg0)->unk2C,
                                  time_getDelta() * 400.0f);
                func_8010C3A8(arg0, 0x305115, fval);
                if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)) {
                    if (!func_8010C9B0(arg0->position, 0x3E8) || !func_8010C500(arg0)) {
                        func_808008F8_chbadbeehive(arg0, 3);
                    }
                }
                state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            }
            break;
        case 3:
            func_801026CC(arg0, D_80800BD8_chbadbeehive, ((chbadbeehive_actor*)arg0)->unk24);
            if (func_80800990_chbadbeehive(arg0)) {
                func_808008F8_chbadbeehive(arg0, 2);
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_80102D78(arg0, (f32*)((u8*)arg0 + 0x18));
                _subaddierouteDll_entrypoint_7(arg0, mem, *(f32*)((u8*)arg0 + 0x48), arg0->unk54, 200.0f, 0x5800);
                *(s32*)(mem + 0xC) = *(u16*)(mem + 6);
            }
            _subaddierouteDll_entrypoint_5(arg0, mem, *(s32*)(mem + 0xC), 0.15f, 8.0f, 200.0f);
            ((chbadbeehive_actor*)arg0)->unk24 =
                func_800F15F8(((chbadbeehive_actor*)arg0)->unk24, ((chbadbeehive_actor*)arg0)->unk2C,
                              time_getDelta() * 400.0f);
            func_8010C3A8(arg0, 0x305115, fval);
            if (_subaddierouteDll_entrypoint_4(arg0) && rand_percentChance(0.2f)) {
                if (position_isWithinRangeOf(arg0->position, 100.0f, (f32*)(mem + 0x10))) {
                    func_808008F8_chbadbeehive(arg0, 1);
                }
            }
            state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            break;
    }
    if (state < 4) {
        func_8010C908(arg0, arg0->position);
    }
    func_80800158_chbadbeehive(arg0);
}
#endif

s32 func_8080070C_chbadbeehive(Actor* arg0, s32 arg1, s32* arg2)
{
    f32 sp34[3];
    Actor* actor;

    switch (arg1) {
        case 0x95:
            arg0->unk5F = func_800C2E04();
            _subaddierouteDll_entrypoint_1(arg0);
            break;
        case 0x40:
            ml_vec3s_to_vec3f(sp34, (s16*)((u8*)*(s32**)arg2 + 4));
            sp34[1] = arg0->position[1];
            _chexploder_entrypoint_3(arg0, sp34, 0x20);
            break;
        case 0x90:
            actor = func_80106790(func_80101080());
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AFC_chbadbeehive);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800B0C_chbadbeehive);
            func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80800BE4_chbadbeehive);
            if (!func_80107070(arg0, 3)) {
                actor_mark_delete(arg0);
            }
            _chexploder_entrypoint_15((s32)actor, 2, 1.0f);
            _chexploder_entrypoint_9(actor, 3, 2);
            break;
        case 1:
            func_808008F8_chbadbeehive(arg0, 2);
            break;
        case 2:
            if (!_subaddieDll_entrypoint_3(arg0)) {
                if (!func_80107070(arg0, 1)) {
                    _subaddiefade_entrypoint_3(arg0);
                }
            } else {
                func_808008F8_chbadbeehive(arg0, 3);
            }
            break;
        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, 2);
            break;
        case 0x38:
            func_80101074(D_80800ABC_chbadbeehive);
            return 4;
        default:
            return 0;
    }
    return 1;
}

void func_808008F0_chbadbeehive(s32 arg0) 
{
}
void func_808008F8_chbadbeehive(Actor* arg0, s32 arg1)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            break;
        case 2:
            ((chbadbeehive_actor*)arg0)->unk2C = ((chbadbeehive_actor*)arg0)->unk30;
            break;
        case 3:
            ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)mem + 0x10));
            ((chbadbeehive_actor*)arg0)->unk2C = ((chbadbeehive_actor*)arg0)->unk2C * 0.5f;
            break;
    }
}

s32 func_80800990_chbadbeehive(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    if (_subaddierouteDll_entrypoint_4(arg0) &&
        func_8010C9B0(arg0->position, 0x3E8) &&
        _suchase_entrypoint_1(arg0) &&
        func_8010C500(arg0)) {
        return 1;
    }
    return 0;
}
