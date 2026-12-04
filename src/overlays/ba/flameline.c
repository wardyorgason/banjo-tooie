#include "ba/flameline.h"
#include "ba/playerstate.h"

#include "core2/1E8DFA0.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1E93440.h"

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
extern s32 D_808006F0_baflameline[];
extern s32 D_80800738_baflameline[];

typedef struct {
    u32 unk0[3];
} BaFlamelineBits;

extern BaFlamelineBits D_80800798_baflameline[];
void func_8008EEC4(PlayerState*, f32*, f32, s32);

s32 baflameline_entrypoint_0() 
{
    return 0x28;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/flameline/baflameline_entrypoint_1.s")
#else
// NONMATCHING: frame 0xA0 vs 0x98, stack slots, $f20/$f22 swap, 1.0f rematerialised
void baflameline_entrypoint_1(PlayerState* self)
{
    s32 i;
    s32 handle;
    f32 sp90[3];
    f32 sp84[3];

    handle = func_800B53A4(0xE);
    ml_getScaledVec3f(sp90, FLAME(self)->unkC, FLAME(self)->unk18);
    ml_vec3f_add(sp90, FLAME(self)->unk0);
    for (i = 0; i < 7; i++)
    {
        func_800EFE50(sp84, FLAME(self)->unk0, sp90,
            ml_map_f((i + 0.5f) / 7.0f, 0.0f, 1.0f, 0.2f, 1.0f));
        func_800BA77C(handle, 0, 0, (s16)rand_fBounded(0.0f, 359.0f));
        func_800BABB8(handle, sp84, NULL, 1.0f, D_808006F0_baflameline);
    }
}
#endif

void func_80800184_baflameline(PlayerState* self, f32* arg1)
{
    f32 sp34[3];

    ml_getScaledVec3f(sp34, FLAME(self)->unkC, FLAME(self)->unk18 / 0.3f);
    sp34[1] -= FLAME(self)->unk18 / 0.3f * 0.1f;
    func_800BA77C(FLAME(self)->unk1C, 0, 0, (s16)rand_fBounded(0.0f, 359.0f));
    func_800BA930((unkStruct800BA198*)FLAME(self)->unk1C, (s16)sp34[0], (s16)sp34[1],
        (s16)sp34[2], (s16)sp34[0], (s16)sp34[1], (s16)sp34[2]);
    func_800BABB8(FLAME(self)->unk1C, arg1, NULL, 1.0f, D_80800738_baflameline);
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/flameline/baflameline_entrypoint_7.s")
#else
// NONMATCHING: stack slots (116/104 vs 112/100), 0.5f rematerialised, 0.1f label spelling
void baflameline_entrypoint_7(PlayerState* self)
{
    s32 i;
    f32 sp74[3];
    f32 sp68[3];
    f32 half;

    if (FLAME(self)->unk18 == 0.0f)
    {
        if (FLAME(self)->unk24 != 0)
        {
            func_800C8FE0(FLAME(self)->unk24, 0);
        }
        return;
    }
    ml_getScaledVec3f(sp74, FLAME(self)->unkC, FLAME(self)->unk18);
    ml_vec3f_add(sp74, FLAME(self)->unk0);
    func_800C3058(FLAME(self)->unk20, (s32)ml_map_f(FLAME(self)->unk18, 0.0f, 300.0f, 5000.0f, 32000.0f));
    func_800C35E8(FLAME(self)->unk20, sp74);
    func_800C3BDC(FLAME(self)->unk20);
    if (FLAME(self)->unk24 != 0)
    {
        half = FLAME(self)->unk18 * 0.5f;
        func_800EFE50(sp68, (f32*)FLAME(self), sp74, 0.5f);
        func_800C8FE0(FLAME(self)->unk24, 1);
        func_800C8CB8(FLAME(self)->unk24, sp68);
        func_800C8E54(FLAME(self)->unk24, half, FLAME(self)->unk18);
        func_800C8E84(FLAME(self)->unk24, D_80800798_baflameline[func_8001210C(1)].unk0);
    }
    for (i = 0; i < 2; i++)
    {
        func_800EFE50(sp68, (f32*)FLAME(self), sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
        func_800EFE50(sp68, (f32*)FLAME(self), sp74, rand_fBounded(0.0f, 0.1f));
        func_80800184_baflameline(self, sp68);
    }
    for (i = 0; i != 3; i++)
    {
        func_800EFE50(sp68, (f32*)FLAME(self), sp74, (i + 0.5f) / 3.0f);
        func_8008EEC4(self, sp68, 45.0f, 0x26D);
    }
}
#endif
