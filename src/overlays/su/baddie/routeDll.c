#include "common.h"
#include "memory.h"
#include "core1/1E29B60.h"
#include "core1/1E2B200.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDC070.h"
#include "core1/1E32FE0.h"
#include "core2/1ECA640.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} RouteDllGlobal;

typedef struct {
    u8 pad0[0x60];
    u32 unk60_16 : 16;
    u32 unk60_0 : 16;
} RouteDllBits;

s32 *func_801015B0(void);
void func_801015BC(void);
s32 func_800CC5E8();
f32 func_800EFBFC(f32 *arg0, f32 *arg1);

s32 func_80102D98(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5);

typedef struct {
    u8 pad0[6];
    s16 unk6;
    s32 unk8;
} RouteDllMem;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
} RouteDllUnk0;

typedef struct {
    RouteDllUnk0 *unk0;
} RouteDllActor;

void func_80800000_subaddierouteDll(void)
{
    s32 size;
    RouteDllGlobal *g;

    g = (RouteDllGlobal *)func_801015B0();
    g->unk2 = func_800CC5E8();
    size = g->unk2 * 4;
    if (size) {
        g->unk0 = func_8001B668(0, size);
        func_8001B7F0(g->unk0, 0, size);
        func_801015BC();
    } else {
        g->unk0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_8080011C_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_8080024C_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_1.s")

void subaddierouteDll_entrypoint_2(Actor *arg0)
{
    s32 idx;
    RouteDllGlobal *e;

    idx = arg0->unk70_25 - 1;
    e = (RouteDllGlobal *)func_8001B798(((RouteDllGlobal *)func_801015B0())->unk0);
    e[idx].unk2--;
    if (e[idx].unk2 == 0) {
        func_8001B754(e[idx].unk0);
        e[idx].unk0 = 0;
    }
}

void func_80800564_subaddierouteDll(s32 arg0, RouteDllMem *arg1);

void subaddierouteDll_entrypoint_3(s32 arg0, RouteDllMem *arg1, f32 arg2)
{
    rare_memset(arg1, 0, 0xC);
    func_80800564_subaddierouteDll(arg0, arg1);
}

void func_80800564_subaddierouteDll(s32 arg0, RouteDllMem *arg1)
{
    arg1->unk6 = 0;
    arg1->unk8 = 0;
}

s32 subaddierouteDll_entrypoint_4(RouteDllActor *arg0)
{
    s32 kind;

    kind = ((u32)arg0->unk0->unk12 >> 1) & 3;
    return func_8001210C(3) == kind;
}

void func_808005B0_subaddierouteDll(Actor *arg0, s16 *arg1, f32 arg2, f32 arg3, f32 arg4)
{
    f32 vec[3];

    ml_vec3s_to_vec3f(vec, arg1);
    arg0->unk54 = ml_normalizeAngle_f(func_800F1DF4(arg0->position, vec) + 180.0f);
    if (!func_80102CF4(arg0, 40.0f)) {
        func_80102BF8(arg0, arg2, arg3, arg4);
    }
}

void subaddierouteDll_entrypoint_5(Actor *arg0, s16 *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5)
{
    if (arg2 & 4) {
        func_808005B0_subaddierouteDll(arg0, arg1, arg3, arg4, arg5);
    } else {
        func_80102BF8(arg0, arg3, arg4, arg5);
    }
}

s32 subaddierouteDll_entrypoint_6(Actor *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6)
{
    if (arg2 & 0x1C) {
        return 0;
    }
    return func_80102D98(arg0, arg3, 0, arg4, arg5, arg6);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_808006D0_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800828_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800A74_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800D88_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80800F34_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/subaddierouteDll_entrypoint_9.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_8080160C_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_808016F0_subaddierouteDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/routeDll/func_80801784_subaddierouteDll.s")

f32 func_8080183C_subaddierouteDll(Actor *arg0, f32 arg1)
{
    f32 d;

    d = ml_min_f(arg1, func_800EFBFC(arg0->position, (f32 *)arg0->actorData));
    return ml_max_f(d, arg0->scale * 1.2f * ((RouteDllBits *)arg0)->unk60_0);
}
