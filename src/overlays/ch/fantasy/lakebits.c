#include "common.h"

void func_80800344_chfantasylakebits(Actor *, s32);
void func_80800300_chfantasylakebits(Actor *, s16);

s32 func_800BEA88(s32);
s32 _idworld_entrypoint_4(s32, s32);
void _idwibble_entrypoint_5(s32, s16);
s32 flag_getValue(s32);
void func_800FFA88(Unk80132ED0 *);
Actor *func_80106790(Unk80132ED0 *);
s32 func_801015D0(Actor *);
void func_800E3980(f32 *);
f32 func_800F1DF4(f32[3], f32[3]);
void func_800DF500(f32, f32, f32);
void _capod_entrypoint_14(void);
void _glcutDll_entrypoint_6(u32, u32);
s32 func_8008FCC8(Unk80132ED0 *);
s32 _fxairbub_entrypoint_1(f32[3], f32, f32, f32);
void func_800BA930(void *, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);
void func_800C4AF0(f32 *, void *);
s32 event_sendToActorsOfType(s32, s32, s32);
void _chskeletonexplode_entrypoint_7(Actor *, f32 *);
void _chskeletonexplode_entrypoint_3(Actor *, s32, s32);
void _chskeletonexplode_entrypoint_4(Actor *, s32);
void flag_setValueTrue(s32);
void *func_80101080(void);
int func_800DB9B0(void);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
s32 timer_reachedValueInc(f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_entrypoint_0(Actor *, f32);
s32 timer_reachedZero_dupe(f32 *);
void func_800EFE50(f32 *, f32 *, f32 *, f32);
u32 character_getActiveIndex(void);
void func_800F8418(s32, f32 *);

extern f32 D_808009B8_chfantasylakebits[];
extern u32 D_80800920_chfantasylakebits[];
extern f32 D_80800934_chfantasylakebits[];
extern u32 D_80800940_chfantasylakebits[];
extern u32 D_80800980_chfantasylakebits[];
extern f32 D_808009C4_chfantasylakebits[];
extern f32 D_808009D0_chfantasylakebits[];
extern u32 D_80800928_chfantasylakebits[];
extern u32 D_808009DC_chfantasylakebits[];
extern u32 D_80800A78_chfantasylakebits[];
extern u32 D_80800AB4_chfantasylakebits[];
extern u32 D_80800ADC_chfantasylakebits[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/lakebits/chfantasylakebits_entrypoint_0.s")
#else
// NONMATCHING: same instructions and registers; sh/bnez/addiu a1 schedule order differs
void chfantasylakebits_entrypoint_0(Actor *arg0, u8 *arg1, u8 *arg2, s32 arg3, Unk80132ED0 *arg4)
{
    Unk80132ED0 *tmp;
    u8 *end;

    tmp = func_80106790(arg4);
    end = arg2 + arg3 * 16;
    while (arg2 < end) {
        arg2[0xC] = 0xFF;
        arg2[0xD] = 0xFF;
        arg2[0xE] = 0;
        *(s16 *)(arg2 + 2) = *(s16 *)(arg1 + 2) + *(s32 *)((u8 *)tmp + 0x24);
        arg2 += 16;
        arg1 += 16;
    }
}
#endif

void func_8080007C_chfantasylakebits(Actor *arg0)
{
    s16 temp;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 2:
        if (func_800DB9B0() == 0) {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x23, 0x30);
        }
        timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 12.0f);
        func_80800300_chfantasylakebits(arg0, (s16)ml_map_f(*(f32*)((u8*)arg0 + 0x58), 0.0f, 12.0f, 0, -3200.0f));
        _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
        break;
    case 3:
        if (*(f32*)((u8*)arg0 + 0x58) < 6.0f) {
            func_800BBCB8(D_80800934_chfantasylakebits, D_80800934_chfantasylakebits, 1.0f, 2, D_80800940_chfantasylakebits);
        }
        timer_reachedValueInc((f32*)((u8*)arg0 + 0x58), 12.0f);
        temp = ml_map_f(*(f32*)((u8*)arg0 + 0x58), 0.0f, 12.0f, 0.0f, -3200.0f);
        _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
        func_80800300_chfantasylakebits(arg0, temp);
        break;
    case 4:
        func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 2, D_80800980_chfantasylakebits);
        timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x34));
        func_800EFE50((f32*)((u8*)arg0 + 4), D_808009C4_chfantasylakebits, D_808009D0_chfantasylakebits,
                      ml_map_f(*(f32*)((u8*)arg0 + 0x34), 5.0f, 0.0f, 0.0f, 1.0f));
        *(f32*)((u8*)arg0 + 0x54) = ml_map_f(*(f32*)((u8*)arg0 + 0x34), 5.0f, 0.0f, 1.0f, 2.0f);
        _subaddieaudioloop_entrypoint_4(arg0, D_80800934_chfantasylakebits, 1, D_80800928_chfantasylakebits);
        _subaddieaudioloop_entrypoint_0(arg0, 1.0f);
        if (*(f32*)((u8*)arg0 + 0x34) > 2.0f) {
            func_800BBCB8(D_808009B8_chfantasylakebits, NULL, 1.0f, 1, D_808009DC_chfantasylakebits);
        }
        func_800F8418(character_getActiveIndex(), (f32*)((u8*)arg0 + 0x28));
        break;
    }
}

void func_80800300_chfantasylakebits(Actor *arg0, s16 arg1)
{
    s32 temp;

    temp = _idworld_entrypoint_4(func_800BEA88(1), 1);
    if (temp != 0) {
        _idwibble_entrypoint_5(temp, arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/lakebits/func_80800344_chfantasylakebits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/lakebits/func_80800570_chfantasylakebits.s")
#else
// NONMATCHING: same instructions and registers; local f32[3] is at sp+0x20 instead of sp+0x24
s32 func_80800570_chfantasylakebits(Actor *arg0, u32 arg1, s32 arg2)
{
    u32 state;
    f32 sp24[3];

    switch (arg1) {
    case 0xB:
        if (arg2 == 0x23) {
            _capod_entrypoint_14();
            func_80800344_chfantasylakebits(arg0, 5);
            _glcutDll_entrypoint_6(0x112, 0x36);
            return 4;
        }
        return 3;
    case 0xC:
        state = ((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10;
        if (state == 2) {
            func_80800344_chfantasylakebits(arg0, 3);
        } else if (state == 3) {
            func_80800344_chfantasylakebits(arg0, 4);
        }
        return 3;
    case 0x36:
        func_80800344_chfantasylakebits(arg0, 2);
        return 1;
    case 0x1F:
        if (*(u16 *)((u8 *)arg0 + 0x64) & 1) {
            func_801015D0(arg0);
            func_800E3980(sp24);
            arg0->rotation[1] = func_800F1DF4(arg0->position, sp24);
            func_800DF500(arg0->unk54, 4.0f, arg0->unk54);
        }
        return 1;
    case 0x95:
        if (flag_getValue(0x327) != 0) {
            func_80800344_chfantasylakebits(arg0, 5);
        } else {
            func_80800344_chfantasylakebits(arg0, 1);
        }
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80800A30_chfantasylakebits;
ActorData* chfantasylakebits_entrypoint_1()
{
    return &D_80800A30_chfantasylakebits;
}
void func_808006F4_chfantasylakebits(Actor *arg0)
{
    if (flag_getValue(0x327) != 0 || flag_getValue(0x9FC) != 0) {
        func_800FFA88(arg0->unk0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/lakebits/func_8080073C_chfantasylakebits.s")

extern ActorData D_80800AF0_chfantasylakebits;
ActorData* chfantasylakebits_entrypoint_2()
{
    return &D_80800AF0_chfantasylakebits;
}
