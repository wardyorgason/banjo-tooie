#include "common.h"

extern f32 D_8080124C_chmayafarmer[];
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern void _gcdialogcamera_entrypoint_4(f32*);
extern void _gcdialogcamera_entrypoint_5(f32*);
extern void _gcdialogcamera_entrypoint_8(void);

/* ---- prototypes needed by this unit ---- */
f32* func_800CC63C(s32, s32);
s32 func_800CC338(f32*, s32, s32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
void ml_translateAngleDist(f32*, f32, f32);
void func_800EEC30(f32*, f32, f32, f32);
f32 rand_fBounded(f32, f32);
s32 collectable_isSpawned(s32, s32);
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
s32 func_80101E14(Actor*, f32);
void _suexpression_entrypoint_12(void*, f32, f32);
extern u32 D_80801210_chmayafarmer;
extern u32 D_80801220_chmayafarmer;
void func_80800B9C_chmayafarmer(Actor*);
s32 func_80800C58_chmayafarmer(Actor*);

void func_80800000_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 8, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk6C_0 = 2;
        _gcdialogcamera_entrypoint_3(D_8080124C_chmayafarmer, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_808000B0_chmayafarmer(Actor* arg0, s32 arg1, s32 arg2, Unk80132ED0* arg3)
{
    switch (arg0->unk6C_0) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 8, arg2);
    case 2:
        arg0->unk6C_0 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

extern void _capod_entrypoint_3(u32);

void func_80800138_chmayafarmer(Actor* arg0)
{
    if (arg0->unk6C_0 != 0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80800180_chmayafarmer.s")
#else
// NONMATCHING: register choice and one spill slot differ; same loads/stores/call
void func_80800180_chmayafarmer(Actor* arg0, u32 arg1, u32 arg2)
{
    u32 a2 = arg2 | 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, a2, arg0->position, 0x2A);
    *(u8*)((u8*)arg0 + 0x74) |= 0x40;
}
#endif

extern void func_80102424(Actor*, s32);
extern void func_800FC660(s32);

void func_808001CC_chmayafarmer(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    if (arg0->unk70_10 == 4) {
        func_800FC660(0x10);
        func_80800180_chmayafarmer(arg0, 0xF07, 0xB);
        arg0->unk58 = 0.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80800228_chmayafarmer.s")
#else
// NONMATCHING: unoptimised original (every arg/local spilled, frame 0x30 vs 0x38), block order and
// jump-table in .rodata instead of jtbl_80801120_chmayafarmer; same calls in the same order
extern f32 D_8080125C_chmayafarmer[];
extern f32 D_8080126C_chmayafarmer[];
extern void func_800C01A8(s16, s32);
extern s32 func_800C07F4(void);
extern s32 func_800CBC3C(f32*);
extern void func_800CD08C(s32, f32*);
extern void func_80108B04(Actor*, u32);

s32 func_80800228_chmayafarmer(Actor* arg0, s32 arg1, s16 arg2)
{
    void* add;
    s32 count;
    s32 i;
    s32 node;
    s32 angle;
    Actor* actor;
    u16 v;

    if (arg1 < 0x12) {
        if (arg1 == 0xB) {
            if (arg2 == 4) {
                func_80800138_chmayafarmer(arg0);
                return 4;
            }
            if (arg2 == 0xF) {
                func_80800000_chmayafarmer(arg0, 2, 1);
                return 4;
            }
            return 3;
        }
        if (arg1 == 0x11) {
            if ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10 == 1) {
                func_808001CC_chmayafarmer(arg0, 3);
            }
            return 1;
        }
        return 0;
    }
    if (arg1 < 0x53) {
        switch (arg1 - 0x2E) {
        case 0:
            *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
            if (arg2 == 0xF06) {
                func_80800138_chmayafarmer(arg0);
            } else if (arg2 == 0xF07) {
                func_800C01A8(0x64, 0);
                func_808000B0_chmayafarmer(arg0, 4, 0x2010, arg0->unk0);
                collectable_spawnItem(4, 1, NULL, 1, NULL);
            }
            break;
        case 1:
            if (arg2 == 0xF06) {
                if (!func_800C07F4()) {
                    flag_setValueTrue(5);
                }
            }
            break;
        case 0x24:
            _gcdialogcamera_entrypoint_3(D_8080125C_chmayafarmer, *(f32*)((u8*)arg0 + 0x38));
            break;
        case 0x12:
            v = *(u16*)((u8*)arg0 + 0x76);
            *(u16*)((u8*)arg0 + 0x76) = (((u32)v >> 7) - 1 << 7) | (v & 0x7F);
            if ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7 <= 0) {
                func_808001CC_chmayafarmer(arg0, 4);
            }
            break;
        case 0x0F:
            node = func_800CBC3C(D_8080126C_chmayafarmer);
            count = (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
            if (count >= 9) {
                *(u16*)((u8*)arg0 + 0x76) = (*(u16*)((u8*)arg0 + 0x76) & 0x7F) | 0x400;
                count = (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
            }
            for (i = 0; i < count; i++) {
                func_800CD08C(node, D_8080126C_chmayafarmer);
                angle = (s32)rand_fBounded(0.0f, 360.0f);
                actor = func_80108528(0x2F8, D_8080126C_chmayafarmer, angle, &arg0);
                actor->unk3C = arg0->unk0;
            }
            break;
        default:
            return 0;
        }
        return 1;
    }
    if (arg1 == 0x95) {
        _suexpression_entrypoint_7(arg0, 1, 0x2A);
        add = actor_getAdditionalMem(arg0, 1);
        _suexpression_entrypoint_12(add, 80.0f, 30.0f);
        func_80108B04(arg0, 0);
        return 1;
    }
    return 0;
}
#endif

void func_80800520_chmayafarmer(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80800540_chmayafarmer.s")
#else
// NONMATCHING: temp register numbers (t1 vs t2 ...) and 0.9f from .rodata instead of R_ label
void func_80800540_chmayafarmer(Actor* arg0)
{
    f32 sp34[3];
    void* add;

    func_8010D254(sp34);
    if (!(arg0->unk64_19) && (sp34[1] < 2000.0f)) {
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        return;
    }
    *(u8*)((u8*)arg0 + 0x65) |= 1;
    add = actor_getAdditionalMem(arg0, 1);
    _suexpression_entrypoint_10(add, arg0->unk0, 0);
    _sudeflect_entrypoint_1(arg0->position, 140.0f, 0.0f, 110.0f, 0xE);
    if (!(arg0->unk74_30)) {
        if (activePlayer_includedInTransformMask(1) && !collectable_isSpawned(4, 1)) {
            if (_subaddiedialog_entrypoint_3(arg0->position, (s32)arg0->rotation[1], 0x15E, 0x46, 6)) {
                if (!func_800DA9E4(0x4D, 1)) {
                    func_80800000_chmayafarmer(arg0, 2, 0);
                    func_80800180_chmayafarmer(arg0, 0xF06, 0xB);
                }
            } else if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], 0x15E, 0x46, 6)) {
                func_80800180_chmayafarmer(arg0, 0xF08, 0xB);
            }
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        if ((s32)arg0->unk74_7 > 0) {
            break;
        }
        func_808001CC_chmayafarmer(arg0, 4);
        break;
    case 3:
        arg0->unk54 *= 0.9f;
        if (func_80101E14(arg0, 0.06f) || func_80101E14(arg0, 0.8f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_80801210_chmayafarmer);
        }
        if (func_80101E14(arg0, 0.999f)) {
            add = actor_getAdditionalMem(arg0, 1);
            _suexpression_entrypoint_12(add, 80.0f, 30.0f);
            if ((s32)arg0->unk74_7 <= 0) {
                func_808001CC_chmayafarmer(arg0, 4);
            } else {
                func_808001CC_chmayafarmer(arg0, 1);
            }
        }
        break;
    case 4:
        arg0->unk58 += 1.0f;
        if (120.0f < arg0->unk58) {
            func_808001CC_chmayafarmer(arg0, 5);
        }
        if (func_80101E14(arg0, 0.75f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_80801220_chmayafarmer);
        }
        break;
    case 5:
        if (func_80101E14(arg0, 0.75f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_80801220_chmayafarmer);
        }
        break;
    }
}
#endif

extern s32 collectable_isSpawned(s32, s32);
extern s32 _glcutDll_entrypoint_20();

void func_8080085C_chmayafarmer(Actor* arg0)
{
    arg0->scale = 0.375f;
    if (collectable_isSpawned(4, 1)) {
        arg0->unk74_7 = 0;
        func_808001CC_chmayafarmer(arg0, 5);
    }
    if (_glcutDll_entrypoint_20()) {
        arg0->unk74_7 = 0;
        func_808001CC_chmayafarmer(arg0, 5);
        arg0->unk64_19 = 1;
    }
}

extern ActorData D_80801278_chmayafarmer;
ActorData* chmayafarmer_entrypoint_0()
{
    return &D_80801278_chmayafarmer;
}
extern u32 D_80801230_chmayafarmer;
extern void func_800EC398(Unk80132ED0*, f32*);
extern f32 func_800F1DF4(f32[3], f32[3]);
extern void func_800EFCD8(f32[3], f32, f32);
extern s32 func_8010114C(Unk80132ED0*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_808008F8_chmayafarmer.s")
#else
// NONMATCHING: one stack slot is 32(sp) instead of 36(sp); all else identical
s32 func_808008F8_chmayafarmer(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    f32 vec[3];
    s32 ret;

    if (arg1 == 0x40) {
        func_800EC398(arg2, vec);
        func_800EFCD8((f32*)&arg0->actorData[4], func_800F1DF4(vec, arg0->position), 25.0f);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_80801230_chmayafarmer);
        func_80102424(arg0, 3);
        actor_disableCollision(arg0);
        func_8010114C(arg0->unk3C, arg1, (s32)arg2);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif


extern u32 D_8080123C_chmayafarmer;
int position_isWithinRangeOf(f32*, f32, f32[3]);
void _chbadshad_entrypoint_1(Actor*, f32*, f32);
void func_808010DC_chmayafarmer(Actor*);
void func_80801040_chmayafarmer(Actor*);
void func_80800D60_chmayafarmer(Actor* arg0, Actor* arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_808009A0_chmayafarmer.s")
#else
// NONMATCHING: stack slot offsets, temp registers, 1.4f from .rodata instead of R_ label
void func_808009A0_chmayafarmer(Actor* arg0)
{
    f32 sp38[3];
    f32 shadow[3];
    Actor* sp44;
    s32 state;

    func_8010D254(sp38);
    if (sp38[1] < 2000.0f) {
        state = arg0->unk70_10;
        if (state == 1 || state == 2) {
            func_808010DC_chmayafarmer(arg0);
        }
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        return;
    }
    *(u8*)((u8*)arg0 + 0x65) |= 1;
    sp44 = func_80106790(arg0->unk3C);
    if (position_isWithinRangeOf(arg0->position, 500.0f, (f32*)((u8*)sp44 + 4))) {
        func_8010114C(arg0->unk3C, 0x11, 0);
    }
    switch (arg0->unk70_10) {
    case 1:
    case 2:
        if (func_800DA9E4(5, 0)) {
            func_808000B0_chmayafarmer(sp44, 0xF, 0x418, arg0->unk0);
        }
        func_80800D60_chmayafarmer(arg0, sp44);
        ml_vec3f_add(arg0->position, (f32*)&arg0->actorData[4]);
        func_808010DC_chmayafarmer(arg0);
        break;
    case 3:
        if (arg0->unk58 < arg0->position[1]) {
            func_80801040_chmayafarmer(arg0);
            func_808010DC_chmayafarmer(arg0);
        } else {
            ((f32*)arg0->actorData)[5] = 0.0f;
            ml_vec3f_add(arg0->position, (f32*)&arg0->actorData[4]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)&D_8080123C_chmayafarmer);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        if (func_80101E14(arg0, 0.75f)) {
            _subaddiefade_entrypoint_3(arg0);
        }
        break;
    }
    ml_vec3f_copy(shadow, arg0->position);
    shadow[1] = 2608.0f;
    _chbadshad_entrypoint_1(arg0, shadow, arg0->scale * 1.4f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80800B9C_chmayafarmer.s")
#else
// NONMATCHING: frame 0x38 vs 0x28, spill slots and f-register choices differ; floats land in .rodata not R_808011BC/1C0
void func_80800B9C_chmayafarmer(Actor* arg0)
{
    f32 ang;
    f32* node;

    node = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    ml_vec3f_copy(arg0->position, node);
    ang = rand_fBounded(0.0f, 360.0f);
    ml_translateAngleDist(arg0->position, ang, rand_fBounded((f32)*(s16*)((u8*)node + 0xC) * 0.3f, (f32)*(s16*)((u8*)node + 0xC)));
    arg0->unk58 = 2605.0f;
    arg0->scale = 0.5f;
}
#endif

typedef struct {
    /* 0x72 */ u16 pad0 : 6;
    /* 0x72 */ u16 unk70_4 : 6;
    /* 0x72 */ u16 pad2 : 4;
} ChMayafarmerStateBits;

s32 func_80800C58_chmayafarmer(Actor* arg0)
{
    f32 sp24[3];
    s32 ret;

    func_800EEC30(sp24, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp24, arg0->position);
    if (sp24[1] < arg0->unk58 + 250.0f) {
        return 0;
    }
    ret = func_800CC338(sp24, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (ret != -1) {
        ((ChMayafarmerStateBits*)((u8*)arg0 + 0x72))->unk70_4 = ret + 1;
        return 1;
    }
    return 0;
}

void func_80800D18_chmayafarmer(Actor* arg0)
{
    u32 f = *(u32*)((u8*)arg0 + 0x70);
    ml_vec3f_copy((f32*)arg0->actorData, func_800CC63C((f >> 25) - 1, ((f << 22) >> 26) - 1));
}

s32 func_80102CF4(Actor*, f32);
s32 func_80102D4C(Actor*, f32);
f32 rand_f(void);
void func_800EF4E4(f32[3], f32, f32, f32, f32, f32);
f32 func_800F1828(f32*, f32*);
f32 func_800F1DF4(f32[3], f32[3]);
void func_80102424(Actor*, s32);
void func_80102B6C(Actor*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80800D60_chmayafarmer.s")
#else
// NONMATCHING: instruction scheduling of 0.0f/2.0f stores, and float literals from .rodata instead of R_ labels
void func_80800D60_chmayafarmer(Actor* arg0, Actor* arg1)
{
    switch (arg0->unk70_10) {
    case 1:
        if (((f32*)arg0->actorData)[3] < 8.0f) {
            ((f32*)arg0->actorData)[3] = ((f32*)arg0->actorData)[3] + 1.0f;
        }
        if (func_80800C58_chmayafarmer(arg0) == 0) {
            func_80800D18_chmayafarmer(arg0);
            func_80102424(arg0, 2);
        }
        if (rand_f() < 0.05f) {
            arg0->unk50 = rand_fBounded(-25.0f, 25.0f);
        }
        if (rand_f() < 0.05f) {
            arg0->unk54 += rand_fBounded(-90.0f, 90.0f);
        }
        break;
    case 2:
        if (func_80800C58_chmayafarmer(arg0) != 0) {
            func_80102424(arg0, 1);
        }
        if (((f32*)arg0->actorData)[3] > 6.0f) {
            ((f32*)arg0->actorData)[3] = ((f32*)arg0->actorData)[3] - 2.0f;
        }
        arg0->unk54 = func_800F1DF4(arg0->position, (f32*)arg0->actorData);
        arg0->unk50 = -func_800F1828(arg0->position, (f32*)arg0->actorData);
        break;
    }
    if (func_80102CF4(arg0, 16.0f) == 0) {
        if (arg0->rotation[1] < arg0->unk54) {
            if (arg0->rotation[2] < 15.0f) {
                arg0->rotation[2] = arg0->rotation[2] + 1.0f;
            }
        } else {
            if (arg0->rotation[2] > -15.0f) {
                arg0->rotation[2] = arg0->rotation[2] - 1.0f;
            }
        }
    } else {
        arg0->rotation[2] = arg0->rotation[2] * 0.75f;
    }
    if (arg1->unk6C_0 == 1) {
        ((f32*)arg0->actorData)[3] = 2.0f;
        arg0->rotation[0] = 0.0f;
        arg0->rotation[1] += arg0->rotation[2] * 0.02f;
    } else {
        if (func_80102D4C(arg0, 2.0f) == 0) {
            func_80102B6C(arg0, 2.0f);
        }
        arg0->rotation[1] += arg0->rotation[2] * 0.2f;
    }
    func_800EF4E4((f32*)&arg0->actorData[4], arg0->rotation[0], arg0->rotation[1], 0.0f, 0.0f, ((f32*)arg0->actorData)[3]);
}
#endif

extern s32 func_80102EC8(Actor*, f32*, f32*);
extern s32 func_80102CF4(Actor*, f32);
extern void func_80102B2C(Actor*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mayafarmer/func_80801040_chmayafarmer.s")
#else
// NONMATCHING: pointer temp kept in a3 where the original uses a2; same instructions otherwise
void func_80801040_chmayafarmer(Actor* arg0)
{
    if (func_80102EC8(arg0, arg0->position, arg0->position) == 0) {
        ((f32*)arg0->actorData)[4] = 0.0f;
        ((f32*)arg0->actorData)[6] = 0.0f;
    }
    ml_vec3f_add(arg0->position, (f32*)&arg0->actorData[4]);
    ((f32*)arg0->actorData)[5] -= 5.0f;
    if (arg0->position[1] < arg0->unk58) {
        arg0->position[1] = arg0->unk58;
    }
    if (func_80102CF4(arg0, 6.0f) == 0) {
        func_80102B2C(arg0, 4.0f);
    }
}
#endif

extern u32 D_808012E8_chmayafarmer;

void func_808010DC_chmayafarmer(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_808012E8_chmayafarmer);
}

extern ActorData D_808012FC_chmayafarmer;
ActorData* chmayafarmer_entrypoint_1()
{
    return &D_808012FC_chmayafarmer;
}
