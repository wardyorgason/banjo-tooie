#include "ch/usefeather.h"

extern ActorData D_80800364_chusefeather;
extern ActorData D_808003AC_chusefeather;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/usefeather/func_80800000_chusefeather.s")

void character_getCoords(s32, f32[3]);
f32 func_800F5F24(u32);
f32 rand_f(void);
Actor *func_80108474(u32, f32 *, s32);
void func_80102FDC(Actor *, f32);
s32 func_800D3948();
void _chbaddiesetup_entrypoint_2(s32 *, Unk80132ED0 *, s32);
extern s32 _chusefeather_entrypoint_0;

void chusefeather_entrypoint_0(s32 arg0, s32 arg1) {
    Actor *actor;
    f32 pos[3];

    character_getCoords(arg0, pos);
    actor = func_80108474(arg1, pos, (s32)(func_800F5F24(arg0) + ((0.5f < rand_f()) ? 30 : -30)));
    func_80102FDC(actor, 0.45f);
    ((f32 *)actor->actorData)[3] = 22.0f;
    ((f32 *)actor->actorData)[1] = 48.0f;
    actor->unk58 = 1.2f;
}

void chusefeather_entrypoint_1(s32 arg0, s32 arg1) {
    if (!func_800D3948()) {
        _chbaddiesetup_entrypoint_2(&_chusefeather_entrypoint_0, (Unk80132ED0 *)arg0, (arg1 == 0) ? 0x26A : 0x26B);
    }
}

ActorData* chusefeather_entrypoint_2()
{
    return &D_80800364_chusefeather;
}

ActorData* chusefeather_entrypoint_3()
{
    return &D_808003AC_chusefeather;
}
