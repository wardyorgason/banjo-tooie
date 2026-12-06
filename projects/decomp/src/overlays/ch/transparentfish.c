#include "ch/transparentfish.h"

/* ---- prototypes needed by this unit ---- */
void* func_800CC63C(s32, s32);
void func_80102924(Actor*, f32);
void func_80102950(Actor*, f32);
s32 func_80102CCC(Actor*);
f32 func_80102D78(Actor*, f32*);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 _subaddieDll_entrypoint_11(Actor*, s32, s32);
f32 _subaddiejoy_entrypoint_3(Actor*);
void func_80102BAC(Actor*, f32, f32, f32);
s32 func_8010BA80(Actor*, s32, s32);
s32 _subaddiesect_entrypoint_1(Actor*);
s32 func_80800EE0_chtransparentfish(s32);
s32 func_80800E10_chtransparentfish(s32);
void func_80800B60_chtransparentfish(void);
s32 func_8080078C_chtransparentfish(Actor*, s32, s32);
s32 _subaddielink_entrypoint_3(s32*);
s32 collectable_isCollected(s32, s32);
Unk80132ED0* func_800D10D4(s32, s32, f32*, s32, Unk80132ED0*);
Actor* func_80106790(Unk80132ED0*);
void func_80102424(Actor*, s32);
s32 func_80107070(Actor*, s32);
Actor* func_80108474(u32, f32*, s32);
void func_80108B04(Actor*, u32);
s32 _subaddiesect_entrypoint_0(Actor*, s32, u32);
u32 character_getActiveIndex(void);
s32 func_800F52B8(s32, s32);
s32 func_800F690C(s32);
f32 func_80103EAC(Actor*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
s32 func_80101E14(Actor*, f32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA994(s32, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_80101CDC(Actor*, f32);
void func_80102C58(Actor*, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 func_800F1DCC(f32, f32);
f32 func_800F0DC0(f32, f32);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
void func_80800AC4_chtransparentfish(Actor*, s32, s32);
void func_80800000_chtransparentfish(Actor*);
void func_80800204_chtransparentfish(Actor*);
extern s32 D_80801050_chtransparentfish[];
void func_80101870(Actor*);
s32 func_80104130();
void func_800DBEFC(void*, s32, f32*);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} TransparentFishTbl;
extern TransparentFishTbl D_80800FB4_chtransparentfish[];
extern TransparentFishTbl D_80800FB8_chtransparentfish[];
extern TransparentFishTbl D_80800FBC_chtransparentfish[];
typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} TransparentFishNode;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800000_chtransparentfish.s")
#else
// NONMATCHING: register numbers (f6/f8), mul.s operand order, R_80800F60/64 floats land in .rodata
void func_80800000_chtransparentfish(Actor* arg0) {
    f32 temp;
    s32 flag;
    TransparentFishNode* node;

    node = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (node->unk4 + (f32)node->unkE <= arg0->position[1]) {
        flag = 1;
        func_80102950(arg0, 355.0f);
    } else if (arg0->position[1] <= node->unk4 - (f32)node->unkE) {
        flag = 1;
        func_80102950(arg0, 5.0f);
    } else {
        flag = 0;
    }
    if (_subaddieDll_entrypoint_11(arg0, (s32)arg0->unk54, (s32)(arg0->scale * 3.0f * *(f32*)((u8*)arg0 + 0x24))) == 0) {
        func_80102924(arg0, func_80102D78(arg0, (f32*)node));
        arg0->unk58 = rand_fBounded(1.0f, 3.0f);
    } else {
        arg0->unk58 -= time_getDelta();
        if (arg0->unk58 <= 0.0f) {
            arg0->unk58 = rand_fBounded(1.0f, 3.0f);
            *(f32*)((u8*)arg0 + 0x34) = rand_fBounded(105.0f, 150.0f);
            if (flag == 0) {
                func_80102950(arg0, rand_fBounded(-8.333333f, 8.333333f));
            }
            temp = rand_fBounded(-35.0f, 35.0f);
            if (func_80102CCC(arg0)) {
                func_80102924(arg0, arg0->rotation[1] + temp);
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800204_chtransparentfish.s")
#else
// NONMATCHING: 0.5f args CSE'd via f12/mfc1 instead of lui a1/a2; .rodata vs R_80800F68 label; mul.s scheduling
void func_80800204_chtransparentfish(Actor* arg0) {
    f32 temp;

    temp = _subaddiejoy_entrypoint_3(arg0) * 300.0f;
    func_80102BAC(arg0, 0.5f, 0.5f, 5.0f);
    if (*(f32*)((u8*)arg0 + 0x24) <= temp) {
        *(f32*)((u8*)arg0 + 0x24) = temp;
    } else {
        *(f32*)((u8*)arg0 + 0x24) = *(f32*)((u8*)arg0 + 0x24) - *(f32*)((u8*)arg0 + 0x24) * 0.02f;
        if (*(f32*)((u8*)arg0 + 0x24) < 30.0f) {
            *(f32*)((u8*)arg0 + 0x24) = 0.0f;
        }
    }
    func_8010BA80(arg0, 0x200006, 0x20);
}
#endif

void func_808002B8_chtransparentfish(Actor* arg0) {
    if (!flag_getValue(FLAG3_9F4_UNK)) {
        flag_setValueTrue(FLAG3_9F4_UNK);
        func_80800B60_chtransparentfish();
    }
    arg0->unk6C_0 = func_80800EE0_chtransparentfish(arg0->unk6C_21);
    *(f32*)((u8*)arg0 + 0x24) = 150.0f;
    *(f32*)((u8*)arg0 + 0x34) = 150.0f;
    *(f32*)((u8*)arg0 + 0x2C) = (f32)_subaddiesect_entrypoint_1(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800348_chtransparentfish.s")
#else
// NONMATCHING: frame 0x50 vs 0x58 (one 8-byte local short), spill slots 8 low, a few
// register swaps, and R_80800F6C/70/74 land in .rodata because func_80800000/204 above
// are still pragmas (they own the earlier float slots).
void func_80800348_chtransparentfish(Actor* arg0) {
    s32 temp;
    f32 sp48[3];
    f32 f;

    _subaddiesect_entrypoint_0(arg0, (s32)*(f32*)((u8*)arg0 + 0x2C), 0xB);
    func_80800AC4_chtransparentfish(arg0, 0, arg0->unk7C_12);
    if (func_800F52B8(character_getActiveIndex(), (s32)arg0->unk0) != 0x14) {
        temp = func_800F690C(character_getActiveIndex());
        f = func_80103EAC(arg0);
        ml_vec3f_assign_value(sp48, arg0->position[0], arg0->position[1] + (temp ? 0.5f : 0.25f) * f, arg0->position[2]);
        _sudeflect_entrypoint_0(sp48, 0.0f, (temp ? 0.75f : 0.5f) * f, 0x1E);
    }
    if (func_80101E14(arg0, 0.01f) && func_80102CCC(arg0)) {
        temp = func_800B53A4(0xA);
        func_800BABB8(temp, arg0->actorData, NULL, arg0->scale, D_80801050_chtransparentfish);
        func_800BA994(temp, (s16)*(f32*)((u8*)arg0 + 0x44), (s16)(*(f32*)((u8*)arg0 + 0x48) - 35.0f),
                      (s16)(*(f32*)((u8*)arg0 + 0x24) * 1.1f), (s16)*(f32*)((u8*)arg0 + 0x44),
                      (s16)(*(f32*)((u8*)arg0 + 0x48) + 35.0f), (s16)(*(f32*)((u8*)arg0 + 0x24) + *(f32*)((u8*)arg0 + 0x24)));
        func_800BA22C(temp, 0xA);
    }
    if (arg0->unk70_10 == 1) {
        if ((s32)arg0->unk64_29) {
            func_80800204_chtransparentfish(arg0);
            func_80101CDC(arg0, ml_map_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 300.0f, 3.0f, 1.5f));
        } else {
            func_80800000_chtransparentfish(arg0);
            func_80102BAC(arg0, 0.05f, 0.05f, 4.0f);
            func_80102C58(arg0, 0.05f, 0.01f, 0.5f);
            *(f32*)((u8*)arg0 + 0x24) = func_800F15F8(*(f32*)((u8*)arg0 + 0x24), *(f32*)((u8*)arg0 + 0x34), 2.0f);
            if (func_8010BA80(arg0, 0x26, 0x10)) {
                *(f32*)((u8*)arg0 + 0x54) = *(f32*)((u8*)arg0 + 0x54) + 10.0f;
            }
        }
        *(f32*)((u8*)arg0 + 0x28) = func_800F0DC0(func_800F1DCC(*(f32*)((u8*)arg0 + 0x48), *(f32*)((u8*)arg0 + 0x54)) * 0.5f, 15.0f);
        *(f32*)((u8*)arg0 + 0x4C) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x4C), *(f32*)((u8*)arg0 + 0x28), 0.01f, 0.005f, 0.1f);
    }
}
#endif

void func_80800690_chtransparentfish(Actor* arg0) {
    f32 sp2C[3];
    s32 v;

    func_80101870(arg0);
    if (arg0->unk7C_12) {
        func_800DBEFC((void*)func_80104130(), 5, (f32*)arg0->actorData);
        v = (arg0->unk6C_0 != 0 && arg0->unk6C_0 < 0xD) ? D_80800FB4_chtransparentfish[arg0->unk6C_0].unk0 : 0;
        if (v != 0) {
            func_800DBEFC((void*)func_80104130(), 4, sp2C);
            v = (arg0->unk6C_0 != 0 && arg0->unk6C_0 < 0xD) ? D_80800FB8_chtransparentfish[arg0->unk6C_0].unk0 : 0;
            sp2C[1] += (f32)v;
            func_80800AC4_chtransparentfish(arg0, (s32)sp2C, 1);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_8080078C_chtransparentfish.s")
#else
// NONMATCHING: delay-slot/scheduling of addiu a1,s0,4 and collectable_isCollected args, float register numbers, final mul.s operand order
s32 func_8080078C_chtransparentfish(Actor* arg0, s32 arg1, s32 arg2) {
    Actor* a;
    Unk80132ED0* base;
    u32 v;
    s32 idx;
    f32 f;

    switch (arg1) {
    case 0x3D:
        base = arg0->unk0;
        v = arg0->unk6C_0;
        idx = (v != 0 && v < 0xD) ? D_80800FB4_chtransparentfish[v].unk0 : 0;
        if (idx == 0x21F) {
            if (!collectable_isCollected(0x26, 1)) {
                a = func_80106790(func_800D10D4(0x26, 1, arg0->position, 3, arg0->unk0));
            } else {
                return 0;
            }
        } else {
            idx = (v != 0 && v < 0xD) ? D_80800FB4_chtransparentfish[v].unk0 : 0;
            if (idx == 0x136) {
                if (!collectable_isCollected(0xB, 4)) {
                    a = func_80106790(func_800D10D4(0xB, 4, arg0->position, 3, arg0->unk0));
                } else {
                    return 0;
                }
            } else {
                idx = (v != 0 && v < 0xD) ? D_80800FB4_chtransparentfish[v].unk0 : 0;
                if (idx == 0x220) {
                    if (!collectable_isCollected(0xA, 2)) {
                        a = func_80106790(func_800D10D4(0xA, 2, arg0->position, 3, arg0->unk0));
                    } else {
                        return 0;
                    }
                } else {
                    idx = (v != 0 && v < 0xD) ? D_80800FB4_chtransparentfish[v].unk0 : 0;
                    a = func_80108474(idx, arg0->position, 0);
                }
            }
        }
        *(u8*)((u8*)a + 0x77) &= ~0x20;
        *(u8*)((u8*)a + 0x75) &= ~0x10;
        *(u8*)((u8*)a + 0x71) &= ~1;
        *(u8*)((u8*)a + 0x64) &= ~0x80;
        arg0 = func_80106790(base);
        _subaddielink_entrypoint_1(actor_getAdditionalMem(arg0, 0), *(s32*)((u8*)a));
        func_80800AC4_chtransparentfish(arg0, (s32)((u8*)arg0 + 4), 0);
        v = arg0->unk6C_0;
        if (v != 0 && v < 0xD) {
            f = (f32)D_80800FBC_chtransparentfish[v].unk0 / 100.0f;
            *(f32*)((u8*)a + 0x38) = f * arg0->scale;
        } else {
            *(f32*)((u8*)a + 0x38) = 0.0f;
        }
        return 1;
    case 1:
        func_80102424(arg0, 1);
        return 1;
    case 2:
        func_80107070(arg0, 1);
        return 1;
    case 0x95:
        if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0))) {
            func_80108B04(arg0, 0);
        }
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800AC4_chtransparentfish.s")
#else
// NONMATCHING: register choice and instruction order / delay-slot filling only
void func_80800AC4_chtransparentfish(Actor* arg0, s32 arg1, s32 arg2) {
    s32* s;

    s = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
    if (s != NULL) {
        if (arg1 != 0) {
            ml_vec3f_copy((f32*)(s + 1), (f32*)arg1);
        }
        *(u8*)((u8*)s + 0x65) = (arg2 & 1) | (*(u8*)((u8*)s + 0x65) & 0xFFFE);
    }
}
#endif

void func_80800B30_chtransparentfish(s32 arg0)
{
    flag_setValueFalse(FLAG3_9F4_UNK);
}

extern ActorData D_80801098_chtransparentfish;
ActorData* chtransparentfish_entrypoint_0()
{
    return &D_80801098_chtransparentfish;
}

typedef struct {
    s32 key;
    s32 unk4;
    s32 val;
} TransparentFishPair;

typedef struct {
    TransparentFishPair pairs[4];
} TransparentFishEntry;

extern TransparentFishEntry B_808010E0_chtransparentfish[];

s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
s32 _gspropctrl_entrypoint_8(Prop*);
s32 rand_i(void);
s32 rand_iBounded(s32, s32);
void rand_setSeed(s32);
s32 func_80800E10_chtransparentfish(s32);

#define TFT ((TransparentFishPair*)B_808010E0_chtransparentfish)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800B60_chtransparentfish.s")
#else
// NONMATCHING: stack slot offsets (props/seedSave 16 bytes off), temp register numbers, *p reloaded after the call
void func_80800B60_chtransparentfish(void) {
    s32 seedSave;
    Prop* props[20];
    Prop** p;
    s32 count;
    s32 i;
    s32 j;
    s32 tmp;
    s32 seed;
    s32 k;

    for (i = 0; i < 20; i++) {
        TFT[i].key = 0;
        TFT[i].unk4 = -1;
        TFT[i].val = -1;
    }
    count = _gccubesearch_entrypoint_9(0x295, props, 0x14);
    i = 0;
    if (count > 0) {
        p = props;
        do {
            TFT[i].key = (*p)->unk10_5;
            TFT[i].unk4 = _gspropctrl_entrypoint_8(*p) - 0x32;
            i++;
            p++;
        } while (p < &props[count]);
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (TFT[i].key < TFT[j].key) {
                tmp = TFT[j].key;
                TFT[j].key = TFT[i].key;
                TFT[i].key = tmp;
            }
        }
    }
    if (flag_getValue(FLAG2_6C0_UNK)) {
        seed = flag_getMultipleValue(FLAG2_6C1_UNK, 8);
    } else {
        seed = rand_iBounded(0, 0x100);
        flag_setMultipleValue(FLAG2_6C1_UNK, seed, 8);
        flag_setValueTrue(FLAG2_6C0_UNK);
    }
    k = 0;
    seedSave = rand_i();
    rand_setSeed(seed);
    if (!func_80800E10_chtransparentfish(count)) {
        do {
            i = rand_iBounded(0, count);
            if (TFT[i].val == -1) {
                TFT[i].val = TFT[k].unk4;
                k++;
            }
        } while (!func_80800E10_chtransparentfish(count));
    }
    rand_setSeed(seedSave);
}
#endif

s32 func_80800E10_chtransparentfish(s32 arg0) {
    s32 ret;
    s32 i;

    ret = 1;
    for (i = 0; i < arg0; i++) {
        ret &= ((TransparentFishPair*)B_808010E0_chtransparentfish)[i].val != -1;
    }
    return ret;
}

s32 func_80800EE0_chtransparentfish(s32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (arg0 == B_808010E0_chtransparentfish[i].pairs[j].key) {
                return B_808010E0_chtransparentfish[i].pairs[j].val;
            }
        }
    }
    return 0;
}
