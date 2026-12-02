#include "ch/factory/workerdirty.h"
#include "su/baddieaudioquick.h"
#include "su/baddielink.h"
#include "su/expression.h"

typedef struct {
    Unk80132ED0 *unk0;
} WorkerDirtyMem;

extern s32 D_80800F90_chfactoryworkerdirty;
s32 func_80800A04_chfactoryworkerdirty(Actor *arg0);
void func_80102BF8(Actor*, f32, f32, f32);
s32 func_80800A54_chfactoryworkerdirty(void);

extern ActorData D_80800EF8_chfactoryworkerdirty;
ActorData* chfactoryworkerdirty_entrypoint_0()
{
    return &D_80800EF8_chfactoryworkerdirty;
}
void func_8080000C_chfactoryworkerdirty(Actor* arg0)
{
    func_80108B04(arg0,1);
}

void func_8080002C_chfactoryworkerdirty(Actor *arg0)
{
    WorkerDirtyMem *mem = actor_getAdditionalMem(arg0, 0);

    func_8010114C(mem->unk0, 0x2C, 0);
    mem->unk0 = NULL;
}

void func_80800068_chfactoryworkerdirty(WorkerDirtyMem *arg0, s32 arg1, s32 arg2)
{
    s16 sp1C[2];

    if (arg0->unk0) {
        sp1C[0] = arg1;
        sp1C[1] = arg2;
        func_8010114C(arg0->unk0, 0x21, *(s32 *)sp1C);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_808000AC_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_8080025C_chfactoryworkerdirty.s")

void func_80800340_chfactoryworkerdirty(Actor* arg0)
{
    actor_getAdditionalMem(arg0,0);
    func_80800DB4_chfactoryworkerdirty(arg0);
}

void func_8080036C_chfactoryworkerdirty(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800F90_chfactoryworkerdirty);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800394_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_8080061C_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800700_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800788_chfactoryworkerdirty.s")

s32 func_80800828_chfactoryworkerdirty(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x134E) {
        return func_80800A54_chfactoryworkerdirty();
    }
    return 0;
}

void func_80800864_chfactoryworkerdirty(Actor *arg0)
{
    s32 *mem = actor_getAdditionalMem(arg0, 0);

    _subaddielink_entrypoint_1(mem, (s32)func_801084B0(0x239, &arg0)->unk0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_808008A4_chfactoryworkerdirty.s")

void func_80800994_chfactoryworkerdirty(Actor *arg0)
{
    func_80102BF8(arg0, 0.3f, 3.0f, 300.0f);
}

s32 func_808009C0_chfactoryworkerdirty()
{
    return flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6);
}

s32 func_808009E4_chfactoryworkerdirty()
{
    return flag_getValue(FLAG_433_UNK);
}

s32 func_80800A04_chfactoryworkerdirty(Actor *arg0)
{
    return arg0->unk74_7 - 0x32;
}

s32 func_80800A14_chfactoryworkerdirty(Actor *arg0)
{
    return flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6) == func_80800A04_chfactoryworkerdirty(arg0) + 1;
}

s32 func_80800A54_chfactoryworkerdirty(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        count += (flag_getValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE + i) == 0) ? 1 : 0;
    }
    return count;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800AB4_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800AF8_chfactoryworkerdirty.s")

void func_80800B40_chfactoryworkerdirty(Actor *arg0)
{
    flag_setMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, func_80800A04_chfactoryworkerdirty(arg0) + 1, 6);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/chfactoryworkerdirty_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/chfactoryworkerdirty_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/chfactoryworkerdirty_entrypoint_3.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800C98_chfactoryworkerdirty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800D48_chfactoryworkerdirty.s")

void func_80800DB4_chfactoryworkerdirty(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
