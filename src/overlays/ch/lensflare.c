#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0xC];
    f32 unk34;
    u8 pad38[0x18];
    u8 unk50;
} LensFlareActor;

typedef struct {
    s32 map;
    s32 unk4;
} LensFlareEntry;

extern LensFlareEntry D_808008F0_chlensflare[];

s32 map_getCurrent(void);
s32 _gcskyDll_entrypoint_3(void);
void actor_mark_delete(LensFlareActor *);
s32 func_800E8714(s32);
s32 chlensflare_entrypoint_0(void) {
    s32 i = 0;
    s32 map;

    map = map_getCurrent();
    if (!_gcskyDll_entrypoint_3()) {
        return 0;
    }
    for (; D_808008F0_chlensflare[i].map != -1; i++) {
        if (map == D_808008F0_chlensflare[i].map) {
            return 1;
        }
    }
    return 0;
}

void func_80800084_chlensflare(LensFlareActor *this) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; ; i++) {
        if (D_808008F0_chlensflare[i].map == -1) {
            actor_mark_delete(this);
            return;
        }
        if (map == D_808008F0_chlensflare[i].map) {
            this->unk24 = i;
            break;
        }
    }
    this->unk34 = 1.01f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lensflare/func_808000FC_chlensflare.s")

s32 func_80800634_chlensflare(LensFlareActor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        this->unk50 = func_800E8714(0);
        return 1;
    }
    return 0;
}

extern ActorData D_80800928_chlensflare;
ActorData* chlensflare_entrypoint_1()
{
    return &D_80800928_chlensflare;
}
