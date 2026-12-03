#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1E97EF0.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECBCC0.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE4020.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} ChFactoryLightMem;

extern void func_80800778_chfactorylight(Actor*, f32*);
extern void func_80800830_chfactorylight(Actor*);
extern void func_808008E4_chfactorylight(Actor*);
extern s32 func_800F3214(s32*, s32*, s32*, f32);
extern s32 _subaddiezone_entrypoint_1(Actor*);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);

extern ActorData D_80800B90_chfactorylight;
ActorData* chfactorylight_entrypoint_0()
{
    return &D_80800B90_chfactorylight;
}

void func_8080000C_chfactorylight(Actor* arg0)
{
    func_80800830_chfactorylight(arg0);
    func_8010A800(arg0, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800038_chfactorylight.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800408_chfactorylight.s")
#else
// NONMATCHING: instruction order of the loop prologue only
void func_80800408_chfactorylight(Actor* arg0)
{
    s32* ptr;
    s32 i;

    ptr = actor_getAdditionalMem(arg0, 0);
    i = 0;
    do {
        if (*ptr != 0) {
            func_800C8B84(*ptr);
            *ptr = 0;
        }
        i += 4;
        ptr++;
    } while (i != 8);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/chfactorylight_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_8080057C_chfactorylight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_808006B8_chfactorylight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800778_chfactorylight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_80800830_chfactorylight.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/light/func_808008E4_chfactorylight.s")
