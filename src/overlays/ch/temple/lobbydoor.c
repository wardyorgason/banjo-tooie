#include "common.h"
#include "ch/doormake.h"
#include "su/baddiedialog.h"
#include "core2/1E78170.h"
#include "core2/1EA9160.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"

extern ActorData D_808003A0_chtemplelobbydoor;
void func_808000E4_chtemplelobbydoor();
ActorData* chtemplelobbydoor_entrypoint_0()
{
    return &D_808003A0_chtemplelobbydoor;
}
void func_8080000C_chtemplelobbydoor(Actor *arg0) {
    s32 x;
    s32 y;

    if (func_800EA090() == 1) {
        x = func_800D035C(5) < 0x14;
        y = character_getTransform(0);
        if (x || (y ^ 1)) {
            func_80101FDC(arg0, 1);
        }
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 180.0f, 8, -1)) {
        _chdoormake_entrypoint_5(arg0, 1.5f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}

void func_808000B4_chtemplelobbydoor(s32 arg0) 
{
}
void func_808000BC_chtemplelobbydoor(s32 arg0)
{
    func_808000E4_chtemplelobbydoor();
    _chdoor_entrypoint_0(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/lobbydoor/func_808000E4_chtemplelobbydoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/lobbydoor/func_80800134_chtemplelobbydoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/temple/lobbydoor/func_80800248_chtemplelobbydoor.s")
