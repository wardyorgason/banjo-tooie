#include "common.h"

typedef struct {
    u8 pad0[0x28];
    union {
        f32 f;
        s32 i;
    } unk28;
    f32 unk2C;
} ChBottlesParty;

s32 flag_getValue(s32);
void actor_mark_delete(Actor *);
void func_8010A800(Actor *, s32);
void func_80103140(Actor *, u32, u16);
void func_80101FDC(Actor *, u32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
s32 _subaddiedialog_entrypoint_7(Actor *, f32 *, s32 *);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 func_8010CAC0(f32 *, u32);
s32 timer_reachedZero_dupe(f32 *);
f32 rand_fBounded(f32, f32);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32 *);
void func_800C8E54(s32, f32, f32);
void func_800C8E84(s32, f32 *);
f32 func_800F0F9C(f32, f32);
f32 func_800F3780(f32, s32 *, s32);
void func_80103DFC(Actor *, f32 *);
void func_800F3214(f32 *, f32 *, f32 *, f32);
f32 time_getDelta(void);

void func_80800138_chbottlesparty(Actor *arg0);
void func_80800170_chbottlesparty(Actor *arg0);
void func_8080022C_chbottlesparty(Actor *arg0);

extern f32 D_808004A0_chbottlesparty[];
extern s32 D_808004B0_chbottlesparty[];
extern f32 D_808004CC_chbottlesparty[][3];
extern f32 D_808004FC_chbottlesparty[];
extern s32 D_80800508_chbottlesparty[];

extern ActorData D_80800410_chbottlesparty;
ActorData* chbottlesparty_entrypoint_0()
{
    return &D_80800410_chbottlesparty;
}
extern ActorData D_80800458_chbottlesparty;
ActorData* chbottlesparty_entrypoint_1()
{
    return &D_80800458_chbottlesparty;
}
void func_80800018_chbottlesparty(Actor *arg0)
{
    if (!flag_getValue(0x3B)) {
        actor_mark_delete(arg0);
    } else {
        func_8010A800(arg0, 0);
    }
}

void func_8080005C_chbottlesparty(Actor *arg0)
{
    func_8080022C_chbottlesparty(arg0);
    if (arg0->unk70_10 == 1) {
        func_80800170_chbottlesparty(arg0);
    }
}

s32 func_8080009C_chbottlesparty(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        ((ChBottlesParty *)arg0)->unk28.f = 6.0f;
        func_80101FDC(arg0, 1);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_808004A0_chbottlesparty, arg0->scale);
        break;
    case 0x95:
        func_80800138_chbottlesparty(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800138_chbottlesparty(Actor *arg0)
{
    if (arg0->unk74_7 == 0x32) {
        func_80103140(arg0, 0x653, 0);
    }
}

void func_80800170_chbottlesparty(Actor *arg0)
{
    if (flag_getValue(0x43)) {
        return;
    }
    if (!flag_getValue(0x67C)) {
        _subaddiedialog_entrypoint_7(arg0, arg0->position, D_808004B0_chbottlesparty);
        return;
    }
    if (character_includedInTransformMask(character_getActiveIndex(), 0x601)) {
        if (!func_8010CAC0(arg0->position, 0x1F4)) {
            return;
        }
        if (timer_reachedZero_dupe(&((ChBottlesParty *)arg0)->unk28.f)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x154F, 4, NULL, 0xF);
            func_80101FDC(arg0, 2);
        }
    }
}

void func_8080022C_chbottlesparty(Actor *arg0) 
{
}
void func_80800234_chbottlesparty(Actor *arg0)
{
    if (!flag_getValue(0x3B) || flag_getValue(0x43)) {
        actor_mark_delete(arg0);
        return;
    }
    ((ChBottlesParty *)arg0)->unk2C = rand_fBounded(0.4f, 0.6f);
    arg0->unk58 = rand_fBounded(0.0f, ((ChBottlesParty *)arg0)->unk2C);
    arg0->unk6C_0 = arg0->unk74_7 - 0x32;
    if (arg0->unk6C_0 >= 5) {
        arg0->unk6C_0 = 0;
    }
    ((ChBottlesParty *)arg0)->unk28.i = func_800C8A98();
    func_800C8E54(((ChBottlesParty *)arg0)->unk28.i, arg0->scale * 300.0f, arg0->scale * 600.0f);
    func_800C8CB8(((ChBottlesParty *)arg0)->unk28.i, arg0->position);
}

void func_80800330_chbottlesparty(Actor *arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 pad;
    f32 sp28;

    if (((ChBottlesParty *)arg0)->unk28.i == 0) {
        return;
    }
    sp28 = func_800F3780(func_800F0F9C(arg0->unk58, ((ChBottlesParty *)arg0)->unk2C), D_80800508_chbottlesparty, 3);
    func_80103DFC(arg0, sp30);
    func_800F3214(sp3C, D_808004FC_chbottlesparty, D_808004CC_chbottlesparty[arg0->unk6C_0], sp28);
    func_800C8E84(((ChBottlesParty *)arg0)->unk28.i, sp3C);
    arg0->unk58 += time_getDelta();
}

s32 func_808003E4_chbottlesparty(s32 arg0, s32 arg1, s32 arg2)
{
    return 0;
}
