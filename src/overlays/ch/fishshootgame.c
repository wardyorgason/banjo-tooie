#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/anctrl.h"
#include "core2/1EE1510.h"
#include "core2/1EE4270.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/subgame.h"

extern ActorData D_808018C0_chfishshootgame;
s32 func_8008C27C(s32);
void func_800DFC20(s32, s32, f32 *);
void func_80801424_chfishshootgame(Actor *, s32);
void func_808003B0_chfishshootgame(Actor *, void *);
s32 func_80800C24_chfishshootgame(Actor *);
ActorData* chfishshootgame_entrypoint_0()
{
    return &D_808018C0_chfishshootgame;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_8080000C_chfishshootgame.s")

extern s32 D_80801978_chfishshootgame[];
s32 func_80102F18(Actor*);

void func_80800178_chfishshootgame(Actor *arg0)
{
    void *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_11(0);
    if (func_800FCCD4(0x53))
    {
        func_800FCAE0(0x53, 0, 0xFA0);
        func_800FCA90(0x53);
    }
    if (_susubgame_entrypoint_2(arg0, (u8 *)sp1C + 0xB0))
    {
        _susubgame_entrypoint_4(arg0, (u8 *)sp1C + 0xB0);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808001F0_chfishshootgame.s")

void func_808002E8_chfishshootgame(Actor *arg0, f32 arg1)
{
    func_800C4B64(arg1);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801978_chfishshootgame);
}
void func_80800320_chfishshootgame(Actor *arg0)
{
    void *mem;
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(sp28, arg0->position);
    sp28[1] -= 100.0f;
    collectable_spawnItem(0x21, 1, arg0->position, 4, arg0->unk0);
    _susubgame_entrypoint_6(arg0, (u8 *)mem + 0xB0, 0, 0x2090, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808003B0_chfishshootgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_8080076C_chfishshootgame.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808009C0_chfishshootgame.s")
#else
// NONMATCHING: original re-materialises %hi(D_808019A0) per access (lui+lhu, lui at+sh); IDO here keeps a lui/addiu base
extern u16 D_808019A0_chfishshootgame;
extern s32 D_8080198C_chfishshootgame[];

void func_808009C0_chfishshootgame(Actor *arg0)
{
    if (flag_getValue(0x449))
    {
        D_808019A0_chfishshootgame |= 0x42;
    }
    else
    {
        D_808019A0_chfishshootgame &= ~0x40;
    }
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_8080198C_chfishshootgame);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800A28_chfishshootgame.s")
#else
// NONMATCHING: stack slots / order of the two lwc1 differ
void func_80800A28_chfishshootgame(Actor *arg0)
{
    void *mem;
    f32 sp20[3];
    s32 x;

    x = func_8008C27C(func_8008AEDC(func_80104248(arg0)));
    mem = actor_getAdditionalMem(arg0, 0);
    func_800DFC20(x, 0x5D, sp20);
    *(f32 *)((u8 *)mem + 0x24) = sp20[1] * *(f32 *)((u8 *)mem + 0x28);
}
#endif

void func_80800A90_chfishshootgame(Actor *arg0, f32 *arg1)
{
    void *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(arg1, arg0->position);
    arg1[1] += *(f32 *)((u8 *)sp1C + 0x24) + 60.0f;
}

void func_80800AF0_chfishshootgame(Actor *arg0)
{
    arg0->unk3C = func_80108528(0x1D0, arg0->position, 0, &arg0)->unk0;
}

typedef struct
{
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u8 pad14[4];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0xE];
    s16 unk32;
    u8 pad34[2];
    s16 unk36[1][3];
} FishMemB30_chfishshootgame;

void func_80800B30_chfishshootgame(Actor *arg0)
{
    f32 sp24[3];
    Actor *a;
    FishMemB30_chfishshootgame *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3s_to_vec3f(sp24, mem->unk36[mem->unk32]);
    sp24[1] = arg0->position[1] + rand_fBounded(-200.0f, 0.0f);
    if (sp24[1] < mem->unk10)
    {
        sp24[1] = mem->unk10;
    }
    else if (mem->unk4 < sp24[1])
    {
        sp24[1] = mem->unk4;
    }
    a = func_80108528(0x1BF, sp24, 0, &arg0);
    a->unk3C = arg0->unk0;
    a->unk58 = mem->unk18 * 100.0f + 100.0f;
    a->unk50 = mem->unk20;
}

extern s16 D_808019A8_chfishshootgame[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800C24_chfishshootgame.s")
#else
// NONMATCHING: actor pointer reloaded into t7 instead of v1
s32 func_80800C24_chfishshootgame(Actor *arg0)
{
    u8 var;

    var = arg0->unk5F;
    if (var == 0)
    {
        var = func_800C4350(0, 0, D_808019A8_chfishshootgame);
        arg0->unk5F = var;
    }
    return func_800C4350(var, 0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800C78_chfishshootgame.s")
#else
// NONMATCHING: last add.s has operand order reversed ($f0,$f10 vs $f10,$f0)
typedef struct
{
    u8 pad0[4];
    f32 unk4;
    u8 pad8[8];
    f32 unk10;
    u8 pad14[4];
    f32 unk18;
    f32 unk1C;
} FishShootMem_chfishshootgame;

void func_80800C78_chfishshootgame(Actor *arg0, void *arg1, f32 arg2)
{
    FishShootMem_chfishshootgame *mem;
    f32 var;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk18 += mem->unk1C * time_getDelta();
    if (arg2 < mem->unk18)
    {
        mem->unk18 = arg2;
        func_808003B0_chfishshootgame(arg0, arg1);
    }
    if (mem->unk18 > 0.5f)
    {
        var = 1.0f - mem->unk18;
    }
    else
    {
        var = mem->unk18;
    }
    arg0->position[1] = mem->unk4 + (mem->unk10 - mem->unk4) * (var + var);
    func_80800C24_chfishshootgame(arg0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80800D48_chfishshootgame.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80801110_chfishshootgame.s")

extern ActorData D_80801A00_chfishshootgame;
ActorData* chfishshootgame_entrypoint_1()
{
    return &D_80801A00_chfishshootgame;
}
void func_80801358_chfishshootgame(Actor *arg0)
{
    f32 sp28[2];

    func_80800A90_chfishshootgame(func_80106790(arg0->unk3C), (f32 *)((u8 *)arg0 + 0x18));
    func_800F18FC(arg0->position, (f32 *)((u8 *)arg0 + 0x18), sp28);
    arg0->rotation[1] = sp28[1];
    arg0->rotation[0] = -sp28[0];
}

void func_808013B8_chfishshootgame(Actor *arg0)
{
    *(f32 *)((u8 *)arg0 + 0x24) = time_getDelta() * arg0->unk58;
    func_8010B990(arg0, 0x100008);
    if (arg0->unk50 < arg0->position[1] + 40.0f)
    {
        arg0->position[1] = arg0->unk50 - 40.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_80801424_chfishshootgame.s")

void func_80801568_chfishshootgame(Actor *arg0)
{
    arg0->scale = 0.3f;
    if (arg0->unk58 < 100.0f)
    {
        arg0->unk58 = rand_fBounded(100.0f, 200.0f);
    }
    func_80801358_chfishshootgame(arg0);
    *(u8 *)((u8 *)arg0 + 0x72) &= 0xFF03;
    func_80801424_chfishshootgame(arg0, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fishshootgame/func_808015DC_chfishshootgame.s")

s32 func_80801768_chfishshootgame(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40)
    {
        func_80801424_chfishshootgame(arg0, 4);
        return 1;
    }
    return 0;
}

extern ActorData D_80801A7C_chfishshootgame;
ActorData* chfishshootgame_entrypoint_2()
{
    return &D_80801A7C_chfishshootgame;
}
