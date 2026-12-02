#include "core2/1EE06E0.h"

#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EE27C0.h"

typedef struct {
    s32 unk0;
    s16 unk4[3];
    s16 unkA;
    u8 padC[0xC];
} Unk1EE06E0Elem;

extern FreeList* D_80136F00;
extern f32 D_80136F10;

void _subaddiefade_entrypoint_5(Actor *);

void func_80106DF0(void) {
	D_80136F00 = freelist_new(0x18, 0xC);
}

void func_80106E18(void) {
    if (D_80136F00) {
        freelist_free(D_80136F00);
        D_80136F00 = NULL;
    }
}

void func_80106E50()
{
    if(D_80136F00)
    {
       D_80136F00 = freelist_defrag(D_80136F00);
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80106E88.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80106EE0.s")

Unk1EE06E0Elem *func_80106F30(Actor *arg0) {
    if (arg0->unk94_20 == 0) {
        return NULL;
    }
    return freelist_at(D_80136F00, arg0->unk94_20);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80106F70.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107070.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107200.s")

s32 func_801072A8(Actor *arg0) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    return p->unkA != 0;
}

s32 func_801072E4(Actor *arg0) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    return p->unkA == 4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107320.s")

s32 func_80107388(Actor *arg0) {
    return *(s32 *)&actor_getActorData(arg0)->unk44;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_801073AC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_801073F8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107448.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_8010754C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_801075E4.s")

void func_80107750(Actor *arg0, s32 arg1) {
    _subaddiefade_entrypoint_5(arg0);
    actor_disableCollision(arg0);
    func_8010A624(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107784.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107858.s")

s32 func_801078AC(Actor *arg0, f32 *arg1) {
    if (timer_reachedZero_dupe(arg1)) {
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_801078DC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107A80.s")

s32 func_80107B70(Actor *arg0, f32 *arg1) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    ml_vec3s_to_vec3f(arg1, p->unk4);
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107BB0.s")

f32 func_80107C00(void) {
    return D_80136F10;
}
