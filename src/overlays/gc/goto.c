#include "gc/goto.h"

typedef struct
{
    u32 unk0[0x10B];
    u8 unk42C;
} UNKD_80127194;

extern UNKD_80127194 D_80127194;

#include "core1/1E2D890.h"
#include "core2/1E691A0.h"
#include "core2/1EC8070.h"

void func_808001E0_gcgoto(f32 *, s32, s32, s32);
void gcgoto_entrypoint_4(s32, s32, f32, s32, s32);
void gcgoto_entrypoint_7(s32 arg0, s32 arg1);
void func_800FC1CC(s32, s32);
void func_800FE3EC(void);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/func_80800000_gcgoto.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/gcgoto_entrypoint_0.s")

void func_8080011C_gcgoto(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80127194.unk42C == 0)
    {
        if ((arg0 == 0xCE) && (arg1 == 4))
        {
            flag_setValueTrue(FLAG_503_UNK);
        }
        gcgoto_entrypoint_0(&arg0, &arg1);
        func_800A7990(arg0, arg1, arg3);
        func_800EA334(arg2);
        gcgoto_entrypoint_14(1);
    }
}

void gcgoto_entrypoint_1(u32 a0, u32 a1)
{
    func_8080011C_gcgoto(a0, a1, 0, 1);
}

void gcgoto_entrypoint_2(s32 arg0, s32 arg1, s32 arg2) {
    func_8080011C_gcgoto(arg0, arg1, 0, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/func_808001E0_gcgoto.s")

void func_808003D0_gcgoto(s32 arg0, s32 arg1) {
    f32 pos[3];
    f32 pad[2];

    if (D_80127194.unk42C == 0) {
        if (arg0 != 0) {
            ml_vec3s_to_vec3f(pos, (s16 *)arg0);
            func_808001E0_gcgoto(pos, arg1 >> 8, arg1 & 0xFF, 0);
        } else {
            func_808001E0_gcgoto(NULL, arg1 >> 8, arg1 & 0xFF, 1);
        }
    }
}

void gcgoto_entrypoint_3(s32 arg0, s32 arg1, s32 arg2) {
    func_808003D0_gcgoto(arg0, (arg1 << 8) + arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/gcgoto_entrypoint_4.s")

void gcgoto_entrypoint_5(s32 arg0, s32 arg1, s32 arg2) {
    f32 pos[3];

    activePlayer_getCoords(pos);
    gcgoto_entrypoint_4(arg0, arg1, pos[1], arg2, 0x25);
}

void gcgoto_entrypoint_6(s32 arg0, s32 arg1) {
    func_8080011C_gcgoto(arg0, arg1, 0, 1);
}

void gcgoto_entrypoint_7(s32 arg0, s32 arg1) {
}
void gcgoto_entrypoint_8(s32 arg0, s32 arg1) {
    if (func_80015FA0(0) == 1) {
        func_800A7AD4(1, 2);
        func_800FC1CC(0, 0x320);
        func_800FE3EC();
        gcgoto_entrypoint_7(arg0, arg1);
    }
}

void gcgoto_entrypoint_9(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == 8) {
        func_808003D0_gcgoto(arg0, 0xBC02);
    }
}

void gcgoto_entrypoint_10(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == 8) {
        func_808003D0_gcgoto(arg0, 0xC403);
    }
}

void gcgoto_entrypoint_11(s32 arg0, u32 arg1)
{
    s32 sp1C;
    s32 sp18;

    _sutempleboss_entrypoint_0(arg0, &sp1C, &sp18);
    if (sp1C != 0)
    {
        func_808003D0_gcgoto(arg0, (sp1C << 8) + sp18);
    }
}

void gcgoto_entrypoint_12(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/gcgoto_entrypoint_13.s")

void gcgoto_entrypoint_14(s32 arg0) {
    D_80127194.unk42C = arg0;
}

s32 gcgoto_entrypoint_15(void) {
    return D_80127194.unk42C;
}
