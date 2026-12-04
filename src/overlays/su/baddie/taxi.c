#include "common.h"
#include "su/baddieDll.h"
#include "su/baddiefade.h"
#include "core2/1EC8070.h"
#include "core2/1EC3810.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"
#include "core2/1EE5DF0.h"
#include "core2/1ECB0F0.h"
#include "core2/1E691A0.h"
#include "core2/1ECB9F0.h"
#include "core2/1EC8070.h"
#include "core2/1EDB4D0.h"
#include "su/baddieDll.h"

void *func_8010410C(void);
void func_800CB6B4(s32, f32 *, s32, s32);
void func_800DFF64(Actor *, s32, f32 *);
void func_801078DC(Actor *, void *);
s32 func_800CB4D0(s32, void *, s32);
void func_800CB764(s32, f32 *, s32, s32, s32);
void func_800CB70C(s32);

extern s16 D_80800DB4_subaddietaxi[];
extern s32 D_80800D50_subaddietaxi[];
extern s32 D_80800D74_subaddietaxi[];

typedef struct {
    u8 pad0[0x20];
    s16 unk20;
} Unk80800B74_subaddietaxi;

typedef struct {
    u8 pad0[0x34];
    f32 unk34;
} Unk80800AC4_subaddietaxi;

typedef struct {
    u8 pad0[0x14];
    u32 unk14;
    u8 pad18[0x30];
    s32 unk48;
    u8 pad4C[0x2A];
    u16 unk76;
} Unk80800C00_subaddietaxi;

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} Unk80800000_subaddietaxi;

void func_80102424(Actor *, s32);

void subaddietaxi_entrypoint_0(Actor *arg0, s32 arg1, f32 *arg2, s32 arg3) {
    Unk80800000_subaddietaxi *p;

    p = func_8010410C();
    if (arg3 >= 0) {
        func_80102424(arg0, arg3);
    }
    ml_vec3f_copy(p->unk0, arg0->position);
    ml_vec3f_copy(p->unkC, arg2);
    p->unk18 = arg0->scale;
    arg0->scale = 0.05f;
    p->unk1C = 0.5f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_1.s")
#else
// NONMATCHING: frame 8 bytes large, sp3C slot +12, pi literal in .rodata not R_ label, ret in $v1
typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} TaxiMem;

s32 func_800CB518(s32);
void func_800CB698(s32, s32);
s32 timer_reachedZero(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 func_8001395C(f32);
void func_80104580(Actor *);
void ml_vec3f_clear(f32 *);
s32 func_800E1610(s32, f32, f32, f32 *);
void func_80800C00_subaddietaxi(Actor *);

s32 subaddietaxi_entrypoint_1(Actor *arg0, s32 arg1) {
    TaxiMem *mem;
    f32 sp3C;
    f32 *pos;
    s32 flags;
    s32 ret;

    mem = func_8010410C();
    flags = func_800CB518(arg1);
    func_800CB698(arg1, 6);
    if (mem->unk1C == 0.0f) {
        return 1;
    }
    if (flags & 1) {
        _fxsparkle_entrypoint_1(arg0->position, 0xB);
    }
    pos = arg0->position;
    timer_reachedZero(&mem->unk1C);
    sp3C = ml_map_f(mem->unk1C, 0.0f, 0.5f, 0, 1.0f);
    arg0->scale = ml_mapNormal_f(sp3C, mem->unk18, 0.05f);
    func_800EFE50(arg0->position, mem->unkC, mem->unk0, sp3C);
    arg0->position[1] += func_8001395C(sp3C * 3.1415927f) * 200.0f;
    func_80104580(arg0);
    ret = 0;
    if (mem->unk1C == 0.0f) {
        mem->unk18 = mem->unk1C;
        ml_vec3f_clear(mem->unk0);
        ml_vec3f_clear(mem->unkC);
        if (flags & 4) {
            func_800E1610(0, 20.0f, 0.9f, pos);
        }
        if (flags & 2) {
            func_80800C00_subaddietaxi(arg0);
        }
        ret = 1;
    }
    return ret;
}
#endif

s32 func_8008FCC8(s32);
s32 func_800905C4(s32, s32);

s32 func_80800220_subaddietaxi(Actor *arg0, f32 arg1) {
    f32 sp24[3];
    f32 yaw;
    f32 temp;

    func_8010D254(sp24);
    temp = func_800F1DF4(sp24, arg0->position);
    yaw = func_80090010();
    return mlAbsF(func_800F1DCC(yaw, temp)) < arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_2.s")
#else
// NONMATCHING: register numbers only (t7/t8/t9 vs v1/a0/t7)
s32 func_800CB3E0(s32);

s32 subaddietaxi_entrypoint_2(Actor *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = func_800CB3E0(arg1);
    if (var_v0 != 1 && var_v0 != 5) {
        return 0;
    }
    if (!func_80800220_subaddietaxi(arg0, 90.0f)) {
        return 0;
    }
    if (_subaddiefade_entrypoint_0(arg0) < 0x78) {
        return 0;
    }
    return func_8008FCC8(arg0->unk0) == 0x13 && func_800905C4(arg0->unk0, arg1) != 0;
}
#endif

void subaddietaxi_entrypoint_3(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_4.s")
#else
// NONMATCHING: stack slot of locals (sp34/sp44) and jtbl label
s32 func_800CB3E0(s32);
f32 func_800CB3FC(s32, f32 *, s32 *);
void func_800CB534(s32, f32 *, f32);

void subaddietaxi_entrypoint_4(void) {
    s32 map = map_getCurrent();
    s32 i;
    f32 sp44[4];
    s32 sp34;
    f32 ret;

    for (i = 1; i < 16; i++) {
        switch (func_800CB3E0(i)) {
        case 1:
            ret = func_800CB3FC(i, sp44, &sp34);
            if (sp34 == map) {
                func_800CB534(i, sp44, ret);
            }
            break;
        case 5:
            func_800CB70C(i);
            func_800CB698(i, 1);
            ret = func_800CB3FC(i, sp44, &sp34);
            if (sp34 == map) {
                func_800CB534(i, sp44, ret);
            }
            break;
        case 6:
            ret = func_800CB3FC(i, sp44, &sp34);
            if (sp34 == map) {
                func_800CB534(i, sp44, ret);
            }
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        default:
            break;
        }
    }
}
#endif

f32 func_800CB45C(s32, f32 *, s32 *, s32 *);
void func_800CB698(s32, s32);
extern s32 D_80800D5C_subaddietaxi[];

s32 subaddietaxi_entrypoint_5(Actor *arg0, s32 arg1) {
    s32 sp3C;
    s32 sp38;
    f32 sp2C[3];
    f32 sp28;
    s32 ret;

    ret = 0;
    sp28 = func_800CB45C(arg1, sp2C, &sp3C, &sp38);
    if (map_getCurrent() == sp3C) {
        arg0->rotation[1] = sp28;
        ml_vec3f_copy(arg0->position, sp2C);
        arg0->unk74_7 = sp38;
        ret = 1;
        _subaddiefade_entrypoint_2(arg0);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D5C_subaddietaxi);
    } else {
        actor_mark_delete(arg0);
    }
    func_800CB698(arg1, 1);
    func_800CB70C(arg1);
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_6.s")
#else
// NONMATCHING: the float read back from the home slot lands in $f12 instead of $f0
typedef struct {
    f32 v;
} SubaddietaxiF32Arg;

void subaddietaxi_entrypoint_6(Actor *arg0, SubaddietaxiF32Arg arg1) {
    f32 sp1C[3];

    ml_vec3f_assign_value(sp1C, arg1.v, arg1.v, arg1.v);
    func_800DFF64(arg0, 0x12, sp1C);
}
#endif

typedef struct {
    f32 unk0[3];
    u8 padC[0xC];
    f32 unk18;
} Unk8080057C_subaddietaxi;

Actor *func_80106790(Unk80132ED0 *);
AnimCtrl *func_80104248(Actor *);
void func_8008AEE4(AnimCtrl *, s32);
void func_8008AF04(AnimCtrl *, s32);
void _subaddiefade_entrypoint_1(Actor *, s32);
extern void _subaddietaxi_entrypoint_6();

void subaddietaxi_entrypoint_7(Unk80132ED0 *arg0) {
    Actor *self;
    Unk8080057C_subaddietaxi *p;
    AnimCtrl *anim;
    f32 one;

    self = func_80106790(arg0);
    p = func_8010410C();
    anim = func_80104248(self);
    ml_vec3f_copy(p->unk0, self->position);
    p->unk18 = self->scale;
    func_8008AEE4(anim, (s32)_subaddietaxi_entrypoint_6);
    one = 1.0f;
    func_8008AF04(anim, *(s32 *)&one);
    _subaddiefade_entrypoint_1(self, 0xFF);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_8.s")
#else
// NONMATCHING: 0.45f literal lands in .rodata not R_ label; 1.0f/arg3 hoisted out of both branches
typedef struct {
    f32 unk0[3];
    u8 padC[0xC];
    f32 unk18;
} Unk80800604_subaddietaxi;

s32 func_800CB518(s32);
void func_800EFE50(f32 *, f32 *, f32 *, f32);
void _fxsparkle_entrypoint_1(f32 *, u32);

void subaddietaxi_entrypoint_8(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, s32 arg4) {
    Actor *self;
    Unk80800604_subaddietaxi *mem;
    f32 r;

    self = func_80106790((Unk80132ED0 *)arg0);
    mem = func_8010410C();
    if (func_800CB518(arg4) & 1) {
        _fxsparkle_entrypoint_1(self->position, 0xB);
    }
    func_800EFE50(self->position, arg1, mem->unk0, arg2);
    self->scale = ml_map_f(arg3, 0.0f, 1.0f, 0.01f, mem->unk18);
    if (arg3 > 0.45f) {
        r = 1.0f / arg3;
    } else {
        r = ml_map_f(arg3, 0.0f, 0.45f, 0.01f, 1.0f / arg3);
    }
    func_8008AF04(func_80104248(self), *(s32 *)&r);
}
#endif

void subaddietaxi_entrypoint_9(Actor *arg0, s32 arg1) {
    if (arg0->unk64_17) {
        return;
    }
    func_800CB6B4(arg1, arg0->position, ((Unk80800C00_subaddietaxi *)arg0)->unk48, map_getCurrent());
}

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x8];
    f32 unk28[3];
    f32 unk34;
    f32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
} Unk8080075C_subaddietaxi;

void subaddietaxi_entrypoint_10(Actor *arg0, s32 arg1, s32 arg2) {
    void *p;
    Unk8080075C_subaddietaxi *self;

    self = (Unk8080075C_subaddietaxi *)arg0;
    p = func_8010410C();
    if (arg2 >= 0) {
        func_80102424(arg0, arg2);
    }
    self->unk34 = -6800.0f;
    ml_vec3f_getVecFromYaw(self->unk28, self->unk48, 300.0f);
    self->unk28[1] = 1800.0f;
    self->unk18 = 8.0f;
    self->unk1C = self->unk38;
    self->unk38 = 0.05f;
    _subaddieDll_entrypoint_4(arg0, 1);
    ((Unk80800B74_subaddietaxi *)p)->unk20 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_11.s")
#else
// NONMATCHING: every stack slot differs (mem 88 vs 92, sp40 76 vs 64, sp3C 72 vs 60, sp34 72 vs 52); status word kept in a register
typedef struct {
    u8 pad0[4];
    f32 position[3];
    u8 pad10[4];
    s32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x14];
    f32 unk34;
    f32 scale;
} TaxiActor;

s32 func_8010B990(Actor *, s32);
void func_8010AA54(f32 *);
s32 func_800F1884(f32 *, f32 *);
f32 func_800F2094(f32, f32);
s32 func_800C696C(f32 *, f32, f32, s32, f32 *);
void func_80800C00_subaddietaxi(Actor *);
extern s32 D_80800D68_subaddietaxi;

s32 subaddietaxi_entrypoint_11(Actor *arg0, s32 arg1) {
    TaxiActor *self;
    void *mem;
    f32 sp40[3];
    f32 sp3C;
    f32 sp34;
    s32 fade;
    s32 r;
    s32 flags;
    s32 r2;

    self = (TaxiActor *)arg0;
    mem = func_8010410C();
    func_800CB698(arg1, 5);
    timer_reachedZero(&self->unk18);
    if (self->unk34 != 0.0f) {
        flags = func_800CB518(arg1);
        if (flags & 1) {
            _fxsparkle_entrypoint_1(self->position, 0xB);
        }
        r2 = func_8010B990(arg0, 0x204024);
        if ((r2 & 0x28) != 0) {
            if (r2 & 0x20) {
                func_8010AA54(sp40);
                r = r2 & 8;
                if (func_800F1884(sp40, &sp3C) != 0) {
                    if (func_800F2094(sp3C, 90.0f) < 45.0f) {
                        r = (r2 & 8) + 1;
                    }
                } else if (sp40[1] > 0.0f) {
                    r = (r2 & 8) + 1;
                }
            } else {
                r = r2 & 8;
            }
            if (r != 0) {
                ml_vec3f_clear((f32 *)((u8 *)self + 0x28));
                self->unk34 = 0.0f;
                if (func_800C696C(self->position, 50.0f, -50.0f, self->unk14, &sp34) != 0) {
                    if (self->position[1] < sp34) {
                        self->position[1] = sp34;
                    }
                }
                if (flags & 4) {
                    func_800E1610(0, 20.0f, 0.9f, self->position);
                }
                if (flags & 2) {
                    func_80800C00_subaddietaxi(arg0);
                }
            }
        }
    }
    fade = _subaddiefade_entrypoint_0(arg0);
    _subaddiefade_entrypoint_1(arg0, (s32)ml_map_f(self->unk18, 0.0f, 1.0f, 0.0f, 255.0f));
    self->scale = ml_map_f(self->unk18, 8.0f, self->unk1C, 0.05f, 7.7f);
    if (fade == 0xFF && _subaddiefade_entrypoint_0(arg0) != 0xFF) {
        _subaddieaudioquick_entrypoint_2(arg0, self->position, &D_80800D68_subaddietaxi);
    }
    if (_subaddiefade_entrypoint_0(arg0) != 0xFF) {
        func_801078DC(arg0, (u8 *)mem + 0x20);
    }
    r = 0;
    if (self->unk18 == 0.0f || self->position[1] < -30000.0f) {
        _subaddieDll_entrypoint_4(arg0, 0);
        r = 1;
    }
    return r;
}
#endif


s32 subaddietaxi_entrypoint_12(Actor *arg0, s32 arg1) {
    return ((Unk80800AC4_subaddietaxi *)arg0)->unk34 == 0.0f;
}

s32 subaddietaxi_entrypoint_13(Actor *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s32 ret;
    Unk80800C00_subaddietaxi *self = (Unk80800C00_subaddietaxi *)arg0;

    ret = func_800CB4D0(arg1, (void *)arg2, arg3);
    if (ret) {
        func_800CB764(arg1, arg0->position, self->unk48, map_getCurrent(), (u32)self->unk76 >> 7);
        func_800CB70C(arg1);
    }
    ((Actor *)self)->unk14 = 0x420021;
    return ret;
}

void subaddietaxi_entrypoint_14(Actor *arg0, s32 arg1) {
    ((Unk80800B74_subaddietaxi *)func_8010410C())->unk20 = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

s32 subaddietaxi_entrypoint_15(Actor *arg0, s32 arg1) {
    func_801078DC(arg0, (u8 *)func_8010410C() + 0x20);
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
        _subaddieDll_entrypoint_4(arg0, 0);
        return 1;
    }
    return 0;
}

void func_80800C00_subaddietaxi(Actor *arg0) {
    func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, &D_80800D74_subaddietaxi);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800D50_subaddietaxi);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/subaddietaxi_entrypoint_16.s")
#else
// NONMATCHING: missing the home store of a0 (sw a0,56(sp)); everything else matches
s16 func_80800CF0_subaddietaxi(s32);
Actor *func_80108474(u32, f32 *, s32);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Unk80800C54_Vec;

typedef struct {
    s32 val;
    s32 id;
    f32 yaw;
    f32 pos[3];
} Unk80800C54_subaddietaxi;

void subaddietaxi_entrypoint_16(s32 arg0, Unk80800C54_Vec arg1, f32 arg4, s32 arg5) {
    Actor *actor;
    Unk80800C54_subaddietaxi s;

    s.id = arg0;
    s.pos[0] = arg1.x;
    s.pos[1] = arg1.y;
    s.pos[2] = arg1.z;
    s.yaw = arg4;
    s.val = arg5;
    actor = func_80108474(func_80800CF0_subaddietaxi(arg0), s.pos, (s32)s.yaw);
    actor->unk74_7 = s.val;
    event_sendToActor(actor, 0x44, s.id);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/taxi/func_80800CF0_subaddietaxi.s")
