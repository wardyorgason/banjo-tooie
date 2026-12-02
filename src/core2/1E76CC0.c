#include "core2/1E76CC0.h"
#include "core2/1E9A960.h"
#include "core2/1E75920.h"

struct ba_unknown_104_s {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x18];
    u8 unk1C;
};

void func_8009DCCC(PlayerState *, s32, s32, f32, s32);

s32 func_8009D3D0() 
{
    return 0x20;
}

void func_8009D3D8(s32 arg0)
{
    func_8009E674(arg0,0x2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D3F8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D454.s")

void func_8009D4A8(PlayerState *self, void *arg1) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_800C4AF0(sp1C, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D4D8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D5E0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D658.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D7A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D820.s")

void func_8009D874(PlayerState *self) {
    func_8009DE38(self, 0x442E, 1.117f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D89C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D940.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009D9D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DA40.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DAAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DB04.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DBB0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DBF0.s")

void func_8009DC98(PlayerState *self, s32 arg1, f32 arg2, f32 arg3) {
    func_8009DBB0(self, arg1, arg2, arg3, 0x55F0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DCCC.s")

u8 func_8009DDD0(PlayerState *self) {
    return self->unk104->unk2;
}

void func_8009DDDC(PlayerState *self) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_800C35E8(self->unk104->unk3, (s32)sp1C);
}

s32 func_8009DE14(PlayerState *self) {
    return func_800C3D78(self->unk104->unk2);
}

void func_8009DE38(PlayerState *self, s32 arg1, f32 arg2) {
    func_8009DCCC(self, self->unk104->unk2, arg1, arg2, 0x55F0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DE74.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DEC0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DF18.s")

void func_8009DF58(PlayerState *self, s32 arg1, f32 arg2) {
    func_8009DCCC(self, self->unk104->unk3, arg1, arg2, 0x55F0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DF94.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E76CC0/func_8009DFD4.s")

void func_8009E02C(PlayerState *self) {
    func_8009DF18(self, 0x417, 0.8f, 0x7FFF);
}

void func_8009E058(PlayerState *self) {
    func_8009DF18(self, 0x417, 0.8f, 0x4650);
}

void func_8009E084(PlayerState *self) {
    func_8009DF18(self, 0x417, 1.0f, 0x36B0);
}

void func_8009E0AC(PlayerState *self, s32 arg1) {
    self->unk104->unk1C = arg1;
}

void func_8009E0B8(PlayerState *self) {
    func_800C3CE8(self->unk104->unk0);
}

void func_8009E0DC(PlayerState *self) {
    func_800C3CE8(self->unk104->unk2);
}

void func_8009E100(PlayerState *self) {
    func_800C3CE8(self->unk104->unk3);
}
