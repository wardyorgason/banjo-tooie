#include "ch/stinger.h"

extern ActorData D_80800870_chstinger;
extern f32 D_808007C0_chstinger[];
extern f32 D_808007FC_chstinger[];
extern f32 D_80800844_chstinger[];
extern f32 D_808007D0_chstinger[];

void func_80109BEC(f32 *, f32, s32, s32, s32, Unk80132ED0 *);
void func_80800000_chstinger(Actor *);
void func_80101FDC(Actor *, u32);
s32 func_80800264_chstinger(Actor *, f32 *);
void func_80800420_chstinger(Actor *);
Unk80132ED0 *chstinger_entrypoint_0(f32 *, f32 *, f32 *, f32, s32);
void _sumissilehome_entrypoint_0(Actor *, void *);
void _sumissilehome_entrypoint_1(Actor *, void *, s32);
void _sumissilehome_entrypoint_3(Actor *, void *, s32);
void _sumissilehome_entrypoint_4(Actor *, void *, s32);
void _sumissilehome_entrypoint_5(Actor *, void *, f32, f32);
void _sumissilehome_entrypoint_6(Actor *, void *);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800000_chstinger.s")
#else
// NONMATCHING: frame 8 bytes too big; one extra spill of $v0 and stack slot offsets shifted
void func_80800000_chstinger(Actor *arg0) {
    s32 handle;
    f32 sp50[3];
    f32 sp44[3];
    f32 *pos;
    f32 *rot;

    if (!arg0->unk7C_12) {
        return;
    }
    pos = arg0->position;
    handle = func_800B5BE4(0x1B);
    handle = func_800BABB8(handle, pos, pos, 1.0f, D_808007D0_chstinger);
    rot = (f32 *)&arg0->actorData[4];
    func_800EFA98(sp50, rot, rand_fBounded(-200.0f, -400.0f));
    func_800BA930(handle, (s16)(s32)sp50[0], (s16)(s32)sp50[1], (s16)(s32)sp50[2],
                  (s16)(s32)sp50[0], (s16)(s32)sp50[1], (s16)(s32)sp50[2]);
    func_800BA22C(handle, 3);
    func_800EFA98(sp50, rot, -25.0f);
    ml_vec3f_sum(sp44, pos, sp50);
    func_800BBCB8(sp44, 0, 1.0f, 1, D_80800844_chstinger);
    ml_vec3f_add(sp44, sp50);
    handle = func_800B5BE4(8);
    func_800BABB8(handle, sp44, 0, 1.0f, D_808007FC_chstinger);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800264_chstinger.s")
#else
// NONMATCHING: stack slots of the two vec3 arrays (0x88/0x94 vs 0x68/0x84) and s5/s6 swapped
s32 func_80800264_chstinger(Actor *arg0, f32 *arg1) {
    f32 sp84[3];
    f32 sp68[3];
    u8 *mem;
    f32 *s3;
    s32 s4;
    s32 s5;
    s32 i;
    f32 best;
    f32 dist;

    mem = actor_getAdditionalMem(arg0, 0);
    s3 = (f32 *)(mem + 0x18);
    best = 0.0f;
    s4 = -1;
    s5 = *(s8 *)mem;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (func_800F6438(i) == 0) {
            continue;
        }
        if (i == s5) {
            continue;
        }
        character_getCoords(i, sp68);
        dist = ml_vec3f_distance_sq(sp68, s3);
        if (s4 >= 0 && !(dist < best)) {
            continue;
        }
        if (func_800F0734(s3, arg0->position, sp68, 55.0f, 120.0f, sp84, sp84) != 0) {
            s4 = i;
            best = dist;
            ml_vec3f_copy(arg1, sp84);
        }
    }
    return s4;
}
#endif

s32 func_808003B0_chstinger(Actor *arg0) {
    f32 sp2C[3];
    s32 sp28;

    if (func_800EA068(0x4000) && (sp28 = func_80800264_chstinger(arg0, sp2C)) >= 0) {
        func_800F7A7C(sp28, *(s8 *)actor_getAdditionalMem(arg0, 0), 1, 3, sp2C);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/func_80800420_chstinger.s")
#else
// NONMATCHING: stack layout shifted 4 bytes (frame 0x50 vs 0x48), sp3C!=0 tested directly (orig via sltu), scheduling
void func_80800420_chstinger(Actor *arg0) {
    u8 *mem;
    f32 sp44;
    f32 sp40;
    s32 sp3C;
    s32 sp38;
    f32 *sp24;
    f32 *sp20;

    mem = actor_getAdditionalMem(arg0, 0);
    sp44 = *(f32 *)(mem + 0x14);
    sp40 = time_getDelta();
    sp20 = (f32 *)(mem + 0x18);
    sp24 = arg0->position;
    switch (arg0->unk70_10) {
    case 2:
        if (*(u8 *)(mem + 0x28) != 0) {
            *(u8 *)(mem + 0x28) = 0;
            sp38 = 0;
        } else {
            _sumissilehome_entrypoint_6(arg0, mem);
            sp38 = func_8010B990(arg0, 0x100004);
        }
        if (sp38 == 0x20) {
            func_8010AA78(arg0->position);
        }
        func_80800218_chstinger(arg0);
        arg0->rotation[2] = ml_normalizeAngle_f(arg0->rotation[2] + sp40 * 1200.0f);
        func_80103014(arg0);
        actor_enableCollision(arg0);
        func_800CB840(4, (s32)arg0);
        sp3C = func_800CD820(arg0->unk0, sp20, sp24, 80.0f);
        func_800CB870();
        actor_disableCollision(arg0);
        if (sp38 == 0x20 || sp3C != 0 || 5000.0f < *(f32 *)(mem + 0x24)) {
            func_8080015C_chstinger(arg0, 3);
        }
        if (func_808003B0_chstinger(arg0)) {
            func_8080015C_chstinger(arg0, 3);
        }
        break;
    case 3:
        actor_mark_delete(arg0);
        break;
    }
    *(f32 *)(mem + 0x14) = sp44 + sp40;
    *(f32 *)(mem + 0x24) += ml_vec3f_distance(sp24, sp20);
    ml_vec3f_copy(sp20, sp24);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stinger/chstinger_entrypoint_0.s")
#else
// NONMATCHING: only stack slot offsets differ (sp+40/34/24 vs sp+44/38/2C); frame size matches
Unk80132ED0 *chstinger_entrypoint_0(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 arg4) {
    f32 sp40[3];
    f32 sp34[3];
    f32 sp24[3];
    Actor *actor;
    u8 *mem;

    func_800EFA98(sp40, arg2, 30.0f);
    ml_vec3f_add(arg0, sp40);
    if (func_800C6A7C(arg1, arg0, sp34, 0x20020) != 0) {
        ml_getdiff_vec3f(sp24, arg1, arg0);
        ml_vec3f_set_length(sp24, 1.0f);
        ml_vec3f_add(arg0, sp24);
    }
    actor = func_80108474(0x16F, arg0, 0);
    mem = actor_getAdditionalMem(actor, 0);
    *(f32 *)&actor->actorData[7] = 0.0f;
    ml_vec3f_copy((f32 *)&actor->actorData[4], arg2);
    func_80800218_chstinger(actor);
    *(f32 *)(mem + 0x24) = 0.0f;
    ml_vec3f_copy((f32 *)(mem + 0x18), arg0);
    *(f32 *)(mem + 0x14) = 0.0f;
    actor_disableCollision(actor);
    _sumissilehome_entrypoint_0(actor, mem);
    _sumissilehome_entrypoint_3(actor, mem, arg4);
    if (func_800EA068(0x20)) {
        _sumissilehome_entrypoint_4(actor, mem, 1);
    } else {
        _sumissilehome_entrypoint_1(actor, mem, -1);
    }
    _sumissilehome_entrypoint_5(actor, mem, 4500.0f, 1200.0f);
    func_8080015C_chstinger(actor, 2);
    return actor->unk0;
}
#endif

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
