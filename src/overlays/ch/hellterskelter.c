#include "ch/hellterskelter.h"
#include "core2/1E93440.h"
#include "core2/1EB5980.h"
#include "gc/cubesearch.h"
#include "core2/1EC8070.h"
#include "core2/1EE1510.h"
#include "su/baddieaudioquick.h"

extern ActorData D_808007C8_chhellterskelter;
ActorData* chhellterskelter_entrypoint_0()
{
    return &D_808007C8_chhellterskelter;
}
extern ActorData D_80800810_chhellterskelter;
ActorData* chhellterskelter_entrypoint_1()
{
    return &D_80800810_chhellterskelter;
}
extern ActorData D_80800858_chhellterskelter;
ActorData* chhellterskelter_entrypoint_2()
{
    return &D_80800858_chhellterskelter;
}
void func_80800024_chhellterskelter(Actor *arg0)
{
    Prop *sp24;
    Prop *sp20;

    sp24 = _gccubesearch_entrypoint_0(0x154, arg0);
    sp20 = _gccubesearch_entrypoint_0(0x320, arg0);
    ml_vec3s_to_vec3f((f32 *)((u8 *)arg0 + 0x18), sp24);
    ml_vec3s_to_vec3f((f32 *)((u8 *)arg0 + 0x28), sp20);
    if (flag_getValue(FLAG3_A4B_UNK)) {
        arg0->unk64_20 = 0;
        func_80108B04(arg0, 0x210);
    }
}

void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _chshockjump_entrypoint_2(Unk80132ED0*);

void func_808000A8_chhellterskelter(Actor *arg0)
{
    if (arg0->unk64_19) {
        if (!flag_getValue(FLAG3_A4B_UNK)) {
            if (!func_800DA9E4(FLAG2_6A2_UNK, 1)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x10);
            }
            _chshockjump_entrypoint_2(arg0->unk3C);
            arg0->unk3C = NULL;
            arg0->unk64_19 = 0;
        }
    }
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        func_80108B04(arg0, 0x33A);
        arg0->unk58 = rand_fBounded(6.0f, 8.0f);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskelter/func_80800158_chhellterskelter.s")

void func_80800274_chhellterskelter(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG3_A4B_UNK);
}

void func_80800294_chhellterskelter(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 7) {
        event_sendToActorsOfType(0x339, 0xA, 0);
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

void func_808002E8_chhellterskelter(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskelter/func_808002F0_chhellterskelter.s")

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
} ChHellTerskelterUnk;

void *func_80105494(Actor *);
extern s32 D_808008C0_chhellterskelter;

void func_808004D0_chhellterskelter(Actor *arg0)
{
    ChHellTerskelterUnk *p;

    p = func_80105494(arg0);
    if (0.9f < p->unkC) {
        return;
    }
    if (rand_percentChance(0.1f)) {
        func_800BBCB8((f32 *)((u8 *)arg0 + 4), NULL, 1.0f, 1, &D_808008C0_chhellterskelter);
    }
}

extern s32 D_808008F4_chhellterskelter;
extern s32 D_80800924_chhellterskelter;

void func_80800540_chhellterskelter(Actor *arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, (f32 *)((u8 *)arg0 + 4));
    sp24[1] = sp24[1] - 100.0f;
    ml_translateAngleDist(sp24, ((f32 *)((u8 *)arg0 + 0x48))[0] + 180.0f, 50.0f);
    func_800BBCB8((f32 *)((u8 *)arg0 + 4), sp24, 1.0f, 0xA, &D_808008F4_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 4), &D_80800924_chhellterskelter);
}

extern s32 D_80800938_chhellterskelter;
extern s32 D_80800974_chhellterskelter;

void func_808005E0_chhellterskelter(Actor *arg0)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, arg0->position);
    sp24[1] = sp24[1] - 100.0f;
    ml_translateAngleDist(sp24, ((f32 *)((u8 *)arg0 + 0x48))[0] + 180.0f, 50.0f);
    func_800BABB8(0, arg0->position, sp24, 1.0f, &D_80800938_chhellterskelter);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800974_chhellterskelter);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hellterskelter/func_80800680_chhellterskelter.s")
