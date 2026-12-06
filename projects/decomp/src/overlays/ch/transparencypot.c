#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "fx/sparkle.h"
#include "su/baddiefade.h"

extern u8 D_808001F8_chtransparencypot[];

void func_8080001C_chtransparencypot(Actor *self, s32 arg1);
void func_80800148_chtransparencypot(Actor *self, s32 arg1);

extern ActorData D_808001B0_chtransparencypot;
ActorData* chtransparencypot_entrypoint_0()
{
    return &D_808001B0_chtransparencypot;
}
void func_8080000C_chtransparencypot(Actor *self) {
    self->scale = 0.5f;
}

void func_8080001C_chtransparencypot(Actor *self, s32 arg1) {
    f32 temp;

    switch (arg1) {
    case 2:
        self->unk64_16 = 0;
        actor_disableCollision(self);
        temp = self->rotation[1] * rand_fBounded(0.5f, 1.0f);
        self->unk58 = temp;
        break;
    case 1:
        self->unk64_16 = 1;
        actor_enableCollision(self);
        _subaddiefade_entrypoint_2(self);
        break;
    }
    func_80101FDC(self, arg1);
}

void func_808000B8_chtransparencypot(Actor *self) {
    if (self->unk70_10 == 2 && timer_reachedZero(&self->unk58)) {
        func_8080001C_chtransparencypot(self, 1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparencypot/func_80800104_chtransparencypot.s")
#else
// NONMATCHING: dead store sw a2,0x20(sp), unreachable tail b, bne scheduled before sw ra, t6 vs t7
s32 func_80800104_chtransparencypot(Actor *self, s32 arg1, ActorData *arg2) {
    if (arg1 == 0x3E) {
        func_80800148_chtransparencypot(self, (u32)arg2->unk1A >> 5);
        return 1;
    }
    return 0;
}
#endif

void func_80800148_chtransparencypot(Actor *self, s32 arg1) {
    f32 sp1C;

    sp1C = self->rotation[1];
    func_800F7C0C(arg1, 0x67, sp1C);
    _fxsparkle_entrypoint_1(self->position, 2);
    func_800C4AF0(self->position, D_808001F8_chtransparencypot);
    func_8080001C_chtransparencypot(self, 2);
}
