#include "core2/1EA6B20.h"

extern f32 D_8012B010;

void func_800BD708(s32 *lo, s32 *hi, f32 *p0, f32 *p1, f32 radius);
s32 *func_800BDAD4(s32 *pos);
s32 *func_800BDC44(void);
s32 func_800EA628(s32 cell, s32 a1, s32 a2, s32 a3, s32 a4);
s32 func_800EAA2C(s32 cell, s32 a1, s32 a2, f32 f, s32 a3, s32 a4, s32 a5);
s32 func_800EADFC(s32 cell, s32 a1, f32 f, s32 a2, s32 a3);

void func_800CD230(f32 arg0)
{
    D_8012B010 = arg0;
}

s32 func_800CD23C(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg1, D_8012B010);
    lo[1]--;
    for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
                hit = func_800EA628((s32)func_800BDAD4(pos), (s32)arg0, (s32)arg1, arg2, arg3);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EA628((s32)func_800BDC44(), (s32)arg0, (s32)arg1, arg2, arg3);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD3A8.s")
#else
// NONMATCHING: frame 0x88 vs 0x80, stack slots 8 bytes off, s0/s1/s2 rotated
s32 func_800CD3A8(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg1, arg2 + D_8012B010);
    lo[1]--;
    for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
                hit = func_800EAA2C((s32)func_800BDAD4(pos), (s32)arg0, (s32)arg1, arg2, arg3, arg4, arg5);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EAA2C((s32)func_800BDC44(), (s32)arg0, (s32)arg1, arg2, arg3, arg4, arg5);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD544.s")
#else
// NONMATCHING: frame 0x78 vs 0x70, all stack slots 8 bytes off
s32 func_800CD544(f32 *arg0, f32 arg1, s32 arg2, s32 arg3)
{
    s32 pos[3];
    s32 lo[3];
    s32 hi[3];
    s32 hit;
    s32 ret;

    ret = 0;
    func_800BD708(lo, hi, arg0, arg0, arg1 + D_8012B010);
    lo[1]--;
    for (pos[0] = lo[0]; pos[0] <= hi[0]; pos[0]++) {
        for (pos[1] = lo[1]; pos[1] <= hi[1]; pos[1]++) {
            for (pos[2] = lo[2]; pos[2] <= hi[2]; pos[2]++) {
                hit = func_800EADFC((s32)func_800BDAD4(pos), (s32)arg0, arg1, arg2, arg3);
                if (hit != 0) {
                    ret = hit;
                }
            }
        }
    }
    hit = func_800EADFC((s32)func_800BDC44(), (s32)arg0, arg1, arg2, arg3);
    if (hit != 0) {
        ret = hit;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD6B4.s")
#else
// NONMATCHING: locals' stack slots (+4/+8/+16 vs original), extra mfc1 a2 before the first callback call
typedef struct {
    u8 pad0[0x19];
    u8 a : 3;
    u8 f : 4;
    u8 b : 1;
} LocalED019;

s32 func_800CD6B4(Unk80132ED0 *arg0, f32 *arg1, f32 arg2, f32 *arg3, s32 arg4)
{
    f32 pos[3];
    f32 out[3];
    f32 near[3];
    s32 found;
    s32 r;
    f32 dist;
    s32 i;

    if (arg0->unkC != 0) {
        found = ((s32 (*)(Unk80132ED0 *, f32 *, f32, f32 *))arg0->unkC)(arg0, arg1, arg2, arg3);
    } else {
        found = 0;
    }
    ml_vec3f_copy(pos, arg1);
    for (i = 0; i < arg4; i++) {
        if ((found != 0) && (((Unk80132ED0 *)found)->unkC != 0)) {
            r = ((s32 (*)(Unk80132ED0 *, f32 *, f32, f32 *, s32))((Unk80132ED0 *)found)->unkC)(arg0, pos, arg2, out, arg0->unk18_1);
            if (r != 0) {
                ((LocalED019 *)arg0)->f = r;
                return 1;
            }
        } else {
            dist = func_800EC75C((s32)arg0, near);
            if (ml_vec3f_distance_sq(pos, near) < (dist + arg2) * (dist + arg2)) {
                return 1;
            }
        }
        ml_vec3f_add(pos, arg3);
    }
    return 0;
}
#endif

typedef struct {
    Unk80132ED0* unk0;
    u32 unk4;
    u32 unk8;
} LocalE9E88;

s32 func_800CB854(s32);
s32* func_800BE444(f32*);
LocalE9E88* func_800E9E88(s32);
LocalE9E88* func_800E9EB4(s32);
f32 _subaddiecustomhits_entrypoint_5(Actor*, f32*);
s32 func_800CD6B4(Unk80132ED0*, f32*, f32, f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CD820.s")
#else
// NONMATCHING: stack layout and saved register numbers, bit test of flags (andi vs sll/bgez), a3 constant hoist
Unk80132ED0* func_800CD820(Unk80132ED0* arg0, f32* arg1, f32* arg2, f32 arg3) {
    f32 vP[3];
    f32 vMid[3];
    f32 vC0[3];
    f32 vCC[3];
    f32 vDC[3];
    f32 vE8[3];
    f32 vDir[3];
    f32 vDiff[3];
    s32 mask;
    s32 n;
    s32* cursor;
    LocalE9E88* e;
    LocalE9E88* end;
    Unk80132ED0* s0;
    Unk80132ED0* result;
    Actor* act;
    CallbackTable* tbl;
    f32 best;
    f32 steps;
    f32 twice;
    f32 fn;
    f32 dist;
    f32 rad;
    f32 sum;

    if (func_800CB854(0) != 0) {
        mask = 1 << (func_800CB854(0) + 0x1F);
    } else {
        mask = 0;
    }
    ml_getdiff_vec3f(vDiff, arg2, arg1);
    best = ml_vec3f_magnitude(vDiff);
    ml_vec3f_getNormalized(vDir, vDiff);
    twice = arg3 + arg3;
    steps = best / twice;
    n = (s32)steps;
    fn = (f32)n;
    if (fn <= steps) {
        n = n + 1;
    }
    func_800EFE50(vMid, arg1, arg2, 0.5f);
    cursor = func_800BE444(vMid);
    best = 0.0f;
    ml_getScaledVec3f(vDC, vDir, twice);
    result = NULL;
    ml_getScaledVec3f(vE8, vDC, (steps - fn) * 0.5f);
    ml_vec3f_copy(vCC, vE8);
    ml_vec3s_to_vec3f(vC0, (s16*)((u8*)arg0 + 0x1E));
    ml_vec3f_add(vC0, arg1);
    ml_vec3f_add(vC0, vCC);
    ml_vec3f_copy(vCC, vDC);
    for (; *cursor != 0; cursor++) {
        e = func_800E9E88(*cursor);
        end = func_800E9EB4(*cursor);
        for (; e < end; e++) {
            if (!(e->unk8 & 0x10)) {
                continue;
            }
            if (!(e->unk8 & 1)) {
                continue;
            }
            s0 = e->unk0;
            if (!s0->unk28_9) {
                continue;
            }
            if (arg0 == s0) {
                continue;
            }
            if (s0->unk14 == 0 || s0->unk14 == 0xFFFF) {
                continue;
            }
            if (!(*(u16*)((u8*)s0 + 0x18) & 1)) {
                continue;
            }
            act = func_80106790(s0);
            if (act->unk64_17) {
                continue;
            }
            if (*(u16*)((u8*)act + 0x66) & mask) {
                continue;
            }
            rad = (f32)n * arg3 * 1.1f;
            sum = _subaddiecustomhits_entrypoint_5(act, vP);
            dist = ml_vec3f_distance_sq(vP, vMid);
            sum = sum + rad;
            if (sum * sum < dist) {
                continue;
            }
            rad = ml_vec3f_distance_sq(vP, vC0);
            if (result != NULL && best < rad) {
                continue;
            }
            tbl = func_800EC3C4(s0);
            if (*(s32 (**)(Unk80132ED0*, Unk80132ED0*))((u8*)tbl + 0x10) != NULL) {
                if ((*(s32 (**)(Unk80132ED0*, Unk80132ED0*))((u8*)tbl + 0x10))(s0, arg0) == 0) {
                    continue;
                }
            }
            if (func_800CD6B4(s0, vC0, arg3, vCC, n) != 0) {
                result = s0;
                best = rad;
            }
        }
    }
    return result;
}
#endif

typedef struct {
    u8 pad0[0xC];
    s32 (*unkC)(Unk80132ED0*, f32*, s32, f32*, s32);
} LocalCDBA8;

extern u8 D_8012AF70[];
extern u8 D_8012AFF0[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA6B20/func_800CDBA8.s")
#else
// NONMATCHING: indexed access instead of pointer walks over arg1/arg2, count kept on the stack instead of s8, stack layout, flag bit tests
s32 func_800CDBA8(void* arg0, s32* arg1, s32* arg2, s32 arg3) {
    f32 centroid[3];
    f32 vP[3];
    f32 vB[3];
    s32 mask;
    s32 count;
    s32 i;
    s32 ret;
    s32* cursor;
    LocalE9E88* e;
    LocalE9E88* end;
    Unk80132ED0* s3;
    LocalCDBA8* s2;
    Actor* act;
    CallbackTable* tbl;
    f32 radius;
    f32 f20;
    f32 sum;

    count = 0;
    if (func_800CB854(0) != 0) {
        mask = 1 << (func_800CB854(0) + 0x1F);
    } else {
        mask = 0;
    }
    ml_vec3f_copy(centroid, (f32*)arg1);
    for (i = 1; i < arg3; i++) {
        ml_vec3f_add(centroid, (f32*)arg1 + i * 3);
    }
    ml_vec3f_apply_scale(centroid, 1.0f / (f32)arg3);
    radius = ml_vec3f_distance(centroid, (f32*)arg1) + *(f32*)&arg2[0];
    for (i = 1; i < arg3; i++) {
        sum = ml_vec3f_distance(centroid, (f32*)arg1 + i * 3) + *(f32*)&arg2[i];
        if (radius < sum) {
            radius = sum;
        }
    }
    radius = radius * 1.1f;
    cursor = func_800BE444(centroid);
    for (; *cursor != 0; cursor++) {
        e = func_800E9E88(*cursor);
        end = func_800E9EB4(*cursor);
        for (; e < end; e++) {
            if (!(e->unk8 & 0x10)) {
                continue;
            }
            if (!(e->unk8 & 1)) {
                continue;
            }
            s3 = e->unk0;
            if (!s3->unk28_9) {
                continue;
            }
            if ((Unk80132ED0*)arg0 == s3) {
                continue;
            }
            if (s3->unk14 == 0 || s3->unk14 == 0xFFFF) {
                continue;
            }
            if (!(*(u16*)((u8*)s3 + 0x18) & 1)) {
                continue;
            }
            act = func_80106790(s3);
            if (act->unk64_17) {
                continue;
            }
            if (*(u16*)((u8*)act + 0x66) & mask) {
                continue;
            }
            f20 = _subaddiecustomhits_entrypoint_5(act, vP);
            sum = ml_vec3f_distance_sq(vP, centroid);
            f20 = f20 + radius;
            if (f20 * f20 < sum) {
                continue;
            }
            tbl = func_800EC3C4(s3);
            if (*(s32 (**)(Unk80132ED0*, void*))((u8*)tbl + 0x10) != NULL) {
                if ((*(s32 (**)(Unk80132ED0*, void*))((u8*)tbl + 0x10))(s3, arg0) == 0) {
                    continue;
                }
            }
            s2 = NULL;
            if (s3->unkC != 0) {
                s2 = ((LocalCDBA8* (*)(void))s3->unkC)();
            }
            for (i = 0; i < arg3; i++) {
                if (s2 != NULL && s2->unkC != NULL) {
                    ret = s2->unkC(s3, (f32*)arg1 + i * 3, arg2[i], vB, s3->unk18_1);
                    if (ret != 0) {
                        *((u8*)s3 + 0x19) = ((ret << 1) & 0x1E) | (*((u8*)s3 + 0x19) & 0xFFE1);
                        D_8012AFF0[count] = i;
                        ((Unk80132ED0**)D_8012AF70)[count] = s3;
                        count++;
                        break;
                    }
                } else {
                    f20 = func_800EC75C((s32)s3, vP);
                    sum = ml_vec3f_distance_sq((f32*)arg1 + i * 3, vP);
                    f20 = *(f32*)&arg2[i] + f20;
                    if (sum < f20 * f20) {
                        D_8012AFF0[count] = i;
                        ((Unk80132ED0**)D_8012AF70)[count] = s3;
                        count++;
                        break;
                    }
                }
            }
        }
    }
    return count;
}
#endif

extern u8 D_8012AF70[];

Unk80132ED0 *func_800CDFA8(s32 arg0, s32 *arg1)
{
    Unk80132ED0 **tab;

    tab = (Unk80132ED0 **)D_8012AF70;
    *arg1 = D_8012AF70[arg0 + 0x80];
    return tab[arg0];
}
