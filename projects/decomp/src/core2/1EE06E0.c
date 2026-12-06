#include "core2/1EE06E0.h"

#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EE27C0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "gs/propmarker.h"
#include "su/baddiefade.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk1EE06E0Entry;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x8];
    u8 unk14[1];
} Unk1EE06E0Arg;

void func_801078DC(Actor *, void *);
s32 func_80107320(Actor *);

/* prototypes for the functions and data this unit needs */
s32 func_80107784(Actor *, Unk1EE06E0Arg *);
s32 func_80107858(Actor *, Unk1EE06E0Arg *);
s32 func_801078AC(Actor *, f32 *);
void func_80107448(Actor *, f32 *);
void func_8010754C(Actor *, void *);
void func_801075E4(Actor *, void *);
f32 func_80107A80(void);
f32 func_80103F38(Actor *, f32 *);
s32 _subaddievolume_entrypoint_0(Actor *, f32 *, s32, s32, s32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_80107750(Actor *, s32);
void func_801073AC(Actor *, s32);
s32 func_801073F8(Actor *, s32, s32);
extern s32 D_801244F0[];
extern s32 D_801244FC[];
extern s32 D_80124508[];
extern s32 D_80124538[];

typedef struct {
    f32 unk0;
    s16 unk4[3];
    s16 unkA;
    u32 unkC_20 : 12;
    u32 unkC_8 : 12;
    u32 unkC_0 : 8;
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
} Unk1EE06E0Elem;


extern FreeList* D_80136F00;
extern f32 D_80136F10;

void _subaddiefade_entrypoint_5(Actor *);

void func_80106DF0(void) {
	D_80136F00 = freelist_new(0x18, 0xC);
}

void func_80106E18(void) {
    if (D_80136F00) {
        freelist_free(D_80136F00);
        D_80136F00 = NULL;
    }
}

void func_80106E50()
{
    if(D_80136F00)
    {
       D_80136F00 = freelist_defrag(D_80136F00);
    }
}
s32 func_80106E88(Actor *arg0) {
    s32 ret = 0;
    if (*(s32 *)&actor_getActorData(arg0)->unk44 && arg0->unk6C_21) {
        ret = func_80107320(arg0);
    }
    return ret;
}

void func_80106EE0(Actor *arg0) {
    if (arg0->unk94_20) {
        freelist_erase(D_80136F00, arg0->unk94_20);
        arg0->unk94_20 = 0;
    }
}

Unk1EE06E0Elem *func_80106F30(Actor *arg0) {
    if (arg0->unk94_20 == 0) {
        return NULL;
    }
    return freelist_at(D_80136F00, arg0->unk94_20);
}

void func_80106F70(Actor *arg0) {
    Unk1EE06E0Elem *e = func_80106F30(arg0);
    f32 sp28[3];

    switch (e->unkA) {
        case 1:
            if (func_80107858(arg0, (Unk1EE06E0Arg *)e)) {
                func_80107070(arg0, 4);
            }
            break;
        case 2:
            if (_subaddiefade_entrypoint_0(arg0) == 0) {
                func_80107070(arg0, 3);
            }
            break;
        case 3:
            if (func_801078AC(arg0, (f32 *)e)) {
                ml_vec3s_to_vec3f(sp28, e->unk4);
                if (func_8010CAC0(sp28, 0xC8) == 0) {
                    func_80107070(arg0, 4);
                }
            }
            break;
        case 4:
            if (func_80107784(arg0, (Unk1EE06E0Arg *)e)) {
                func_80107070(arg0, 0);
            }
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107070.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only; code identical
s32 func_80107070(Actor *arg0, s32 arg1) {
    Unk1EE06E0Elem *e = func_80106F30(arg0);

    if (e == NULL) {
        return 0;
    }
    if (arg1 == e->unkA) {
        return 1;
    }
    switch (arg1) {
    case 0:
        func_80103110(arg0, 1);
        break;
    case 1:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_801244F0);
        if (!func_801073F8(arg0, 1, 1)) {
            func_80103110(arg0, 0);
        }
        func_80107750(arg0, (s32)e);
        break;
    case 2:
        if (!func_801073F8(arg0, 2, 1)) {
            func_80103110(arg0, 0);
        }
        func_80107750(arg0, (s32)e);
        break;
    case 3:
        if (!func_801073F8(arg0, 3, 1)) {
            func_80103110(arg0, 0);
        }
        func_80107448(arg0, (f32 *)e);
        break;
    case 4:
        if (!func_801073F8(arg0, 4, 1)) {
            func_80103110(arg0, 0);
        }
        func_8010754C(arg0, e);
        func_801075E4(arg0, e);
        break;
    }
    func_801073AC(arg0, arg1);
    e->unkA = arg1;
    return 1;
}
#endif

void func_80107200(Actor *arg0) {
    Unk1EE06E0Elem *e = func_80106F30(arg0);
    if (e) {
        ml_vec3f_to_vec3s(e->unk4, arg0->position);
        e->unkC_8 = arg0->unk70_4;
        e->unkC_20 = arg0->unk70_25;
        e->unk12 = arg0->rotation[1];
        e->unkA = 0;
        e->unk0 = 0.0f;
    }
}

s32 func_801072A8(Actor *arg0) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    return p->unkA != 0;
}

s32 func_801072E4(Actor *arg0) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    return p->unkA == 4;
}

s32 func_80107320(Actor *arg0) {
    s32 idx = 0;
    void *p = freelist_next(&D_80136F00, &idx);
    bzero(p, 0x18);
    arg0->unk94_20 = idx;
    func_80107200(arg0);
    return (s32)p;
}

Unk1EE06E0Entry *func_80107388(Actor *arg0) {
    return *(Unk1EE06E0Entry **)&actor_getActorData(arg0)->unk44;
}

void func_801073AC(Actor *arg0, s32 arg1) {
    func_80102424(arg0, func_80107388(arg0)[arg1].unk0);
    event_sendToActor(arg0, 0x8F, arg1);
}

s32 func_801073F8(Actor *arg0, s32 arg1, s32 arg2) {
    return (func_80107388(arg0)[arg1].unk2 & arg2) ? 1 : 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107448.s")
#else
// NONMATCHING: register allocation only in the flag-clearing run (see notes/attempts)
void func_80107448(Actor *arg0, f32 *arg1) {
    s32 i;

    if (!func_801073F8(arg0, 3, 4)) {
        *(u8 *)((u8 *)arg0 + 0x75) &= 0xFFEF;
        *(u8 *)((u8 *)arg0 + 0x65) = (*(u8 *)((u8 *)arg0 + 0x65) & 0xFFFE)
            | (((*(u32 *)((u8 *)arg0 + 0x74) << 11) >> 31) & 1);
        *(u8 *)((u8 *)arg0 + 0x7E) &= 0xFFEF;
    }
    *(u8 *)((u8 *)arg0 + 0x74) &= 0xFFFE;
    *(u8 *)((u8 *)arg0 + 0x64) &= 0xFFFE;
    *(u8 *)((u8 *)arg0 + 0x64) &= 0x7F;
    *(u8 *)((u8 *)arg0 + 0x79) &= 0xFFFC;
    *(u8 *)((u8 *)arg0 + 0x64) &= 0xBF;
    *(u8 *)((u8 *)arg0 + 0x71) &= 0xFFFE;
    actor_disableCollision(arg0);
    func_8010A624(arg0);
    func_80104580(arg0);
    func_8010754C(arg0, arg1);
    for (i = 0; i < 3; i++) {
        arg0->unk5C[i] = 0x63;
    }
    *arg1 = func_80107A80();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_8010754C.s")
#else
// NONMATCHING: register numbers and one hoisted load (see notes/attempts)
void func_8010754C(Actor *arg0, void *arg1) {
    ml_vec3s_to_vec3f(arg0->position, (s16 *)((u8 *)arg1 + 4));
    *(u16 *)((u8 *)arg0 + 0x72) = (u16)(((((*(u32 *)((u8 *)arg1 + 0xD) << 4) >> 20) << 4) & 0x3F0)
        | (*(u16 *)((u8 *)arg0 + 0x72) & 0xFC0F));
    *(u8 *)((u8 *)arg0 + 0x70) = (u8)(((*(u32 *)((u8 *)arg1 + 0xC) >> 20) << 1)
        | (*(u8 *)((u8 *)arg0 + 0x70) & 0xFF01));
    arg0->rotation[1] = (f32)*(s16 *)((u8 *)arg1 + 0x12);
    func_80103014(arg0);
}
#endif

void func_801075E4(Actor *arg0, void *arg1) {
    ActorData *data;

    data = actor_getActorData(arg0);
    func_8010754C(arg0, arg1);
    if (!func_801073F8(arg0, 3, 4)) {
        _subaddiefade_entrypoint_2(arg0);
        arg0->unk64_16 = 1;
        if (data->unk1C != 0.0f) {
            arg0->unk74_20 = 1;
        } else {
            arg0->unk74_20 = 0;
        }
        *(f32 *)arg1 = 0;
    } else {
        *(f32 *)arg1 = 1.8f;
    }
    arg0->unk64_31 = func_80102FA0(data, 0x80000004);
    arg0->unk64_30 = func_80102FA0(data, 0x80000008);
    arg0->unk14 |= 0x80000;
    arg0->unk70_16 = func_80102FA0(data, 0x80001000);
    *(s16 *)((u8 *)arg1 + 0x14) = 0;
    if (!func_801073F8(arg0, 4, 2)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_801244FC);
    }
}

void func_80107750(Actor *arg0, s32 arg1) {
    _subaddiefade_entrypoint_5(arg0);
    actor_disableCollision(arg0);
    func_8010A624(arg0);
}

s32 func_80107784(Actor *arg0, Unk1EE06E0Arg *arg1) {
    if (!func_801073F8(arg0, arg1->unkA, 2)) {
        func_801078DC(arg0, arg1->unk14);
    }
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF && timer_reachedZero_dupe((f32 *)arg1)) {
        arg0->unk64_24 = func_80102F74(arg0, 0x80000001);
        if (!func_80102F74(arg0, 0x80000002)) {
            actor_enableCollision(arg0);
        }
        if (func_80102F74(arg0, 0x800)) {
            func_8010A63C(arg0);
        }
        return 1;
    }
    return 0;
}

s32 func_80107858(Actor *arg0, Unk1EE06E0Arg *arg1) {
    if (!func_801073F8(arg0, arg1->unkA, 2)) {
        func_801078DC(arg0, arg1->unk14);
    }
    if (_subaddiefade_entrypoint_0(arg0) == 0) {
        return 1;
    }
    return 0;
}

s32 func_801078AC(Actor *arg0, f32 *arg1) {
    if (timer_reachedZero_dupe(arg1)) {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_801078DC.s")
#else
// NONMATCHING: frame size, stack slots, register choice and scheduling only (see notes/attempts)
void func_801078DC(Actor *arg0, void *arg1) {
    f32 sp90[0x14][3];
    f32 sp84[3];
    s32 sp78;
    s32 sp74;
    f32 sp68[3];
    f32 sp5C[3];
    f32 *var_s0;
    s32 temp_s6;
    s32 temp_v0;
    s32 var_s2;

    sp74 = *(s16 *)arg1;
    temp_v0 = _subaddievolume_entrypoint_0(arg0, sp90[0], 3, 0x14, &sp74);
    temp_s6 = temp_v0;
    *(s16 *)arg1 = sp74;
    if (temp_v0 > 0) {
        func_80103F38(arg0, sp84);
        sp78 = func_800B5BE4(0x11);
        func_800BABB8(sp78, NULL, NULL, 1.0f, D_80124508);
    }
    if (temp_s6 > 0) {
        var_s2 = 0;
        var_s0 = sp90[0];
        do {
            ml_getdiff_vec3f(sp68, var_s0, sp84);
            ml_vec3f_set_length(sp68, 40.0f);
            ml_vec3f_add(var_s0, sp68);
            ml_getdiff_vec3f(sp68, sp84, var_s0);
            ml_vec3f_apply_scale(sp68, -1.0f);
            ml_vec3f_sum(sp5C, var_s0, sp68);
            func_800BABB8(sp78, var_s0, sp5C, 1.0f, D_80124538);
            var_s2 += 1;
            var_s0 += 3;
        } while (var_s2 != temp_s6);
    }
}
#endif

extern u8 D_8012762C;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE06E0/func_80107A80.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only; code identical
f32 func_80107A80(void) {
    switch (D_8012762C) {
    case 19:
        return 40.0f;
    case 16:
        return 30.0f;
    case 15:
        return 28.0f;
    case 18:
        return 26.0f;
    case 20:
        return 24.0f;
    case 21:
        return 22.0f;
    case 22:
        return 20.0f;
    case 23:
        return 18.0f;
    case 24:
        return 16.5f;
    case 25:
        return 14.0f;
    case 26:
        return 30.0f;
    case 17:
    default:
        return 30.0f;
    }
}
#endif

s32 func_80107B70(Actor *arg0, f32 *arg1) {
    Unk1EE06E0Elem *p = func_80106F30(arg0);
    if (p == NULL) {
        return 0;
    }
    ml_vec3s_to_vec3f(arg1, p->unk4);
    return 1;
}

void func_80107BB0(void) {
    Prop *props[4];
    s32 pad[2];
    if (_gccubesearch_entrypoint_9(0x4F0, props, 4) > 0) {
        D_80136F10 = _gspropmarker_entrypoint_3((s32 *)props[0]);
    } else {
        D_80136F10 = 1.0f;
    }
}

f32 func_80107C00(void) {
    return D_80136F10;
}
