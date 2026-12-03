#include "common.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
} EvilSpiritLocal;

#define LOCAL(a) ((EvilSpiritLocal *)&(a)->actorData)

void func_80801458_chevilspirit(Actor *arg0);
void func_808013DC_chevilspirit(Actor *arg0);
s32 func_808015E0_chevilspirit(Actor *arg0, f32 arg1);

extern u16 D_808022E4_chevilspirit[2];

extern ActorData D_80802270_chevilspirit;
ActorData* chevilspirit_entrypoint_0()
{
    return &D_80802270_chevilspirit;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_8080000C_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800104_chevilspirit.s")

void func_808005B4_chevilspirit(Actor *arg0) {
    if (LOCAL(arg0)->unkC != 0) {
        func_800C8B84(LOCAL(arg0)->unkC);
        LOCAL(arg0)->unkC = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808005EC_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800718_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808007B4_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800A4C_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800BFC_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800E20_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80800F8C_chevilspirit.s")

s32 func_80800FF8_chevilspirit(Actor *arg0) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 2; i++) {
        if (map == D_808022E4_chevilspirit[i]) {
            return 1;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_8080104C_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808012CC_chevilspirit.s")

void func_80801344_chevilspirit(Actor *arg0) {
    func_8008FE94(5, LOCAL(arg0)->unk0);
    LOCAL(arg0)->unk0[1] += 100.0f;
    arg0->unk54 = func_80090010();
    func_808013DC_chevilspirit(arg0);
}

void func_80801398_chevilspirit(Actor *arg0) {
    if (_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0))) {
        func_80801458_chevilspirit(arg0);
        func_808013DC_chevilspirit(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808013DC_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801458_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801534_chevilspirit.s")

void func_808015A4_chevilspirit(Actor *arg0) {
    func_80801458_chevilspirit(arg0);
    if (func_808015E0_chevilspirit(arg0, 100.0f)) {
        func_80102424(arg0, 6);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808015E0_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801684_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801840_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_808018DC_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801988_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801A6C_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801B00_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801C04_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801E18_chevilspirit.s")

s32 func_80801EC4_chevilspirit(Actor *arg0) {
    s32 id;

    id = character_getActiveIndex();
    if (func_800F6D24(id)) {
        return 0;
    }
    if (func_800F8004(id)) {
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80801F1C_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80802024_chevilspirit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/evilspirit/func_80802090_chevilspirit.s")

void func_80802118_chevilspirit(Actor *arg0) {
    if (arg0->unk5F != 0) {
        if (!func_800C3D78(arg0->unk5F)) {
            func_800C2FDC(arg0->unk5F);
            arg0->unk5F = 0;
        }
    }
}
