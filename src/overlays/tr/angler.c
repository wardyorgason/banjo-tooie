#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    u8 unk10;
    u8 unk11;
    u8 pad12[2];
    u8 *unk14;
    u8 *unk18;
} TrAnglerSpawn;

extern TrAnglerSpawn *func_8010E810(void);
extern s8 func_800DF8D4(s32);
extern void func_800C87B8(void *);
extern s32 func_800DF8B4(s32);
extern s32 func_800DF8CC(s32);
extern s32 func_800DF8BC(s32);
extern void func_8010EBE4(s32, s32, s32);
void func_80800000_trangler(s32, s32, s32, s32);
extern u8 *func_8010E924(s32, f32 *, f32, f32);
extern f32 func_800DF8C4(s32);
extern void func_800DF900(s32);
extern void func_800B237C(s32, f32 *, f32 *);
extern void func_80019224(f32 *, f32 *);
extern s32 func_800C8760(s32, s32);
extern s32 func_800C878C(s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/tr/angler/func_80800000_trangler.s")
#else
// NONMATCHING: unk14 and the abs*40 product swap $t6/$t7 (same addu)
void func_80800000_trangler(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    TrAnglerSpawn *spawn;
    f32 sp48[3];
    f32 sp44;
    f32 scale;
    s32 a;
    s32 pad1;
    s32 pad2;

    spawn = func_8010E810();
    spawn->unk18 = spawn->unk14 + ((arg1 < 0) ? -arg1 : arg1) * 40;
    func_800B237C(func_800DF8B4(arg0), sp48, &sp44);
    scale = func_800DF8C4(arg0);
    func_80019224(sp48, sp48);
    sp44 = sp44 * scale;
    func_800DF900(arg0);
    if (arg2 != 0) {
        *(f32 *)(func_8010E924(arg2, sp48, sp44, scale) + 0x24) = -1.0f;
    }
    for (a = func_800C8760(0, 1); a != 0; a = func_800C878C(a, 0, 1)) {
        func_8010E924(a, sp48, sp44, scale);
    }
    spawn->unk11 = (spawn->unk14 - (u8 *)spawn - 0x1C) / 0x28;
    mlMtxPop();
}
#endif

void trangler_entrypoint_0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    TrAnglerSpawn *spawn;

    spawn = func_8010E810();
    spawn->unk0 = arg0;
    spawn->unk10 = func_800DF8D4(arg0);
    spawn->unk14 = (u8 *)spawn + 0x1C;
    func_80800000_trangler(arg0, (arg1 >> 16) & 0xFFFF, arg1 & 0xFFFF, arg3);
    func_800C87B8((u8 *)spawn + 4);
    func_8010EBE4(func_800DF8B4(arg0), func_800DF8CC(arg0), func_800DF8BC(arg0));
}
