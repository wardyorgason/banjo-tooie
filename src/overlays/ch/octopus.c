#include "common.h"
#include "core2/1ED8C80.h"
#include "su/expression.h"
#include "core2/1EDC7B0.h"
#include "su/baddiesect.h"

void func_808007E4_choctopus();

extern ActorData D_808008F4_choctopus;
ActorData* choctopus_entrypoint_0()
{
    return &D_808008F4_choctopus;
}
void func_8080000C_choctopus(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.8f);
    *(s32 *)((u8 *)arg0 + 0x30) = _subaddiesect_entrypoint_1(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800054_choctopus.s")

void func_80800210_choctopus()
{
    func_808007E4_choctopus();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800230_choctopus.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800348_choctopus.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800428_choctopus.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/octopus/func_80800540_choctopus.s")

extern ActorData D_80800998_choctopus;
ActorData* choctopus_entrypoint_1()
{
    return &D_80800998_choctopus;
}

void func_80800790_choctopus(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0xB6);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 30.0f);
    }
}

void func_808007E4_choctopus(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
