#include "common.h"
#include "ba/assets.h"

/* prototypes for the functions and data symbols this file needs */
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);
s32 func_8001211C(void);
void func_800BA3FC(s32, AssetId);
void func_800BA22C(s32, s32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32 *);
void func_800C8E84(s32, u32 *);
void func_800C8E54(s32, f32, f32);
s32 _chlightfader_entrypoint_1(s32, f32, s32);
void func_80101870(Actor *, void *);
void func_80101970(Actor *);
f32 *func_801027F4(Actor *);
s32 _subaddiefade_entrypoint_0(Actor *);
void func_800DF830(s32);
void func_800DF410(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
void *asset_load(s32);
s32 func_800B53A4(s32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 time_getDelta(void);
s32 _subaddiejoy_entrypoint_6(Actor *, s32);
s32 func_8010C9B0(f32 *, u32);
void func_80102424(Actor *, s32);
s32 func_80101E14(Actor *, f32);
s32 func_80101DDC(Actor *);
void func_80108B04(Actor *, u32);
Actor *func_801084B0(s32, Actor **);
void func_8010D254(f32 *);
f32 func_80103EAC(Actor *);
f32 func_800EFB8C(f32 *, f32 *);
f32 ml_max_f(f32, f32);
f32 func_80102D78(Actor *, f32 *);
f32 sqrtf(f32);
void func_800EEC30(f32 *, f32, f32, f32);
void _subaddiefade_entrypoint_9(Actor *, s32 *);
void _subaddiefade_entrypoint_11(Actor *, s32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
s32 func_8010B990(Actor *, s32);
s32 func_800E1610(s32, f32, f32, f32 *);
void func_80018820(s32, f32, f32);
s32 func_8010CEF8(Actor *, s32);
void func_80090494(s32, s32);
s32 func_800BFA1C(f32 *);
void func_800F7A7C(s32, s32, s32, s32, f32 *);
s32 func_80107070(Actor *, s32);
void actor_mark_delete(Actor *);
u32 character_getActiveIndex(void);
void func_808003F0_chtntbox(Actor *, f32 *);
void func_80800824_chtntbox(f32 *, f32);
void func_808007B0_chtntbox(Actor *);

typedef struct {
    u8 pad0[0x4];
    f32 pos[3];      /* 0x04 */
    u8 pad10[0x8];   /* 0x10 */
    f32 unk18[3];    /* 0x18 */
    u8 pad24[0x4];   /* 0x24 */
    f32 unk28[3];    /* 0x28 */
    u8 pad34[0x14];  /* 0x34 */
    f32 unk48;       /* 0x48 */
} TntBoxActor;

extern s32 D_80800A80_chtntbox[];
extern s32 D_80800A3C_chtntbox[];
extern s32 D_808008D0_chtntbox[];
extern s32 D_808008F4_chtntbox[];
extern s32 D_80800A18_chtntbox[];
extern s32 D_80800938_chtntbox[];
extern s32 D_80800A78_chtntbox[];
extern s32 D_80800AC8_chtntbox[];

extern ActorData D_80800988_chtntbox;
ActorData* chtntbox_entrypoint_0()
{
    return &D_80800988_chtntbox;
}
extern ActorData D_808009D0_chtntbox;
ActorData* chtntbox_entrypoint_1()
{
    return &D_808009D0_chtntbox;
}
void func_80800018_chtntbox(Actor *arg0)
{
    arg0->unk7C = arg0->unk74_7 * 10 + 800;
    arg0->unk94_16 = 1;
}

void func_80800044_chtntbox(Actor *arg0)
{
    s32 done;

    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 -= time_getDelta();
        } else {
            if (arg0->unk64_29) {
                done = _subaddiejoy_entrypoint_6(arg0, 1) == 1;
            } else {
                done = func_8010C9B0(arg0->position, arg0->unk74_7 * 10);
            }
            if (done) {
                func_80102424(arg0, 2);
            }
        }
        break;
    case 2:
        if (func_80101E14(arg0, 0.3f)) {
            func_80108B04(arg0, 0);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 1);
            arg0->unk58 = 0.8f;
        }
        break;
    }
}

void func_8080015C_chtntbox(Actor *arg0, s32 arg1)
{
    f32 sp34[3];

    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 80.0f;
    func_800BBCB8(sp34, 0, arg0->scale * 1.2f, 4, D_808008D0_chtntbox);
    func_800BBCB8(sp34, sp34, arg0->scale * 1.2f, 0x10, D_808008F4_chtntbox);
    func_800BBCB8(sp34, sp34, arg0->scale, 0xA, D_80800A18_chtntbox);
    func_808003F0_chtntbox(arg0, sp34);
    func_80800824_chtntbox(sp34, 1.2f);
    _subaddieaudioquick_entrypoint_2(arg0, sp34, D_80800938_chtntbox);
    func_800E1610(0, 20.0f, 0.9f, sp34);
    func_80018820(0, 2.0f, 0.25f);
    if (func_8010CEF8(arg0, (s32)(arg0->scale * 300.0f))) {
        func_800F7A7C(character_getActiveIndex(), -1, 2, 5, arg0->position);
    }
    if (!func_80107070(arg0, 3)) {
        actor_mark_delete(arg0);
    }
}

void func_8080015C_chtntbox(Actor *, s32);
void func_808004F8_chtntbox(Actor *);

s32 func_808002FC_chtntbox(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x40:
        func_8080015C_chtntbox(arg0, *(s32 *)&arg2);
        break;
    case 0x3D:
        func_808004F8_chtntbox(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800358_chtntbox.s")
#else
// NONMATCHING: one temp stack slot differs (sp+0x28 vs sp+0x2C)
void func_80800358_chtntbox(Actor *arg0, s32 arg1)
{
    f32 *rot;

    func_80101870(arg0, (void *)arg1);
    if (!arg0->unk7C_12) {
        return;
    }
    func_80101970(arg0);
    func_800DF830(3);
    func_800DF410(_subaddiefade_entrypoint_0(arg0));
    rot = func_801027F4(arg0);
    func_800DE448(arg0->position, rot, arg0->scale * 0.25f, NULL, asset_load(0x6AC));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_808003F0_chtntbox.s")
#else
// NONMATCHING: temp vector base is sp+0x5C instead of sp+0x60 (one slot low)
void func_808003F0_chtntbox(Actor *arg0, f32 *arg1)
{
    s32 handle;
    s32 i;
    f32 sp60[3];

    handle = func_800B53A4(8);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp60, i * 45.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(sp60, arg1);
        func_800BABB8(handle, sp60, arg1, 0.6f, D_80800A3C_chtntbox);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_808004F8_chtntbox.s")
#else
// NONMATCHING: frame 8 bytes smaller (stack slots of floats/pointers shifted), .rodata vs R_ label
void func_808004F8_chtntbox(Actor *arg0)
{
    TntBoxActor *s0;
    f32 scale;
    f32 d;
    f32 t;
    f32 sp30[3];
    f32 *pos;
    f32 *p18;

    s0 = (TntBoxActor *)func_801084B0(0x200, &arg0);
    func_8010D254(s0->unk18);
    s0->pos[1] += 180.0f;
    t = func_80103EAC(arg0);
    pos = s0->pos;
    p18 = s0->unk18;
    scale = ml_max_f(t, func_800EFB8C(pos, p18));
    d = s0->pos[1] - s0->unk18[1];
    if (d <= -scale) {
        d = scale - 10.0f;
    }
    s0->unk48 = func_80102D78((Actor *)s0, p18);
    func_800EEC30(s0->unk28, 45.0f, s0->unk48, sqrtf(scale * scale * 3800.0f / (scale + d)));
    _subaddiefade_entrypoint_9(arg0, (s32 *)sp30);
    _subaddiefade_entrypoint_11((Actor *)s0, (s32 *)sp30);
    _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800A78_chtntbox);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/box/func_80800624_chtntbox.s")
#else
// NONMATCHING: the saved position pointer spills to sp+0x28 instead of sp+0x2C
void func_80800624_chtntbox(Actor *arg0)
{
    f32 delta;
    f32 sp30[3];
    f32 *pos;

    delta = time_getDelta();
    arg0->rotation[0] += 750.0f * delta;
    arg0->rotation[2] += 40.0f * delta;
    func_808007B0_chtntbox(arg0);
    if (func_8010B990(arg0, 0x400007) & 0x20) {
        pos = arg0->position;
        ml_vec3f_copy(sp30, pos);
        sp30[1] += 80.0f;
        func_800BBCB8(sp30, NULL, arg0->scale, 4, D_808008D0_chtntbox);
        func_800BBCB8(sp30, sp30, arg0->scale, 0x10, D_808008F4_chtntbox);
        func_80800824_chtntbox(sp30, 1.0f);
        _subaddieaudioquick_entrypoint_2(arg0, sp30, D_80800938_chtntbox);
        func_800E1610(0, 20.0f, 0.9f, pos);
        func_80018820(0, 2.0f, 0.25f);
        if (func_8010CEF8(arg0, 0xA0)) {
            func_80090494(5, (s32)pos);
        }
        actor_mark_delete(arg0);
    } else if (!func_800BFA1C(arg0->position)) {
        actor_mark_delete(arg0);
    } else {
        *(f32 *)((u8 *)arg0 + 0x2C) += -3800.0f * delta;
    }
}
#endif

void func_808007B0_chtntbox(Actor *arg0)
{
    s32 handle;
    s32 sound;

    handle = func_800BABB8(0, arg0->position, NULL, 1.4f, D_80800A80_chtntbox);
    sound = (func_8001211C() & 1) ? 0x9E3 : 0x9E2;
    func_800BA3FC(handle, sound);
    func_800BA22C(handle, 1);
}

void func_80800824_chtntbox(f32 *arg0, f32 arg1)
{
    s32 handle;

    handle = func_800C8A98();
    func_800C8CB8(handle, arg0);
    func_800C8E84(handle, D_80800AC8_chtntbox);
    func_800C8E54(handle, arg1 * 400.0f, arg1 * 800.0f);
    _chlightfader_entrypoint_1(handle, 1.4f, 5);
}
