#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EB5980.h"
#include "core2/1ECE0B0.h"
#include "core2/1EC8070.h"
#include "core2/1E9A960.h"
#include "core2/1EDA900.h"
#include "core2/1EE5DF0.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

s32 func_80800898_chmadamegrunty(f32, f32, f32);
void func_8080082C_chmadamegrunty(Actor*, s32);
void func_80800460_chmadamegrunty(Actor*);
void func_80800784_chmadamegrunty(Actor*, s16, s16);

extern ActorData D_80800B50_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_0()
{
    return &D_80800B50_chmadamegrunty;
}
extern ActorData D_80800B98_chmadamegrunty;
ActorData* chmadamegrunty_entrypoint_1()
{
    return &D_80800B98_chmadamegrunty;
}
void func_80800018_chmadamegrunty(Actor* arg0)
{
    if (flag_getValue(0xA02) != 0)
    {
        func_80101FDC(arg0, 7);
        arg0->unk58 = 20.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_8080005C_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800198_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800200_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808002BC_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808003B0_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800460_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800564_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800670_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_80800784_chmadamegrunty.s")

void func_8080082C_chmadamegrunty(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    if (arg1 == 7)
    {
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk58 = 60.0f;
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10CA, 4, NULL, 0x43);
    }
}

s32 func_80800898_chmadamegrunty(f32 arg0, f32 arg1, f32 arg2)
{
    if ((arg0 <= arg2) && (arg2 < arg1)) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808008D4_chmadamegrunty.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/madamegrunty/func_808009AC_chmadamegrunty.s")

void _chdoormake_entrypoint_7(Actor*, f32);

void func_80800A30_chmadamegrunty(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 200.0f, 0x2812, 0xA02) != 0)
    {
        _chdoormake_entrypoint_5(arg0, 1.0f);
        _chdoormake_entrypoint_7(arg0, 1.0f);
    }
}
