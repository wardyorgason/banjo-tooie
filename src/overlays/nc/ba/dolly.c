#include "common.h"
#include "ba/playerstate.h"

s32 ncbadolly_entrypoint_0() 
{
    return 0x2C;
}

typedef struct {
    u8 pad0[0xC];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    u8 unk20;
    u8 unk21;
    u8 pad22[0x2];
    f32 unk24;
    f32 unk28;
} DollyData;

#define DOLLY(p) ((DollyData*)(p)->bee)

void func_801124D0(PlayerState*, s32);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_29(s32, s32*);
void _cadbfunc_entrypoint_4(f32*);
void _cadbfunc_entrypoint_0(DollyData*);
void _cadbfunc_entrypoint_6(f32*, f32*);
void _cadbfunc_entrypoint_8(f32*, f32*);
void func_80111B8C(PlayerState*, f32, f32);
void _cadbfunc_entrypoint_18(f32*);
void _cadbfunc_entrypoint_20(f32*);
void func_80112570(PlayerState*, f32*, f32);

void ncbadolly_entrypoint_1(PlayerState* arg0) {
    DOLLY(arg0)->unk21 = 1;
    func_801124D0(arg0, 1);
}

void ncbadolly_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/dolly/ncbadolly_entrypoint_3.s")

void ncbadolly_entrypoint_4(PlayerState* arg0, s32 arg1) {
    f32 sp2C;
    f32 sp28;
    s32 sp24;

    func_800A5800(arg1);
    _cadbfunc_entrypoint_29(1, &sp24);
    DOLLY(arg0)->unk20 = sp24;
    _cadbfunc_entrypoint_4(DOLLY(arg0)->unkC);
    _cadbfunc_entrypoint_0(DOLLY(arg0));
    _cadbfunc_entrypoint_6(&sp2C, &sp28);
    func_80111B8C(arg0, sp2C, sp28);
    _cadbfunc_entrypoint_8(&sp2C, &sp28);
    DOLLY(arg0)->unk24 = sp2C;
    DOLLY(arg0)->unk28 = sp28;
    _cadbfunc_entrypoint_18(&DOLLY(arg0)->unk1C);
    _cadbfunc_entrypoint_20(&DOLLY(arg0)->unk18);
    DOLLY(arg0)->unk21 = 0;
    func_80112570(arg0, DOLLY(arg0)->unkC, 150.0f);
}
