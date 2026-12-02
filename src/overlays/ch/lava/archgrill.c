#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE4020.h"

typedef struct {
    f32 unk0;
    u8 pad4[0x10];
    f32 unk14;
} ArchGrillData;

#define ARCHGRILL_DATA(a) ((ArchGrillData *)(a)->actorData)

void func_80800000_chlavaarchgrill(Actor *this)
{
    ARCHGRILL_DATA(this)->unk14 = this->position[1];
    flag_setMultipleValue(0xA1A, 0, 3);
    func_8010A800(this, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/archgrill/func_80800044_chlavaarchgrill.s")

void func_80800288_chlavaarchgrill(Actor *this, u32 arg1)
{
    if (timer_reachedZero(&ARCHGRILL_DATA(this)->unk0)) {
        func_80101FDC(this, arg1);
        this->unk58 = 2.0f;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/archgrill/func_808002D0_chlavaarchgrill.s")

extern ActorData D_808006A4_chlavaarchgrill;
ActorData* chlavaarchgrill_entrypoint_0()
{
    return &D_808006A4_chlavaarchgrill;
}
