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
s32 _chfirefx_entrypoint_5(Actor*, s32, Unk80132ED0*);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bonfirecavern/func_80800080_chbonfirecavern.s")
#else
// NONMATCHING: arg2 kept in a3 instead of spilled to its home slot (sw/lw 64(sp)); li v0,1 scheduled before the b
s32 func_80800080_chbonfirecavern(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    s32 pad;
    f32 *pos;

    switch (arg1) {
    case 0x40:
        if (arg2->unk18_16) {
            func_8010114C(arg2, 0x92, 0);
        }
        func_80101FDC(arg0, 2);
        return 1;
    case 0x3F:
        if (arg2->unk18_16) {
            func_8010114C(arg2, 0x92, 0);
        }
        if (arg0->unk70_10 == 2) {
            pos = arg0->position;
            _subaddieaudioquick_entrypoint_2(arg0, pos, &D_808002A0_chbonfirecavern);
            func_800BABB8(0, pos, NULL, 1.0f, &D_80800248_chbonfirecavern);
        }
        func_80101FDC(arg0, 1);
        actor_disableCollision(arg0);
        *(f32 *)&arg0->actorData[3] = 6.0f;
        break;
    default:
        return _chfirefx_entrypoint_5(arg0, arg1, arg2);
    }
    return 1;
}
#endif

void func_80800190_chbonfirecavern(Actor* arg0)
{
    s32 sp24 = timer_reachedZero((f32 *)&arg0->actorData[3]);

    _chfirefx_entrypoint_3(arg0);
    if (sp24 != 0 && arg0->unk70_10 == 1) {
        func_80101FDC(arg0, 2);
        actor_enableCollision(arg0);
    }
}
