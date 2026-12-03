#include "ch/stinger.h"

extern ActorData D_80800870_chstinger;
extern f32 D_808007C0_chstinger[];
extern f32 D_808007FC_chstinger[];
extern f32 D_80800844_chstinger[];

void func_80109BEC(f32 *, f32, s32, s32, s32, Unk80132ED0 *);
void func_80800000_chstinger(Actor *);
void func_80101FDC(Actor *, u32);
s32 func_80800264_chstinger(Actor *, f32 *);
void func_80800420_chstinger(Actor *);
s32 chstinger_entrypoint_0(f32 *, Actor *, f32 *, f32 *, s32);
s32 func_800F0734(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
s32 func_800CD820(Unk80132ED0 *, f32 *, f32 *, f32);
s32 func_800F7A7C(s32, s32, s32, s32, f32 *);
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, f32 *);
s32 func_800BBCB8(f32 *, f32 *, f32, s32, f32 *);
void func_800BA930(s32, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
void func_800EFA98(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
f32 ml_normalizeAngle_f(f32);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 character_getMaxCharacters(void);
void character_getCoords(s32, f32 *);
s32 func_800F6438(u32);
void func_80103014(Actor *);
Actor *func_80108474(u32, f32 *, s32);
void func_8010AA78(f32 *);
s32 func_8010B990(Actor *, s32);
void func_800CB840(s32, s32);
void func_800CB870(void);
void actor_enableCollision(Actor *);
s32 actor_disableCollision(Actor *);
void actor_mark_delete(Actor *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800000_chstinger.s")

void func_8080015C_chstinger(Actor *self, s32 arg1) {
    u8 *mem;

    mem = actor_getAdditionalMem(self, 0);
    if (arg1 != self->unk70_10) {
        func_80101FDC(self, arg1);
        switch (self->unk70_10) {
        case 2:
            mem[0x28] = 1;
            break;
        case 3:
            func_800CB840(4, self);
            func_80109BEC(self->position, 120.0f, 2, 0, 0, self->unk0);
            func_800CB870();
            func_80800000_chstinger(self);
            break;
        }
    }
}

void func_80800218_chstinger(Actor *arg0) {
    f32 sp18[2];

    func_800F1A88((f32 *)&arg0->actorData[4], sp18);
    arg0->rotation[0] = -sp18[0];
    arg0->rotation[1] = sp18[1];
}

void func_8080025C_chstinger(s32 arg0) {}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800264_chstinger.s")

s32 func_808003B0_chstinger(Actor *arg0) {
    f32 sp2C[3];
    s32 sp28;

    if (func_800EA068(0x4000) && (sp28 = func_80800264_chstinger(arg0, sp2C)) >= 0) {
        func_800F7A7C(sp28, *(s8 *)actor_getAdditionalMem(arg0, 0), 1, 3, sp2C);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800420_chstinger.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/chstinger_entrypoint_0.s")

s32 func_80800774_chstinger(Actor *arg0, s32 arg1, f32 arg2) {
    switch (arg1) {
    case 0x95:
        func_80109EEC(arg0, 0x10);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chstinger_entrypoint_1()
{
    return &D_80800870_chstinger;
}
