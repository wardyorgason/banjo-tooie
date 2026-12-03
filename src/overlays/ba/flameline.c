#include "ba/flameline.h"
#include "ba/playerstate.h"

#include "core2/1E8DFA0.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC8070.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 pad21[3];
    s32 unk24;
} BaFlamelineData;

typedef struct {
    u8 pad0[0x84];
    BaFlamelineData* unk84;
} BaFlamelinePlayer;

#define FLAME(s) (((BaFlamelinePlayer*)(s))->unk84)

extern s16 D_80800784_baflameline[];

s32 baflameline_entrypoint_0() 
{
    return 0x28;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/flameline/baflameline_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/flameline/func_80800184_baflameline.s")

void baflameline_entrypoint_2(PlayerState* self)
{
    func_800C2FDC(FLAME(self)->unk20);
    if (FLAME(self)->unk24 != 0)
    {
        func_800C8B84(FLAME(self)->unk24);
        FLAME(self)->unk24 = 0;
    }
    func_800B5450(FLAME(self)->unk1C);
}

void baflameline_entrypoint_3(PlayerState* self)
{
    ml_vec3f_clear(FLAME(self)->unk0);
    ml_vec3f_clear(FLAME(self)->unkC);
    FLAME(self)->unk18 = 1.0f;
    FLAME(self)->unk1C = func_800B53A4(0x28);
    func_800B5534(FLAME(self)->unk1C);
    if (func_800BF8E4() > 0)
    {
        FLAME(self)->unk24 = func_800C8A98();
        func_800C8F64(FLAME(self)->unk24, 0xB);
        func_800C8FE0(FLAME(self)->unk24, 0);
    }
    else
    {
        FLAME(self)->unk24 = 0;
    }
    FLAME(self)->unk20 = func_800C4350(0, NULL, D_80800784_baflameline);
}

void baflameline_entrypoint_4(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(FLAME(self)->unk0, arg1);
}

void baflameline_entrypoint_5(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(FLAME(self)->unkC, arg1);
    ml_vec3f_normalizeMagnitude(FLAME(self)->unkC);
}

void baflameline_entrypoint_6(PlayerState* self, f32 arg1)
{
    FLAME(self)->unk18 = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/flameline/baflameline_entrypoint_7.s")
