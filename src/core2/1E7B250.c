#include "core2/1E7B250.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1E6F080.h"
#include "core2/1E6B700.h"
#include "core2/1EDFED0.h"
#include "core2/1ECD170.h"
#include "su/baddiefade.h"

/* PlayerState+0x108 is padding in the shared header. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    union {
        struct {
            f32 unk4;
            f32 unk8;
            f32 unkC;
        };
        f32 vec[3];
    };
} Unk80108;

#define UNK108(self) (*(Unk80108**)((u8*)(self) + 0x108))
#define UNK108V(self) (UNK108(self))

extern s16 D_80119260[];
extern void ml_vec3i_assign_value(s32*, s32, s32, s32);
extern s32 func_800965C8(PlayerState*);
extern void func_800A1968(PlayerState*, s32*);
extern f32 D_801254A0;
extern f32 D_801254A4;
extern f32 D_801254A8;
extern f32 D_801254AC;
extern f32 D_801254B0;

s32 func_800A1960() 
{
    return 0x10;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1968.s")
#else
// NONMATCHING: arg1 held in s1 vs s2; stack slots shifted ~24-36 bytes (mat/ints/bytes layout); commutative add.s operand order; mfc1 vs li 0 for the 0.0f argument
void func_800A1968(PlayerState* arg0, s32* arg1)
{
    f32 coords[3];
    f32 vecA[3];
    f32 vecC[3];
    f32 c;
    s32 flags;
    f32 normal[3];
    f32 vecB[3];
    f32 point[3];
    u8 bytes[3][4];
    s32 ints[3][3];
    f32 mat[3][3];
    s32 fade[3];
    f32* out;
    f32 t;
    f32 f0;
    s32 v;
    s32 i;
    s32 j;
    Unk80132ED0* unk;
    Actor* actor;

    out = (f32*)arg1;
    out[0] = 255.0f;
    out[1] = 255.0f;
    out[2] = 255.0f;
    if (!func_80091E80(arg0, 4)) {
        return;
    }
    player_getCoords(arg0, coords);
    if (1000.0f < coords[1] - player_getGroundHeight(arg0)) {
        return;
    }
    flags = func_80096628(arg0);
    if (flags & 0x200000) {
        return;
    }
    func_80096604(arg0, mat);
    func_800965E0(arg0, bytes);
    for (i = 0; i < 3; i++) {
        mat[i][1] = 0.0f;
        for (j = 0; j < 3; j++) {
            ints[i][j] = bytes[i][j];
        }
    }
    if (func_800F36D4(ints[0], ints[1]) && func_800F36D4(ints[0], ints[2])) {
        ml_vec3i_to_vec3f(out, ints[0]);
    } else {
        vecA[1] = 0.0f;
        ml_getdiff_vec3f(vecA, coords, mat[0]);
        vecB[1] = 0.0f;
        ml_getdiff_vec3f(vecB, mat[0], mat[1]);
        normal[1] = 0.0f;
        ml_getdiff_vec3f(normal, mat[2], mat[1]);
        f0 = normal[0];
        normal[0] = -normal[2];
        normal[2] = f0;
        c = ml_vec3f_dot_product(vecA, normal);
        if (c == 0.0f) {
            c = D_801254A0;
        }
        t = -ml_vec3f_dot_product(vecB, normal) / c;
        ml_vec3f_assign_value(point, vecA[0] * t + mat[0][0], 0.0f, vecA[2] * t + mat[0][2]);
        ml_getdiff_vec3f(vecC, point, mat[1]);
        t = ml_vec3f_magnitude(vecC) / (ml_vec3f_magnitude(normal) + D_801254A4);
        for (i = 0; i < 3; i++) {
            out[i] = (ints[2][i] - ints[1][i]) * t + ints[1][i];
        }
        ml_getdiff_vec3f(vecC, point, mat[0]);
        t = 1.0f - ml_vec3f_magnitude(vecA) / (ml_vec3f_magnitude(vecC) + D_801254A8);
        for (i = 0; i < 3; i++) {
            out[i] = (ints[0][i] - out[i]) * t + out[i];
        }
    }
    t = func_800962D4(arg0) / 1000.0f;
    for (i = 0; i < 3; i++) {
        out[i] = (255.0f - out[i]) * t + out[i];
    }
    for (i = 0; i < 3; i++) {
        if (255.0f < out[i]) {
            out[i] = 255.0f;
        }
        if (out[i] < 0.0f) {
            out[i] = 0.0f;
        }
    }
    if (func_80091E80(arg0, 4)) {
        unk = func_800965D4(arg0);
        if (unk != NULL) {
            actor = func_80106790(unk);
            _subaddiefade_entrypoint_9(actor, fade);
            for (i = 0; i < 3; i++) {
                out[i] = (f32)((fade[i] * (s32)out[i]) >> 8);
            }
        }
    }
    if (UNK108(arg0)->unk0 == 1) {
        v = 50;
    } else if (func_800F40EC(arg0) != 0) {
        v = 250;
    } else {
        v = 200;
    }
    if (flags & 0x4000000) {
        out[0] = (out[0] + out[1] + out[2]) * (255.0f - v) * D_801254AC + v;
        out[1] = out[0];
        out[2] = out[0];
    } else {
        out[0] = out[0] * (255.0f - v) * D_801254B0 + v;
        out[1] = out[1] * (255.0f - v) * D_801254B0 + v;
        out[2] = out[2] * (255.0f - v) * D_801254B0 + v;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1F0C.s")
#else
// NONMATCHING: argument home-slot reload missing; prologue order (ra save) differs
void func_800A1F0C(PlayerState* arg0, s32* arg1)
{
    Unk80108* p = UNK108(arg0);

    ml_vec3i_assign_value(arg1, (s32)(p->unk4 + 0.5f), (s32)(p->unk8 + 0.5f), (s32)(p->unkC + 0.5f));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1F78.s")
#else
// NONMATCHING: loop test at top vs bottom; register allocation and store order differ
void func_800A1F78(PlayerState* arg0)
{
    Unk80108* p;
    s16* v1;
    s16 a0;

    map_getCurrent();
    p = UNK108(arg0);
    p->unk4 = 255.0f;
    p->unk8 = 255.0f;
    p->unkC = 255.0f;
    p->unk0 = 1;
    v1 = D_80119260;
    a0 = v1[0];
    if (a0 != 0)
    {
        do
        {
            if ((s32)p == a0)
            {
                UNK108(arg0)->unk0 = 2;
                break;
            }
            v1++;
            a0 = v1[0];
        } while (a0 != 0);
    }
    UNK108(arg0)->unk1 = UNK108(arg0)->unk0;
}
#endif

void func_800A2018(PlayerState* self, s32 arg1)
{
    Unk80108* p;
    u8 v1;

    if (arg1 == -1)
    {
        p = UNK108(self);
        p->unk0 = p->unk1;
    }
    else
    {
        p = UNK108(self);
        v1 = p->unk0;
        if (arg1 != v1)
        {
            p->unk1 = v1;
            UNK108(self)->unk0 = arg1;
        }
    }
}

void func_800A2058(PlayerState* self)
{
}

void func_800A2060(PlayerState* self)
{
    s32 i;
    f32 sp38[3];

    switch (UNK108(self)->unk0)
    {
    case 0:
        ml_vec3f_assign_value(sp38, 255.0f, 255.0f, 255.0f);
        break;
    case 3:
        ml_vec3f_copy(sp38, &UNK108(self)->unk4);
        break;
    default:
        if (func_800965C8(self) != 0)
        {
            func_800A1968(self, (s32*)sp38);
        }
        else
        {
            ml_vec3f_copy(sp38, &UNK108(self)->unk4);
        }
        break;
    }

    for (i = 0; i < 3; i++)
    {
        if (UNK108V(self)->vec[i] < sp38[i])
        {
            UNK108V(self)->vec[i] = UNK108V(self)->vec[i] + 40.0f;
            if (sp38[i] < UNK108V(self)->vec[i])
            {
                UNK108V(self)->vec[i] = sp38[i];
            }
        }
        else if (sp38[i] < UNK108V(self)->vec[i])
        {
            UNK108V(self)->vec[i] = UNK108V(self)->vec[i] - 40.0f;
            if (UNK108V(self)->vec[i] < sp38[i])
            {
                UNK108V(self)->vec[i] = sp38[i];
            }
        }
    }
}

