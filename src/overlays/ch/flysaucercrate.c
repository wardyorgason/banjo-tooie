#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EDC070.h"
#include "su/baddiedialog.h"

void func_80102B6C(Actor*, f32);
void func_800C31DC(u8, f32);
u8 func_800C4350(u8, f32*, s16*);

extern s16 D_80800DD0_chflysaucercrate[];

extern ActorData D_80800D78_chflysaucercrate;
ActorData* chflysaucercrate_entrypoint_0()
{
    return &D_80800D78_chflysaucercrate;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_8080000C_chflysaucercrate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_808000E4_chflysaucercrate.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_8080028C_chflysaucercrate.s")
#else
// NONMATCHING: only register numbers differ in the trailing flag update
void func_8080028C_chflysaucercrate(Actor* arg0, s32 arg1, s32 arg2)
{
    u8 flags;

    arg2 |= 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x41);
    flags = *(u8*)((u8*)arg0 + 0x74);
    *(u8*)((u8*)arg0 + 0x74) = flags | 0x40;
}
#endif

void func_808002D8_chflysaucercrate(Actor* arg0, f32 arg1)
{
    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, arg0->position, D_80800DD0_chflysaucercrate);
    } else {
        func_800C31DC(arg0->unk5F, arg1);
        func_800C4350(arg0->unk5F, arg0->position, NULL);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_80800348_chflysaucercrate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_80800904_chflysaucercrate.s")

void func_80800A2C_chflysaucercrate(Actor* arg0)
{
    func_80102B2C(arg0, 4.0f);
    func_80102B6C(arg0, 4.0f);
    if (*(f32*)((u8*)arg0 + 0x4C) != 0.0f) {
        *(f32*)((u8*)arg0 + 0x4C) = *(f32*)((u8*)arg0 + 0x4C) * 0.8f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/flysaucercrate/func_80800A88_chflysaucercrate.s")