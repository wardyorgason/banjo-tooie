#include "common.h"
#include "ba/playerstate.h"
#include "ba/statetimer.h"
#include "core2/1EC8070.h"
#include "core2/1EB2840.h"
#include "ba/yaw.h"
#include "core2/1E76CC0.h"
#include "ba/physics.h"
#include "core1/1E2B200.h"
#include "core2/1ECB9F0.h"

typedef struct BaInvisibleBlock {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[0xB];
    f32 unk28;
    u8 pad2C[0x4];
} BaInvisibleBlock; /* size 0x30 */

typedef struct BaInvisibleBase {
    u8 pad0[0x1C];
    BaInvisibleBlock blk[2];
} BaInvisibleBase;

typedef struct BaInvisibleEntry {
    u8 unk0;
    u8 pad1[3];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
    u8 pad1D[3];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} BaInvisibleEntry; /* 0x30 */

typedef struct BaInvisiblePlayerState {
    u8 pad0[0xA8];
    BaInvisibleBase* unkA8;
} BaInvisiblePlayerState;

typedef struct BaInvisibleHead {
    f32 pad0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} BaInvisibleHead;

void func_80800000_bainvisible(PlayerState* self, void* arg1, s32 arg2);
void func_808001BC_bainvisible(PlayerState* self);
void bainvisible_entrypoint_1(PlayerState* self, f32 arg1, f32 arg2);
f32 func_800F214C(f32 arg0, f32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_80800000_bainvisible.s")
#else
// NONMATCHING: stack frame 48 vs 40 (arg slot spill), jtbl/R_ labels
void func_80800000_bainvisible(PlayerState* self, void* arg1, s32 arg2)
{
    BaInvisibleEntry* a;

    BaInvisibleEntry* e0;
    BaInvisibleEntry* e1;

    *(u8*)arg1 = arg2;
    a = arg1;
    e0 = (BaInvisibleEntry*)((u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C);
    e1 = (BaInvisibleEntry*)((u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x4C);
    switch (arg2) {
    case 0:
        if (e0->unk0 == 0 && e1->unk0 == 0) {
            func_8009ADF0(self, 0xC, 0);
        }
        break;
    case 2:
        if (!func_8009AD78(self, 0xC)) {
            func_8009ADF0(self, 0xC, 1);
            bainvisible_entrypoint_1(self, 750.0f, 135.0f);
            func_8009BC08(self, (f32*)((BaInvisiblePlayerState*)self)->unkA8);
            ((f32*)((BaInvisiblePlayerState*)self)->unkA8)[3] = yaw_get(self);
            e1->unk1C = 0;
            e1->unkC = 1.0f;
            e1->unk4 = 0.67f;
            e0->unk1C = 0;
            e0->unkC = 1.0f;
            e0->unk4 = 0.67f;
            ((f32*)((BaInvisiblePlayerState*)self)->unkA8)[4] = 0.0f;
            func_808001BC_bainvisible(self);
        }
        break;
    case 3:
        if (a == e0) {
            func_8009DBF0(self, 0x65E, 1.0f);
        }
        break;
    case 4:
        if (!func_8009AD78(self, 0xC)) {
            func_8009ADF0(self, 0xC, 1);
            e1->unkC = 1.0f;
            e0->unkC = 1.0f;
        }
        a->unk24 = a->unkC;
        a->unk28 = 0.0f;
        break;
    case 1:
        a->unk1C = 0;
        a->unk8 = 1.0f;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/func_808001BC_bainvisible.s")
#else
// NONMATCHING: stack frame/slots (entry pointer kept in s0 vs spilled), register allocation, branch-likely vs plain
void func_808001BC_bainvisible(PlayerState* self)
{
    BaInvisibleEntry* e;
    BaInvisibleHead* h;
    f32 sp44[3];
    f32 invDt;
    f32 a;
    f32 b;
    f32 yaw;
    f32 m;
    s32 i;

    e = (BaInvisibleEntry*)((u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C);
    invDt = 1.0f / time_getDelta();
    func_8009BC08(self, sp44);
    a = func_800EFB8C(sp44, (f32*)((BaInvisiblePlayerState*)self)->unkA8) * invDt;
    ml_vec3f_copy((f32*)((BaInvisiblePlayerState*)self)->unkA8, sp44);
    h = (BaInvisibleHead*)((BaInvisiblePlayerState*)self)->unkA8;
    if (h->unk14 < a) {
        a = 1.0f;
    } else {
        a = a / h->unk14;
    }
    yaw = yaw_get(self);
    b = mlAbsF(ml_absNormalizeAngle_f(yaw - ((BaInvisibleHead*)((BaInvisiblePlayerState*)self)->unkA8)->unkC)) * invDt;
    ((BaInvisibleHead*)((BaInvisiblePlayerState*)self)->unkA8)->unkC = yaw;
    h = (BaInvisibleHead*)((BaInvisiblePlayerState*)self)->unkA8;
    if (h->unk18 < b) {
        b = 1.0f;
    } else {
        b = b / h->unk18;
    }
    if (b < a) {
        h->unk10 = a;
        m = a;
    } else {
        h->unk10 = b;
        m = b;
    }
    if (e[0].unk0 == 3) {
        e[0].unk8 = 0.255f * m + 0.074999996f;
    }
    if (e[1].unk0 == 3) {
        e[1].unk8 = 0.199999988f * m + 0.399999976f;
    }
    for (i = 0; i < 2; i++) {
        if (e->unk1C != 0) {
            if (e->unk8 < e->unk10) {
                e->unk8 = e->unk10;
            }
            if (e->unk14 < e->unk8) {
                e->unk8 = e->unk14;
            }
        }
        e++;
    }
}
#endif

s32 func_808003AC_bainvisible(BaInvisibleEntry* arg0)
{
    f32 temp;

    temp = arg0->unk8 - arg0->unkC;
    arg0->unkC += temp * 0.25f;
    return func_800F214C(temp, 0.01f) == 0.0f;
}

s32 bainvisible_entrypoint_0() 
{
    return 0x7C;
}

void bainvisible_entrypoint_1(PlayerState* self, f32 arg1, f32 arg2)
{
    ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)->unk14 = arg1;
    ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)->unk18 = arg2;
}

f32 bainvisible_entrypoint_2(PlayerState* self, s32 arg1)
{
    return ((BaInvisibleBlock*)((BaInvisiblePlayerState*)self)->unkA8)[arg1].unk28;
}

void bainvisible_entrypoint_3(PlayerState* self)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 1);
    p += 0x30;
    func_80800000_bainvisible(self, p, 1);
    bastatetimer_clear(self, 9);
}

void bainvisible_entrypoint_4(PlayerState* self)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 0);
    p += 0x30;
    func_80800000_bainvisible(self, p, 0);
    bastatetimer_clear(self, 9);
}

void bainvisible_entrypoint_5(PlayerState* self, f32 arg1)
{
    u8* p;

    p = (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C;
    func_80800000_bainvisible(self, p, 2);
    p += 0x30;
    func_80800000_bainvisible(self, p, 2);
    bastatetimer_set(self, 9, arg1);
}

void bainvisible_entrypoint_6(PlayerState* self)
{
    BaInvisibleEntry* e;
    f32 t;
    f32 d;
    s32 off;

    if (((BaInvisibleEntry*)((u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C))->unk0 == 3) {
        func_808001BC_bainvisible(self);
    }
    for (off = 0; off != 0x60; off += 0x30) {
        e = (BaInvisibleEntry*)((u8*)((BaInvisiblePlayerState*)self)->unkA8 + off + 0x1C);
        switch (e->unk0) {
        case 2:
            e->unk4 -= time_getDelta();
            if (e->unk4 < 0.0f) {
                func_80800000_bainvisible(self, e, 3);
            }
            break;
        case 3:
            func_808003AC_bainvisible(e);
            if (bastatetimer_isDone(self, 9)) {
                func_80800000_bainvisible(self, e, 1);
                func_8009DBF0(self, 0x65D, 1.0f);
            }
            if (e->unk1C != 0) {
                e->unk18 -= time_getDelta();
                if (e->unk18 <= 0.0f) {
                    e->unk1C = 0;
                }
            }
            break;
        case 4:
            e->unk28 += time_getDelta();
            d = e->unk2C;
            if (e->unk28 < d) {
                t = e->unk28 / d;
            } else {
                t = 1.0f;
            }
            e->unkC = e->unk24 + (e->unk20 - e->unk24) * t;
            break;
        case 1:
            if (func_808003AC_bainvisible(e)) {
                func_80800000_bainvisible(self, e, 0);
            }
            break;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/invisible/bainvisible_entrypoint_7.s")
#else
// NONMATCHING: extra b (with the li in its delay slot) instead of a straight li; addiu+swc1 vs swc1 48(...)
void bainvisible_entrypoint_7(PlayerState* self, s32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    u8* base;
    s32 ret;

    ret = 0;
    if (arg4 != 0.0f) {
        ret = 1;
    }
    if (arg1 & 1) {
        base = (u8*)((BaInvisiblePlayerState*)self)->unkA8;
        *(u8*)(base + 0x38) = ret;
        *(f32*)(base + 0x34) = arg4;
        *(f32*)(base + 0x2C) = arg2;
        *(f32*)(base + 0x30) = arg3;
    }
    if (arg1 & 2) {
        base = (u8*)((BaInvisiblePlayerState*)self)->unkA8;
        *(u8*)(base + 0x68) = ret;
        *(f32*)(base + 0x64) = arg4;
        *(f32*)(base + 0x5C) = arg2;
        *(f32*)(base + 0x60) = arg3;
    }
}
#endif

void func_808007CC_bainvisible(PlayerState* self, void* arg1, f32 arg2, f32 arg3)
{
    func_80800000_bainvisible(self, arg1, 4);
    *(f32*)((u8*)arg1 + 0x20) = arg2;
    *(f32*)((u8*)arg1 + 0x2C) = arg3;
}

void bainvisible_entrypoint_8(PlayerState* self, s32 arg1, f32 arg2, f32 arg3)
{
    if (arg1 & 1) {
        func_808007CC_bainvisible(self, (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x1C, arg2, arg3);
    }
    if (arg1 & 2) {
        func_808007CC_bainvisible(self, (u8*)((BaInvisiblePlayerState*)self)->unkA8 + 0x4C, arg2, arg3);
    }
}

void bainvisible_entrypoint_9(PlayerState** arg0, s32 arg1, f32* arg2)
{
    f32 sp7C[3];
    f32 sp5C[8];
    s32 i;
    s32 j;
    PlayerState* cur;
    f32 f;

    for (i = 0; i < arg1; i++) {
        func_8009BC08(arg0[i], sp7C);
        f = func_800EFC7C(sp7C, arg2);
        cur = arg0[i];
        j = i;
        while (j > 0 && sp5C[j - 1] < f) {
            arg0[j] = arg0[j - 1];
            sp5C[j] = sp5C[j - 1];
            j--;
        }
        arg0[j] = cur;
        sp5C[j] = f;
    }
}
