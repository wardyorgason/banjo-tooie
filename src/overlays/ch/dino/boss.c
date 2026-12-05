#include "ch/dino/boss.h"

extern u32 D_80802A48_chdinoboss;
extern u32 D_80802A2C_chdinoboss;
extern ActorData D_80802B40_chdinoboss;
extern ActorData D_80802B88_chdinoboss;
extern u32 D_80802C40_chdinoboss;
extern u32 D_80802C4C_chdinoboss;
extern u32 D_80802C68_chdinoboss;
extern u32 D_80802C78_chdinoboss;
extern u32 D_80802C88_chdinoboss;
extern u32 D_80802C98_chdinoboss;
extern f32 D_80802CA8_chdinoboss[];
extern u32 D_80802BEC_chdinoboss;
extern u32 D_80802C28_chdinoboss;
extern u32 D_80802C14_chdinoboss;
extern u32 D_80802BF4_chdinoboss;
extern u32 D_80802C34_chdinoboss;
extern u32 D_80802C04_chdinoboss;
extern s32 func_800E15CC(s32, f32, f32);
extern void func_80018820(s32, f32, f32);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
extern s32 _subaddieskeleton_entrypoint_1(Actor*, s32, f32*);
extern f32 ml_vec3f_distance_sq(f32[3], f32[3]);
extern s32 func_80800E2C_chdinoboss(void);
void func_80801ECC_chdinoboss(s32, s32);
void func_80801A44_chdinoboss(Actor*, f32*);

void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
Actor* _subaddiefind_entrypoint_2(s32, s32);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
void func_8010FE14(s32, s32, s32);
f32 func_80102D78(Actor*, f32*);
void func_80102BF8(Actor*, f32, f32, f32);
void func_80800F70_chdinoboss(Actor*, s32);
void func_80800E88_chdinoboss(Actor*, s32);
void func_80800F28_chdinoboss(Actor*, s32);
void func_80801408_chdinoboss(Actor*, s32, s32);
void func_80801900_chdinoboss(Actor*);
void func_80802500_chdinoboss(Actor*);
void func_808015AC_chdinoboss(Actor*);
void func_80801660_chdinoboss(Actor*, f32, f32);
void func_80801AE4_chdinoboss(Actor*);
s32 func_80801C28_chdinoboss(Actor*);
void func_80801CDC_chdinoboss(Actor*);
void func_80801FAC_chdinoboss(Actor*, s32, s32);
void func_8080248C_chdinoboss(Actor*, s32, s32);
void func_8080232C_chdinoboss(Actor*, f32*, f32*);
void func_80802864_chdinoboss(Actor*, s32);

ActorData* chdinoboss_entrypoint_0(void)
{
    return &D_80802B40_chdinoboss;
}


ActorData*chdinoboss_entrypoint_1(void) {
    return &D_80802B88_chdinoboss;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80800018_chdinoboss.s")
#else
// NONMATCHING: sp40[] Prop* array one stack slot high (sp+0x40 vs sp+0x3C); all else identical
void func_80800018_chdinoboss(Actor* arg0)
{
    u8* p;
    Prop* sp40[20];
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    func_80102FDC(arg0, arg0->scale * 1.25f);
    ml_vec3f_copy((f32*)(p + 0x104), arg0->position);
    *(s16*)(p + 0x138) = 0;
    *(s16*)(p + 0x164) = 1;
    flag_setValueFalse(1);
    *(u8*)((u8*)arg0 + 0x5E) = 0x1E;
    *(s16*)(p + 0x11C) = *(u8*)((u8*)arg0 + 0x5E);
    *(s16*)(p + 0x138) = 0;
    func_80109EEC(arg0, 0x40);
    func_80109FE8(arg0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0x1A);
    } else if (func_800D395C()) {
        if (flag_getValue(0x172)) {
            func_8080248C_chdinoboss(arg0, 0xD, 0x30);
            func_80800F70_chdinoboss(arg0, 3);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1801, 6, arg0->position, 0x57);
        } else {
            func_8080248C_chdinoboss(arg0, 0x28, 0x30);
            func_80800F70_chdinoboss(arg0, 2);
        }
    } else if (flag_getValue(0xE5)) {
        func_80101FDC(arg0, 0x14);
        func_80109EEC(arg0, 1);
        if (func_80800E2C_chdinoboss() == 4) {
            func_80101FDC(arg0, 0x18);
        }
    }
    if (!func_800D395C()) {
        if (!_glcutDll_entrypoint_20()) {
            _chintrotext_entrypoint_2(1);
        }
    }
    *(s16*)p = _gccubesearch_entrypoint_9(0x154, sp40, 0x14);
    for (i = 0; i < *(s16*)p; i++) {
        ml_vec3s_to_vec3f((f32*)(p + 4 + i * 12), (s16*)sp40[i]);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80800220_chdinoboss.s")
#else
// NONMATCHING: stack slot layout/frame (128 vs 136), commutative mul.s operand order (25*delta), jump table/R_ rodata labels
void func_808016C0_chdinoboss(Actor*);
void func_808017A0_chdinoboss(Actor*);
void func_808017D0_chdinoboss(Actor*);
void func_80801800_chdinoboss(Actor*);
void func_80801830_chdinoboss(Actor*);
void func_80801860_chdinoboss(Actor*);
void func_808018D0_chdinoboss(Actor*);
void func_80801D08_chdinoboss(Actor*, s32);
void func_80801DC8_chdinoboss(Actor*);
void func_80802540_chdinoboss(Actor*);
f32 func_80801C84_chdinoboss(Actor*);
f32 func_800F2094(f32, f32);
s32 func_801022E4(Actor*);
s32 func_80101E14(Actor*, f32);
s32 func_80101DDC(Actor*);
s32 func_80102CF4(Actor*, f32);
void _subaddiemulti_entrypoint_6(void*, s32);

typedef struct {
    u8 pad[0xAE];
    u16 flags;
} DinoBossD68;

extern DinoBossD68 D_80802A68_chdinoboss;
extern f32 D_80802A20_chdinoboss[];
extern s32 D_80802BD0_chdinoboss[];
extern u32 D_80802A58_chdinoboss;
extern u32 D_80802A34_chdinoboss;

void func_80800220_chdinoboss(Actor* arg0)
{
    u8* p;
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp64;
    s32 sp5C;
    f32 sp58;
    s32 sp50;
    f32 sp40[3];
    f32 sp34[3];
    f32* sp2C;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(1)) {
        func_80801CDC_chdinoboss(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        _subaddieskeleton_entrypoint_2(arg0->unk0, 4, (f32*)(p + 0x110));
        ml_vec3f_clear(sp78);
        sp78[1] = arg0->position[1];
        if (func_8010C9B0(sp78, 0x6D6)) {
            if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                func_8010D254(sp6C);
                if (sp6C[2] < 1000.0f) {
                    if (flag_getValue(0x172)) {
                        func_8080248C_chdinoboss(arg0, 0xD, 0x30);
                        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1801, 6, arg0->position, 0x57);
                        func_80800F70_chdinoboss(arg0, 3);
                    } else {
                        func_8080248C_chdinoboss(arg0, 0x28, 0x30);
                        func_80800F70_chdinoboss(arg0, 2);
                    }
                    event_sendToActorsOfType(0x461, 8, 0);
                }
            }
        }
        func_808016C0_chdinoboss(arg0);
        break;
    case 2:
    case 3:
        _subaddieskeleton_entrypoint_2(arg0->unk0, 4, (f32*)(p + 0x110));
        func_808016C0_chdinoboss(arg0);
        break;
    case 4:
        func_808016C0_chdinoboss(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_800FDC28(6);
            func_80800F70_chdinoboss(arg0, 5);
        }
        break;
    case 5:
        func_808017A0_chdinoboss(arg0);
        if (func_80101DDC(arg0)) {
            func_80800F70_chdinoboss(arg0, 6);
        }
        break;
    case 6:
        if (!flag_getValue(0x6AD)) {
            func_80802500_chdinoboss(arg0);
            func_80800F70_chdinoboss(arg0, 7);
            *(s32*)(p + 0x120) = func_80801C28_chdinoboss(arg0);
            flag_setValueTrue(0x172);
            _gcfrontend_entrypoint_9(0x27);
        }
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        func_80801D08_chdinoboss(arg0, 2);
        func_808017D0_chdinoboss(arg0);
        break;
    case 7:
        func_80801D08_chdinoboss(arg0, 2);
        func_808017D0_chdinoboss(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_80800F70_chdinoboss(arg0, 8);
        }
        break;
    case 8:
        func_80801D08_chdinoboss(arg0, 2);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A34_chdinoboss, 0.65f);
        if (func_80101E14(arg0, 0.7f)) {
            func_80108B04(arg0, 1);
        }
        if (func_80101DDC(arg0)) {
            if (*(s32*)(p + 0x120) > 0) {
                func_80800F70_chdinoboss(arg0, 7);
                arg0->unk58 = func_80801C84_chdinoboss(arg0);
            } else {
                func_80800F70_chdinoboss(arg0, 9);
            }
        }
        break;
    case 9:
        func_80801D08_chdinoboss(arg0, 2);
        func_808017D0_chdinoboss(arg0);
        if (_subaddiefind_entrypoint_2(0x398, 0) == NULL) {
            if (timer_reachedZero(&arg0->unk58)) {
                func_80800F70_chdinoboss(arg0, 0xA);
                arg0->unk58 = 12.0f;
            }
        }
        break;
    case 10:
        *(f32*)(p + 0x130) = ml_normalizeAngle_f(time_getDelta() * 16.0f + *(f32*)(p + 0x130));
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        func_80801D08_chdinoboss(arg0, 1);
        func_80801800_chdinoboss(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            if (*(s16*)(p + 0x11E) == 0) {
                func_80800F70_chdinoboss(arg0, 7);
                *(s32*)(p + 0x120) = func_80801C28_chdinoboss(arg0);
            } else {
                func_80800F70_chdinoboss(arg0, 0xB);
            }
        }
        break;
    case 0xB:
        func_80801D08_chdinoboss(arg0, 0);
        func_808017D0_chdinoboss(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_80800F70_chdinoboss(arg0, 0xC);
        }
        break;
    case 0xC:
        func_80801D08_chdinoboss(arg0, 0);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A34_chdinoboss, 0.65f);
        if (func_80101E14(arg0, 0.7f)) {
            func_80108B04(arg0, 1);
        }
        if (func_80101DDC(arg0)) {
            if (*(s32*)(p + 0x120) > 0) {
                func_80800F70_chdinoboss(arg0, 0xC);
                arg0->unk58 = rand_fBounded(0.5f, 1.0f);
            } else {
                func_80800F70_chdinoboss(arg0, 0xD);
            }
        }
        break;
    case 0xD:
        sp5C = timer_reachedZero(&arg0->unk58);
        sp64 = ml_map_f(arg0->unk58, 0.0f, 4.0f, -70.0f, 0.0f);
        func_80801660_chdinoboss(arg0, sp64, ml_map_f(arg0->unk58, 0.0f, 4.0f, 6500.0f, 0.0f));
        func_80801D08_chdinoboss(arg0, 0);
        func_808017D0_chdinoboss(arg0);
        if (sp5C) {
            func_80800F70_chdinoboss(arg0, 0xE);
            flag_setValueTrue(0);
        }
        break;
    case 0xE:
        func_80801D08_chdinoboss(arg0, 0);
        if (_subaddiefind_entrypoint_2(0x399, 0) == NULL) {
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                func_80800F70_chdinoboss(arg0, 0xF);
                flag_setValueFalse(0);
            }
        }
        break;
    case 0xF:
        sp50 = timer_reachedZero(&arg0->unk58);
        sp58 = ml_map_f(arg0->unk58, 0.0f, 4.0f, 0.0f, -70.0f);
        func_80801660_chdinoboss(arg0, sp58, ml_map_f(arg0->unk58, 0.0f, 4.0f, 0.0f, 6500.0f));
        func_80801D08_chdinoboss(arg0, 0);
        func_808017D0_chdinoboss(arg0);
        if (sp50) {
            func_80800F70_chdinoboss(arg0, 7);
            *(s32*)(p + 0x120) = func_80801C28_chdinoboss(arg0);
        }
        break;
    case 0x10:
        *(f32*)(p + 0x130) = func_800F1F38(*(f32*)(p + 0x130), *(f32*)(p + 0x124), time_getDelta() * 25.0f);
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        func_80801D08_chdinoboss(arg0, 0);
        func_80801830_chdinoboss(arg0);
        if (func_800F2094(*(f32*)(p + 0x130), *(f32*)(p + 0x124)) < 1.5f) {
            if (func_80102CF4(arg0, 4.0f)) {
                arg0->rotation[1] = arg0->unk54;
                func_80800F70_chdinoboss(arg0, 0x11);
                func_8080248C_chdinoboss(arg0, 0xA, 0x30);
            }
        }
        break;
    case 0x11:
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A2C_chdinoboss, 0.35f)) {
            func_800E15CC(0, 30.0f, 0.9f);
            func_80018820(0, 2.0f, 0.45f);
        }
        if (func_80101DDC(arg0)) {
            func_80800F70_chdinoboss(arg0, 0x12);
        }
        break;
    case 0x12:
        if (timer_reachedZero(&arg0->unk58)) {
            if (func_800D395C()) {
                func_80802500_chdinoboss(arg0);
                _gcfrontend_entrypoint_10();
            } else {
                func_80800F70_chdinoboss(arg0, 0x13);
            }
        }
        func_80801860_chdinoboss(arg0);
        break;
    case 0x13:
        func_80801860_chdinoboss(arg0);
        if (!func_800C9510()) {
            D_80802A68_chdinoboss.flags |= 0x200;
            func_80800F70_chdinoboss(arg0, 0x15);
            D_80802A68_chdinoboss.flags &= 0xFDFF;
            func_8080248C_chdinoboss(arg0, 0x13, 0x20);
            sp2C = arg0->position;
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17B6, 0xE, sp2C, 0x57);
            ml_vec3f_clear(sp40);
            sp40[1] = func_800F1DF4(D_80802A20_chdinoboss, sp2C);
            func_800907C0(D_80802A20_chdinoboss);
            func_800906DC(sp40);
            func_800C964C(4);
        }
        break;
    case 0x14:
        if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80802BD0_chdinoboss)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 0x27, 0x20);
        }
        func_808018D0_chdinoboss(arg0);
        func_80802540_chdinoboss(arg0);
        break;
    case 0x15:
        func_808018D0_chdinoboss(arg0);
        func_80802540_chdinoboss(arg0);
        break;
    case 0x16:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A58_chdinoboss, 0.45f);
        if (func_80101DDC(arg0)) {
            if (*(s16*)(p + 0x11E) == 3) {
                func_80800F70_chdinoboss(arg0, 0xB);
            } else {
                func_80800F70_chdinoboss(arg0, 0xA);
            }
        }
        break;
    case 0x17:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A58_chdinoboss, 0.45f);
        if (func_80101DDC(arg0)) {
            func_80800F70_chdinoboss(arg0, 0x10);
        }
        break;
    case 0x18:
        func_80802540_chdinoboss(arg0);
        func_808016C0_chdinoboss(arg0);
        break;
    case 0x19:
        func_80801D08_chdinoboss(arg0, 0);
        func_808017D0_chdinoboss(arg0);
        break;
    case 0x1A:
        func_808016C0_chdinoboss(arg0);
        break;
    }
    func_80801DC8_chdinoboss(arg0);
    v = func_801022E4(arg0);
    if ((v != 0x163 && v != 0x1C1 && v != 0x1F7) || func_800D395C()) {
        ml_vec3f_clear(sp34);
        _subaddiemulti_entrypoint_6(sp34, 0x4A3AEB90);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80800C50_chdinoboss.s")
#else
// NONMATCHING: li v0,0xB scheduled into a delay slot; jump table label
s32 func_80800C50_chdinoboss(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    default:
        return 0;
    case 0x3F:
        func_80800E88_chdinoboss(arg0, arg2);
        return 1;
    case 0x40:
        func_80800F28_chdinoboss(arg0, arg2);
        return 1;
    case 0xB:
        switch (arg2) {
        case 0xB:
            func_80802500_chdinoboss(arg0);
            _glcutDll_entrypoint_6(0x112, 0x33);
            return 4;
        case 0x28:
            func_8080248C_chdinoboss(arg0, 1, 0x30);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17B3, 6, arg0->position, 0x57);
            func_80800F70_chdinoboss(arg0, 3);
            return 4;
        }
        return 3;
    case 0x2E:
        func_80801408_chdinoboss(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x31:
        func_8080248C_chdinoboss(arg0, 0x1B, 0x30);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17DF, 6, arg0->position, 0x57);
        return 1;
    case 0x3D:
        func_80801900_chdinoboss(arg0);
        return 1;
    case 0x96:
        if (func_800D395C() == 0) {
            return 0;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x4E, arg0->position, 0x57);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        func_80800F70_chdinoboss(arg0, 0x19);
        return 1;
    }
}
#endif

s32 func_80800E2C_chdinoboss(void) {
    s32 ret = 0;
    s32 v = flag_getMultipleValue(0x175, 4);

    if (v & 1) {
        ret = 1;
    }
    if (v & 2) {
        ret++;
    }
    if (v & 4) {
        ret++;
    }
    if (v & 8) {
        ret++;
    }
    return ret;
}

void func_80800E88_chdinoboss(Actor* arg0, s32 arg1) {
    s16* p = actor_getAdditionalMem(arg0, 0);

    if (flag_getValue(0xE5) == 0) {
        if (arg0->unk70_10 == 0xA) {
            p[0x11E / 2]++;
            if (p[0x11E / 2] == 3) {
                func_80109FE8(arg0, 0);
            }
            if (arg0->unk70_10 != 0x16) {
                func_80800F70_chdinoboss(arg0, 0x16);
            }
        }
    }
}

void func_80800F28_chdinoboss(Actor* arg0, s32 arg1) {
    if (flag_getValue(0xE5) == 0) {
        func_80800F70_chdinoboss(arg0, 0x17);
        func_8080248C_chdinoboss(arg0, 0x2A, 0x438);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80800F70_chdinoboss.s")
#else
// NONMATCHING: only temp register numbers and rodata/jump table labels differ
void func_80800F70_chdinoboss(Actor* arg0, s32 arg1) {
    u8* p;
    s32 var48;
    s32 var44;
    f32 sp30[3];
    f32 sp3C;
    f32* q;

    p = actor_getAdditionalMem(arg0, 0);
    var48 = 0;
    var44 = 0;
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 3:
        func_800FDC28(1);
        break;
    case 4:
        func_8080248C_chdinoboss(arg0, 4, 0x30);
        break;
    case 5:
        flag_setValueTrue(1);
        break;
    case 6:
        if (flag_getValue(0x172) == 0) {
            _chintrotext_entrypoint_1(0x18B9, 1, 1, 0);
        }
        func_808015AC_chdinoboss(arg0);
        break;
    case 7:
        *(f32*)(p + 0x12C) = 30.0f;
        *(f32*)(p + 0x134) = 2500.0f;
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        arg0->unk58 = rand_fBounded(2.0f, 4.0f);
        var48 = 1;
        break;
    case 8:
        *(s32*)(p + 0x120) = *(s32*)(p + 0x120) - 1;
        var48 = 1;
        break;
    case 9:
        arg0->unk58 = 0.7f;
        *(s16*)(p + 0x11E) = 0;
        var48 = 1;
        break;
    case 0xA:
        *(f32*)(p + 0x12C) = 40.0f;
        *(f32*)(p + 0x134) = 3500.0f;
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        if (*(u8*)(p + 0x12A) == 0) {
            *(u8*)(p + 0x12A) = 1;
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17FC, 0x44, arg0->position, 0x57);
        }
        func_80109FE8(arg0, 1);
        *(s16*)(p + 0x11C) = *(u8*)((u8*)arg0 + 0x5E);
        break;
    case 0xB:
        *(f32*)(p + 0x12C) = 30.0f;
        *(f32*)(p + 0x134) = 2500.0f;
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        func_80109FE8(arg0, 0);
        arg0->unk58 = rand_fBounded(1.0f, 2.0f);
        *(s16*)(p + 2) = func_80801C28_chdinoboss(arg0);
        *(s32*)(p + 0x120) = *(s16*)(p + 2);
        func_80801AE4_chdinoboss(arg0);
        var48 = 1;
        var44 = 1;
        break;
    case 0xC:
        if ((s32)(*(u32*)(p + 0x128) << 1) >= 0) {
            *(u8*)(p + 0x128) |= 0x40;
            if (func_800C064C() == 0x17FC) {
                func_800C067C(0x17FC);
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17B4, 0x44, arg0->position, 0x57);
        }
        *(s32*)(p + 0x120) = *(s32*)(p + 0x120) - 1;
        var48 = 1;
        var44 = 1;
        break;
    case 0xD:
        *(f32*)(p + 0x12C) = 40.0f;
        *(f32*)(p + 0x134) = 3500.0f;
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        arg0->unk58 = 4.0f;
        var48 = 2;
        var44 = 1;
        break;
    case 0xE:
        *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFFE;
        arg0->unk58 = 2.0f;
        break;
    case 0xF:
        if ((s32)(*(u32*)(p + 0x128) << 4) >= 0) {
            *(u8*)(p + 0x128) |= 0x8;
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1802, 0x44, arg0->position, 0x57);
        }
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        arg0->unk58 = 4.0f;
        var48 = 3;
        var44 = 1;
        break;
    case 0x17:
        ml_vec3f_clear(sp30);
        q = (f32*)(p + 0x110);
        func_800F18FC(q, sp30, &sp3C);
        *(f32*)(p + 0x12C) = ml_normalizeAngle_f(-sp3C);
        *(f32*)(p + 0x134) = ml_vec3f_magnitude(q);
        *(f32*)(p + 0x124) = ml_absNormalizeAngle_f(*(f32*)(p + 0x124));
        func_80801660_chdinoboss(arg0, 0.0f, 0.0f);
        func_80109EEC(arg0, 1);
        func_80109FE8(arg0, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17B5, 0x44, arg0->position, 0x57);
        flag_setValueTrue(0xE5);
        flag_setValueFalse(1);
        func_800FDC28(0);
        *(u8*)((u8*)arg0 + 0x5E) = 0;
        func_80801CDC_chdinoboss(arg0);
        break;
    case 0x10:
        var44 = 1;
        break;
    case 0x11:
        ml_vec3f_copy(arg0->position, (f32*)(p + 0x104));
        break;
    case 0x12:
        arg0->unk58 = 10.0f;
        break;
    case 0x13:
        func_800C964C(3);
        break;
    case 0x14:
    case 0x15:
    case 0x16:
    default:
        break;
    }
    func_80801FAC_chdinoboss(arg0, var48, var44);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80801408_chdinoboss.s")
#else
// NONMATCHING: only the jump table label / .rodata position differs
void func_80801408_chdinoboss(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x17B3:
    case 0x1801:
        func_80800F70_chdinoboss(arg0, 4);
        arg0->unk58 = 0.75f;
        break;
    case 0x17B4:
    case 0x17B5:
    case 0x17FC:
        break;
    case 0x17B6:
        collectable_spawnItem(0x2C, 1, NULL, 1, NULL);
        func_8080248C_chdinoboss(arg0, 0xB, 0x10);
        func_80800F70_chdinoboss(arg0, 0x14);
        event_sendToActorsOfType(0x461, 7, 0);
        event_sendToActorsOfType(0x469, 7, 0);
        break;
    case 0x17B7:
    case 0x120B:
        func_80800F70_chdinoboss(arg0, 0x14);
        _capod_entrypoint_14();
        break;
    case 0x17DF:
        collectable_spawnItem(0x2F, 1, NULL, 1, NULL);
        func_8080248C_chdinoboss(arg0, 0x22, 0x10);
        func_80102424(arg0, 0x18);
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    default:
        if (flag_getValue(0xE5) != 0) {
            func_80800F70_chdinoboss(arg0, 0x14);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_808015AC_chdinoboss.s")
#else
// NONMATCHING: temp register numbers only ($t8/$t9, $t0/$t1)
void func_808015AC_chdinoboss(Actor* arg0) {
    u8* p = actor_getAdditionalMem(arg0, 0);
    f32 unk38;
    f32 vec[3];
    f32 rot;
    f32* pos;

    if ((*(u32*)(p + 0x128) >> 0x1F) != 0) {
        return;
    }
    *(u8*)(p + 0x128) |= 0x80;
    pos = arg0->position;
    ml_vec3f_copy(pos, (f32*)(p + 0x110));
    ml_vec3f_clear(vec);
    func_800F18FC(pos, vec, &unk38);
    rot = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f);
    *(f32*)(p + 0x130) = rot;
    *(f32*)(p + 0x124) = rot;
    *(f32*)(p + 0x12C) = ml_absNormalizeAngle_f(-unk38);
    *(f32*)(p + 0x134) = ml_vec3f_magnitude(pos);
}
#endif

void func_80801660_chdinoboss(Actor* arg0, f32 arg1, f32 arg2) {
    u8* p = actor_getAdditionalMem(arg0, 0);

    func_800EEC30(arg0->position, *(f32*)(p + 0x12C) + arg1, *(f32*)(p + 0x130), *(f32*)(p + 0x134) + arg2);
}

void func_808016C0_chdinoboss(Actor* arg0)
{
    f32* pos;

    pos = arg0->position;
    if (_subaddieaudioquick_entrypoint_3(arg0, pos, &D_80802A2C_chdinoboss, 0.94f)) {
        func_800E15CC(0, 30.0f, 0.9f);
        func_80018820(0, 1.0f, 0.3f);
    }
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80802BEC_chdinoboss, &D_80802C28_chdinoboss);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80802A48_chdinoboss, &D_80802C14_chdinoboss);
    _subaddieaudioquick_entrypoint_4(arg0, pos, &D_80802BF4_chdinoboss, &D_80802C34_chdinoboss);
    _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80802C04_chdinoboss, 0.07f);
}

void func_808017A0_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80802A48_chdinoboss, &D_80802C40_chdinoboss);
}

void func_808017D0_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80802A48_chdinoboss, &D_80802C4C_chdinoboss);
}

void func_80801800_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A48_chdinoboss, 0.23f);
}

void func_80801830_chdinoboss(Actor* arg0) 
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A48_chdinoboss, 0.28f);
}

void func_80801860_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802A2C_chdinoboss, 0.8f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802C68_chdinoboss, 0.65f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80802C78_chdinoboss, &D_80802C88_chdinoboss);
}


void func_808018D0_chdinoboss(Actor* arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80802C98_chdinoboss, 0.1f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80801900_chdinoboss.s")
#else
// NONMATCHING: commutative addu operand order (v1,t0 vs t0,v1) and temp register numbers only
void func_80801900_chdinoboss(Actor* arg0)
{
    u8* p;
    Actor* actor;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp28[2];

    p = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 8) {
        func_80801A44_chdinoboss(arg0, sp30);
    } else {
        ml_vec3f_copy(sp30, (f32*)(p + 4 + *(s16*)(p + 0xF4 + *(s32*)(p + 0x120) * 2) * 12));
    }
    _subaddieskeleton_entrypoint_1(arg0, 5, sp3C);
    func_800F18FC(sp3C, sp30, sp28);
    actor = func_80108528(0x398, sp3C, (s32)sp28[1], &arg0);
    func_80102FDC(actor, rand_fBounded(2.0f, 4.0f));
    ml_getdiff_vec3f((f32*)((u8*)actor + 0x28), sp30, sp3C);
    ml_vec3f_set_length((f32*)((u8*)actor + 0x28), 3500.0f);
    if (arg0->unk70_10 == 8) {
        *(u8*)((u8*)actor + 0x65) &= 0xFFEF;
    } else {
        *(u8*)((u8*)actor + 0x65) |= 0x10;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80801A44_chdinoboss.s")
#else
// NONMATCHING: one stack slot (+0x28 vs +0x2C) for the sp28 vec
void func_80801A44_chdinoboss(Actor* arg0, f32* arg1) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_8010D09C(character_getActiveIndex(), sp28, 1.0f);
    ml_vec3f_copy(sp34, sp28);
    sp34[1] += 400.0f;
    sp28[0] -= 350.0f;
    if (func_800C6A7C(sp34, sp28, sp1C, arg0->unk14)) {
        ml_vec3f_copy(arg1, sp28);
    } else {
        func_8010D254(arg1);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80801AE4_chdinoboss.s")
#else
// NONMATCHING: sp58 stack slot (0x68 vs 0x58) and 160000.0f comes from .rodata instead of R_80802A14
void func_80801AE4_chdinoboss(Actor* arg0)
{
    u8* p;
    f32 sp58[3];
    s32 i;
    s32 j;
    s32 r;
    s32 flag;

    p = actor_getAdditionalMem(arg0, 0);
    func_8010D254(sp58);
    for (i = 0; i < *(s16*)(p + 2); i++) {
        *(s16*)(p + 0xF4 + i * 2) = -1;
        do {
            r = rand_iBounded(0, *(s16*)p);
            flag = 1;
            for (j = i - 1; j >= 0; j--) {
                if (r == *(s16*)(p + 0xF4 + j * 2)) {
                    flag = 0;
                    break;
                }
            }
            if (flag) {
                if (160000.0f < ml_vec3f_distance_sq(sp58, (f32*)(p + 4 + r * 12))) {
                    *(s16*)(p + 0xF4 + i * 2) = r;
                } else {
                    flag = 0;
                }
            }
        } while (!flag);
    }
}
#endif

s32 func_80801C28_chdinoboss(Actor* arg0) {
    s32 v = *(u8*)((u8*)arg0 + 0x5E);

    if (v < 7) {
        return 6;
    }
    if (v < 0xD) {
        return 5;
    }
    if (v < 0x13) {
        return 4;
    }
    if (v < 0x19) {
        return 3;
    }
    return 2;
}

f32 func_80801C84_chdinoboss(Actor* arg0) {
    return ml_map_f(*(u8*)((u8*)arg0 + 0x5E), 0.0f, 30.0f, 0.3f, 1.8f);
}

void func_80801CDC_chdinoboss(Actor* arg0) 
{
    func_800D2498(0xC8U, arg0->unk5C[2], 0U);
}

void func_80801D08_chdinoboss(Actor* arg0, s32 arg1) {
    f32 sp24[3];

    switch (arg1) {
    case 0:
        ml_vec3f_clear(sp24);
        arg0->unk54 = func_80102D78(arg0, sp24);
        break;
    case 1:
        ml_vec3f_clear(sp24);
        arg0->unk54 = func_80102D78(arg0, sp24) - 90.0f;
        break;
    case 2:
        func_8010D254(sp24);
        arg0->unk54 = func_80102D78(arg0, sp24);
        break;
    }
    func_80102BF8(arg0, 0.1f, 0.05f, 120.0f);
}

void func_80801DC8_chdinoboss(Actor* arg0) {
    u8* p = actor_getAdditionalMem(arg0, 0);
    f32 sp30[3];
    f32 sp24[3];

    switch (*(s16*)(p + 0x138)) {
    case 0:
        break;
    case 1:
        activePlayer_getCoords(sp30);
        func_800EEC30(sp24, 60.0f, *(f32*)(p + 0x160), 2800.0f);
        func_800EF934(sp24, sp24, arg0->rotation[1]);
        ml_vec3f_add(sp24, arg0->position);
        func_8080232C_chdinoboss(arg0, sp24, sp30);
        break;
    case 2:
    case 3:
        func_8080232C_chdinoboss(arg0, (f32*)(p + 0x16C), arg0->position);
        break;
    }
}

void func_80801E90_chdinoboss(s32 arg0, s32 arg1)
{
    func_8010FFB0(func_800F5EF8(character_getActiveIndex()), arg0, arg1);
}

void func_80801ECC_chdinoboss(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i) != 0) {
            func_8010FE14(func_800F5EF8(i), arg0, arg1);
        }
    }
}

void func_80801F44_chdinoboss(s32 arg0) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_800F6438(i) != 0) {
            func_8010F9C0((void*)func_800F5EF8(i), arg0);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_80801FAC_chdinoboss.s")
#else
// NONMATCHING: frame 0x80 vs 0x78; dir2 address spilled/CSE'd in case 0 instead of re-materialised
void func_80801FAC_chdinoboss(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 coords[3];
    s32 moved;
    s32 active;
    f32 other[3];
    f32 dir[3];
    f32 dir2[3];
    f32 f38;
    f32 f30;
    f32* p148;
    f32 yaw;
    s32 st;
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    moved = 0;
    active = 1;
    if (*(s16*)(p + 0x13A) != 0 && arg2 == 0) {
        func_80090708(0);
        *(s16*)(p + 0x13A) = 0;
    }
    if (*(s16*)(p + 0x13A) == 0 && arg2 != 0) {
        func_80090708(2);
        *(s16*)(p + 0x13A) = 1;
    }
    p148 = (f32*)(p + 0x148);
    if (arg1 == *(s16*)(p + 0x138)) {
        return;
    }
    func_80801E90_chdinoboss((s32)(p + 0x148), (s32)(p + 0x154));
    switch (*(s16*)(p + 0x138)) {
        case 0:
            func_800F7B9C(character_getActiveIndex(), 0x93);
            break;
        case 1:
        case 2:
        case 3:
            break;
    }
    switch (arg1) {
        case 0:
            activePlayer_getCoords(coords);
            func_80801E90_chdinoboss((s32)other, (s32)dir2);
            ml_getdiff_vec3f(dir, other, coords);
            ml_vec3f_set_length(dir, 600.0f);
            ml_vec3f_add(coords, dir);
            func_80801ECC_chdinoboss((s32)coords, (s32)dir2);
            func_80801F44_chdinoboss(2);
            active = 0;
            break;
        case 1:
            func_80801F44_chdinoboss(6);
            f30 = func_80102D78(arg0, p148);
            if (func_800F1EA4(arg0->position, &f38) == 0) {
                f38 = arg0->rotation[1];
            }
            if (func_800F1DCC(f30, f38) > 0.0f) {
                *(f32*)(p + 0x160) = -100.0f;
            } else {
                *(f32*)(p + 0x160) = 100.0f;
            }
            if (*(s16*)(p + 0x164) != 0) {
                active = 0;
                *(s16*)(p + 0x164) = 0;
            }
            st = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
            if (st == 0xB || st == 0xC) {
                moved = 1;
            }
            break;
        case 2:
            func_80801F44_chdinoboss(6);
            *(f32*)(p + 0x168) = 0.0f;
            if (rand_percentChance(0.5f)) {
                yaw = -35.0f;
            } else {
                yaw = 35.0f;
            }
            yaw = ml_normalizeAngle_f(arg0->rotation[1] + yaw);
            ml_vec3f_getVecFromYaw((f32*)(p + 0x16C), yaw, 6000.0f);
            ml_vec3f_add((f32*)(p + 0x16C), arg0->position);
            moved = 1;
            active = 0;
            break;
        case 3:
            func_80801F44_chdinoboss(6);
            moved = 1;
            active = 0;
            break;
    }
    if (moved != 0 && *(s16*)(p + 0x13C) == 0) {
        _glcutDll_entrypoint_6(map_getCurrent(), 0x79);
        func_800C52F4(0, 2);
        *(s16*)(p + 0x13C) = 1;
    }
    if (moved == 0 && *(s16*)(p + 0x13C) != 0) {
        _glcutDll_entrypoint_17();
        func_800C53EC(0, 2);
        *(s16*)(p + 0x13C) = 0;
    }
    *(s16*)(p + 0x138) = arg1;
    if (active != 0) {
        *(s16*)(p + 0x13E) = 1;
        *(f32*)(p + 0x144) = 1.0f;
        *(f32*)(p + 0x140) = 1.0f;
    } else {
        *(s16*)(p + 0x13E) = 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_8080232C_chdinoboss.s")
#else
// NONMATCHING: r spill slot (sp+0x4C vs sp+0x44) and $f10/$f16 swapped; same calls and constants
void func_8080232C_chdinoboss(Actor* arg0, f32* arg1, f32* arg2)
{
    u8* p;
    f32 out[3];
    f32 dir[3];
    f32 ang2[2];
    f32 ang1[2];
    f32 m1;
    f32 mag;
    f32 t;
    s32 r;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    if (*(s16*)(p + 0x13E) != 0) {
        r = timer_reachedZero((f32*)(p + 0x140));
        t = func_800F12D4(*(f32*)(p + 0x140), 0.0f, *(f32*)(p + 0x144), 1.0f, 0.0f);
        func_800F1A88((f32*)(p + 0x148), ang2);
        func_800F1A88(arg1, ang1);
        m1 = ml_vec3f_magnitude((f32*)(p + 0x148));
        mag = (ml_vec3f_magnitude(arg1) - m1) * t + m1;
        for (i = 0; i < 2; i++) {
            ang1[i] = func_800F1DCC(ang1[i], ang2[i]) * t + ang2[i];
        }
        func_800EEBF0(dir, ang1, mag);
        func_800A516C(out, arg2, dir);
        func_80801ECC_chdinoboss((s32)dir, (s32)out);
        if (r) {
            *(s16*)(p + 0x13E) = 0;
        }
    } else {
        func_800A516C(out, arg2, arg1);
        func_80801ECC_chdinoboss((s32)arg1, (s32)out);
    }
}
#endif

void func_8080248C_chdinoboss(Actor* arg0, s32 arg1, s32 arg2) {
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (p[0x12B] != 0) {
        _capod_entrypoint_14();
        arg2 |= 0x2000;
    }
    _capod_entrypoint_13(arg0->unk0, NULL, arg1, arg2);
    p[0x12B] = 1;
}

void func_80802500_chdinoboss(Actor* arg0) {
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (p[0x12B] != 0) {
        _capod_entrypoint_14();
    }
    p[0x12B] = 0;
}

void func_80802540_chdinoboss(Actor* arg0) {
    f32 sp1C[3];

    func_800F4F34(character_getActiveIndex(), arg0->position, 500.0f, 500.0f);
    if (_subaddieskeleton_entrypoint_0(arg0, 6, sp1C) != 0) {
        func_800F4F34(character_getActiveIndex(), sp1C, 0.0f, 300.0f);
    }
    if (_subaddieskeleton_entrypoint_0(arg0, 0x14, sp1C) != 0) {
        func_800F4F34(character_getActiveIndex(), sp1C, 0.0f, 300.0f);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_808025E8_chdinoboss.s")
#else
// NONMATCHING: branch-likely vs plain branch; original has an extra unreachable store of ret=0
void func_808025E8_chdinoboss(Actor* arg0) {
    MapId map = map_getCurrent();
    s32 ret = 1;

    *(s32*)((u8*)arg0 + 0x28) = -1;
    if (_glcutDll_entrypoint_19(0x33) != 0) {
        ret = 0;
    } else if (flag_getValue(0xE5) != 0) {
        if (map == 0x112) {
            if (_subaddiefind_entrypoint_2(0x234, 0) == NULL) {
                func_80108B04(arg0, 0);
                ret = 0;
            }
        }
    }
    if (ret) {
        actor_mark_delete(arg0);
    }
}
#endif

void func_80802684_chdinoboss(Actor* arg0) {
    if (timer_reachedZero(&arg0->unk58) && *(s32*)((u8*)arg0 + 0x28) == 0x1D) {
        func_80108B04(arg0, 0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/boss/func_808026D0_chdinoboss.s")
#else
// NONMATCHING: inner switch block/compare order, register picks, and 0.8f from .rodata not R_80802A1C
s32 func_808026D0_chdinoboss(Actor* arg0, s32 arg1, s32 arg2) {
    s32 map;

    switch (arg1) {
        case 0xB:
            switch (arg2) {
                case 4:
                    _glcutDll_entrypoint_17();
                    *(s32*)((u8*)arg0 + 0x28) = -1;
                    return 2;
                case 0x1D:
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(arg0->unk0, NULL, 0x25, 0x2820);
                    *(s32*)((u8*)arg0 + 0x28) = 0x25;
                    return 4;
                case 0x25:
                    _glcutDll_entrypoint_24(0x115, 0x113, 0x33);
                    *(s32*)((u8*)arg0 + 0x28) = -1;
                    return 2;
            }
            return 2;
        case 0x3D:
            func_80802864_chdinoboss(arg0, arg2);
            return 1;
        case 0x49:
            map = map_getCurrent();
            if (arg2 != 0x33) {
                return 0;
            }
            switch (map) {
                case 0x112:
                    *(s32*)((u8*)arg0 + 0x28) = 0x1D;
                    *(f32*)((u8*)arg0 + 0x58) = 0.8f;
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x17FB, 0x44, NULL, 0x57);
                    _capod_entrypoint_13(arg0->unk0, NULL, 0x1D, 0x2820);
                    return 1;
                case 0x115:
                    *(s32*)((u8*)arg0 + 0x28) = 4;
                    _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x2820);
                    return 1;
            }
            return 1;
    }
    return 0;
}
#endif

void func_80802864_chdinoboss(Actor* arg0, s32 arg1) {
    Actor* actor;

    if (arg1 != 0) {
        return;
    }
    actor = func_80108528(0x234, D_80802CA8_chdinoboss, 0x5A, &arg0);
    func_80102FDC(actor, 0.8f);
    if (_glcutDll_entrypoint_19(0x33) != 0) {
        _chappearfx_entrypoint_1(actor, 0x22, 2, 1.0f);
    } else {
        actor_mark_delete(arg0);
    }
}
