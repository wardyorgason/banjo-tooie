#include "ch/mrsboggy.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "gc/dialogcamera.h"
#include "core2/1EB3750.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 unk28;
} MrsBoggyLocal;

s32 func_80800990_chmrsboggy(void);
void func_808007CC_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2);

extern ActorData D_80800AD8_chmrsboggy;
ActorData* chmrsboggy_entrypoint_0()
{
    return &D_80800AD8_chmrsboggy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_8080000C_chmrsboggy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800088_chmrsboggy.s")

void func_80800290_chmrsboggy(Actor* arg0)
{
    func_80800548_chmrsboggy(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_808002B0_chmrsboggy.s")

void func_808004F4_chmrsboggy(Actor* arg0)
{
    s32 tmp;

    if (!_suexpression_entrypoint_20(arg0)) {
        tmp = _suexpression_entrypoint_7(arg0, 1, 0x3E);
        _suexpression_entrypoint_12((void*)tmp, 60.0f, 20.0f);
        _suexpression_entrypoint_17(tmp, 1000);
    }
}

void func_80800548_chmrsboggy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800568_chmrsboggy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_808005D8_chmrsboggy.s")

s32 func_8080070C_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    return 3 - func_80800990_chmrsboggy();
}

s32 func_80800738_chmrsboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (((MrsBoggyLocal*)arg0)->unk28 != 2) {
            func_808007CC_chmrsboggy(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800790_chmrsboggy(Actor* arg0)
{
    if (((MrsBoggyLocal*)arg0)->unk28 != 0) {
        _capod_entrypoint_3(0);
        ((MrsBoggyLocal*)arg0)->unk28 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_808007CC_chmrsboggy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800878_chmrsboggy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mrsboggy/func_80800910_chmrsboggy.s")

s32 func_80800990_chmrsboggy(void)
{
    return func_800DA980(0x8C, 3);
}
