#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDA900.h"
#include "core2/1EE27C0.h"
#include "core2/1EDC7B0.h"
#include "core2/1E93440.h"
#include "su/baddieaudioquick.h"

extern ActorData D_80800200_chbonfirecavern;
extern s32 D_80800248_chbonfirecavern;
extern s32 D_808002A0_chbonfirecavern;

void _chfirefx_entrypoint_2(Actor*, f32, f32, s32, s32);
void _chfirefx_entrypoint_3(Actor*);
s32 _chfirefx_entrypoint_5(Actor*, void*);

ActorData* chbonfirecavern_entrypoint_0()
{
    return &D_80800200_chbonfirecavern;
}

void func_8080000C_chbonfirecavern(Actor* arg0)
{
    _chfirefx_entrypoint_2(arg0, arg0->scale, (f32)arg0->unk74_7, 0x1E, 5);
    _chfirefx_entrypoint_6(arg0, 0x1F4, 0xFA0);
    func_80102FDC(arg0, 1.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bonfirecavern/func_80800080_chbonfirecavern.s")

void func_80800190_chbonfirecavern(Actor* arg0)
{
    s32 sp24 = timer_reachedZero((f32 *)&arg0->actorData[3]);

    _chfirefx_entrypoint_3(arg0);
    if (sp24 != 0 && arg0->unk70_10 == 1) {
        func_80101FDC(arg0, 2);
        actor_enableCollision(arg0);
    }
}
