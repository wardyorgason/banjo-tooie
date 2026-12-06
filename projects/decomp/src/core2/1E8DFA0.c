#include "common.h"

extern s32 *D_80127F10;
extern f32 D_80127F14;
extern s16 D_80127F18;
extern s16 D_80127F1A;
extern u8 D_80127F1C;
extern u8 D_80127F1D;

void *heap_alloc(s32 size);
void *defrag(void *mem);
void heap_free(void *mem);
void func_800BC358(s32, s32, s32);
void func_800BA2C4(s32);
void *heap_realloc(void *mem, s32 size);
s32 func_800BA2E8(s32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
void func_800B5450(s32);
f32 time_getDelta(void);

typedef struct {
    u16 unk0;
    u8 pad2[0xAA];
    s16 unkAC;
    s16 unkAE;
} Struct_800B46B0;

typedef struct {
    u8 pad0[0x8C];
    u8 *unk8C;
    u8 *unk90;
    u8 *unk94;
} Struct_800B5548;

s32 func_800B46B0(Struct_800B46B0 *arg0, s32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp2C[3];

    if (arg0->unkAC == -0x8000 && arg0->unkAE == 0x7FFF) {
        return func_800BEF00(arg2, arg3, sp2C, (arg0->unk0 & 0x100) ? 0x420021 : 0x400000);
    }
    if (arg0->unkAE != 0x7FFF && arg0->unkAE < arg3[1]) {
        arg3[1] = arg0->unkAE;
        return 1;
    }
    if (arg0->unkAC != -0x8000 && arg3[1] < arg0->unkAC) {
        arg3[1] = arg0->unkAC;
        return 1;
    }
    return 0;
}

extern f32 D_80125630;
void rare_memcpy(void *dst, void *src, int length);
f32 mlAbsF(f32);
f32 rand_fBounded(f32, f32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800C3FC0(s32, f32, s32);
s32 _idwater_entrypoint_1(void *);
void func_800B9B50(void *, s32);

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 pos[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 age;
    /* 0x20 */ s16 unk20[3];
    /* 0x26 */ s16 unk26[3];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 life;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 pad3A[2];
} Struct_800B4790_Particle;

typedef struct Struct_800B4790_Emitter {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u8 pad2[5];
    /* 0x07 */ u8 state;
    /* 0x08 */ u8 pad8[2];
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 padC[0xC];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 pad28[0x52 - 0x28];
    /* 0x52 */ u8 unk52;
    /* 0x53 */ u8 pad53;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ u8 pad5C[0x88 - 0x5C];
    /* 0x88 */ void *unk88;
    /* 0x8C */ Struct_800B4790_Particle *unk8C;
    /* 0x90 */ Struct_800B4790_Particle *unk90;
    /* 0x94 */ Struct_800B4790_Particle *unk94;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ u8 pad9A[0xAA - 0x9A];
    /* 0xAA */ s16 unkAA;
    /* 0xAC */ u8 padAC[4];
    /* 0xB0 */ f32 unkB0;
    /* 0xB4 */ f32 unkB4;
    /* 0xB8 */ f32 unkB8;
    /* 0xBC */ s32 unkBC;
    /* 0xC0 */ void (*unkC0)(struct Struct_800B4790_Emitter *, f32 *);
    /* 0xC4 */ u8 padC4[0xD0 - 0xC4];
    /* 0xD0 */ f32 unkD0;
} Struct_800B4790_Emitter;

#define B4790_KILL(em, p)                   \
    rare_memcpy((p), --(em)->unk90, 0x3C);  \
    if ((em)->state == 1) {                 \
        (em)->unk94--;                      \
    }

void func_800B4790(Struct_800B4790_Emitter *em);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B4790.s")
#else
// NONMATCHING: float register allocation (1.0f rematerialised vs kept in $f22 for the bounce clamp), scheduling and temp registers only
void func_800B4790(Struct_800B4790_Emitter *em) {
    Struct_800B4790_Particle *prev;
    Struct_800B4790_Particle *p;
    f32 dt;
    f32 maxAge;
    f32 ratio;
    f32 sp74[3];
    f32 sp68[3];
    s32 hit;
    f32 bounce;
    s16 *s3;
    s32 i;

    dt = time_getDelta();
    if (!D_80127F1C) {
        return;
    }
    for (p = em->unk8C; p < em->unk90;) {
        p->age += dt;
        maxAge = (f32)p->life * 0.00390625f;
        if (maxAge <= p->age) {
            B4790_KILL(em, p);
            continue;
        }
        ratio = p->age / maxAge;
        s3 = p->pos;
        if (ratio < em->unk18) {
            p->unkC = ratio / em->unk18;
        } else if (ratio <= em->unk1C) {
            p->unkC = 1.0f;
        } else {
            p->unkC = 1.0f - (ratio - em->unk1C) / (1.0f - em->unk1C);
        }
        p->unk30 = p->unk32 + (s32)(ratio * (f32)p->unk34 * 0.00390625f * 256.0f);
        if (em->unkA == 7) {
            switch (em->unk52) {
            case 0:
                break;
            case 1:
                p->unk2C = p->unk2C + (s32)((f32)p->unk2E * dt);
                if ((p->unk2C >> 8) >= em->unkB) {
                    p->unk2C = 0;
                }
                break;
            case 2:
                p->unk2C = p->unk2C + (s32)((f32)p->unk2E * dt);
                if ((p->unk2C >> 8) >= em->unkB) {
                    p->unk2C = (em->unkB << 8) - 0x100;
                }
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            p->pos[i] = (f32)p->pos[i] + (f32)p->unk26[i] * dt;
            p->unk10[i] = p->unk10[i] + (f32)p->unk20[i] * dt;
            p->unk26[i] = (f32)p->unk26[i] + (f32)p->unk0[i] * dt;
        }
        if (em->flags & 0x2000) {
            for (i = 0; i < 3; i++) {
                p->unk26[i] = (f32)p->unk26[i] * em->unkD0;
            }
        }
        if (em->flags & 0x4000) {
            for (i = 0; i < 3; i++) {
                p->unk10[i] = p->unk10[i] * em->unkD0;
            }
        }
        if (em->unk88 != NULL) {
            p->pos[1] = _idwater_entrypoint_1(em->unk88) + em->unk98;
        }
        ml_vec3s_to_vec3f(sp74, s3);
        if ((em->flags & 0x1000) && (s8)p->unk39 >= 0) {
            B4790_KILL(em, p);
            continue;
        }
        p->unk39 &= ~0x80;
        if (p->unk38 > 0) {
            ml_vec3f_assign_value(sp68, (f32)p->pos[0], (f32)p->pos[1] + 50.0f, (f32)p->pos[2]);
            hit = func_800B46B0((Struct_800B46B0 *)em, (s32)p, sp68, sp74);
            ml_vec3f_to_vec3s(s3, sp74);
            if (hit) {
                if (em->unkAA != 0) {
                    bounce = mlAbsF((f32)p->unk26[1]) * D_80125630;
                    if (bounce > 1.0f) {
                        bounce = 1.0f;
                    }
                    if (D_80127F14 == 0.0f) {
                        func_800C3FC0(em->unkAA, rand_fBounded(em->unkB4, em->unkB8), (s32)((f32)em->unkBC * bounce));
                        D_80127F14 = 0.25f;
                    }
                }
                p->pos[1] += 2;
                sp74[1] += 2.0f;
                p->unk26[1] = mlAbsF((f32)p->unk26[1]) * em->unkB0;
                if (em->flags & 0x80) {
                    p->unk26[0] = (f32)p->unk26[0] * em->unkB0;
                    p->unk26[2] = (f32)p->unk26[2] * em->unkB0;
                }
                if (!(em->flags & 2)) {
                    p->unk32 = (f32)p->unk32 * em->unkB0;
                    p->unk34 = (f32)p->unk34 * em->unkB0;
                }
                p->unk20[0] = (f32)p->unk20[0] * em->unkB0;
                p->unk20[1] = (f32)p->unk20[1] * em->unkB0;
                p->unk38--;
                p->unk20[2] = (f32)p->unk20[2] * em->unkB0;
                if (p->unk38 == 0) {
                    if (em->unkC0 != NULL) {
                        em->unkC0(em, sp74);
                    }
                    B4790_KILL(em, p);
                    continue;
                }
            }
        }
        p++;
    }
    if (0.0f < em->unk24) {
        em->unk24 -= dt;
        if (em->unk24 <= 0.0f) {
            em->state = 2;
        }
    }
    switch (em->state) {
    case 0:
        em->unk20 -= dt;
        if (em->unk20 <= 0.0f) {
            em->unk20 = rand_fBounded(em->unk54, em->unk58);
            if (em->unk90 < em->unk94) {
                prev = em->unk90;
                em->unk90++;
                func_800B9B50(em, (s32)prev);
            }
        }
        break;
    case 1:
        em->unk20 -= dt;
        if (em->unk20 <= 0.0f) {
            em->unk20 = rand_fBounded(em->unk54, em->unk58);
            if ((em->unk94 - em->unk90) > 0) {
                prev = em->unk90;
                em->unk90++;
                func_800B9B50(em, (s32)prev);
            } else {
                em->state = 2;
            }
        }
        break;
    }
}
#endif

void func_800B5028(void) {
    D_80127F10 = heap_alloc(0);
    D_80127F18 = 0;
}

void func_800B5054(void) {
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BA2C4(D_80127F10[i]);
    }
    heap_free(D_80127F10);
    D_80127F10 = NULL;
    D_80127F18 = 0;
    D_80127F1D = 0;
}

void func_800B50F0(void) {
    s32 i;
    u8 *p;

    if (D_80127F14 < time_getDelta()) {
        D_80127F14 = 0.0f;
    } else {
        D_80127F14 -= time_getDelta();
    }
    if (D_80127F10 != NULL) {
        for (i = 0; i < D_80127F18; i++) {
            p = (u8 *)D_80127F10[i];
            func_800B4790((Struct_800B4790_Emitter *)p);
            if (p[9] && p[7] == 2 && *(s32 *)(p + 0x8C) == *(s32 *)(p + 0x90)) {
                p[8] = 1;
            } else {
                p[8] = 0;
            }
        }
        for (i = 0; i < D_80127F18;) {
            if (((u8 *)D_80127F10[i])[8]) {
                func_800B5450(D_80127F10[i]);
            } else {
                i++;
            }
        }
    }
}

void func_800B525C(arg0)
s32 arg0;
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], arg0, 4);
    }
}

void func_800B52EC(arg0)
s32 arg0;
{
    s32 i;

    for (i = 0; i < D_80127F18; i++) {
        func_800BC358(D_80127F10[i], arg0, 0);
    }
}

void func_800B537C(s32 arg0)
{
    func_800B525C();
    func_800B52EC(arg0);
}
s32 func_800B53A4(s32 arg0) {
    D_80127F10 = heap_realloc(D_80127F10, ++D_80127F18 * sizeof(s32));
    D_80127F10[D_80127F18 - 1] = func_800BA2E8(arg0);
    ((u8 *)D_80127F10[D_80127F18 - 1])[9] = 1;
    return D_80127F10[D_80127F18 - 1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8DFA0/func_800B5450.s")
#else
// NONMATCHING: frame 40 vs 32, loop guard written as bnel vs slt/bnezl, base register re-materialised vs kept in $v1, sp+28 vs sp+24
void func_800B5450(s32 arg0)
{
    s32 *list;
    s32 i;
    s32 count;

    list = D_80127F10;
    i = 0;
    if (arg0 != list[0])
    {
        count = D_80127F18;
        if (count > 0)
        {
            do
            {
                i++;
                if (arg0 == list[i])
                {
                    break;
                }
            } while (i < count);
        }
    }
    if (i != D_80127F18)
    {
        func_800BA2C4(arg0);
        list = D_80127F10;
        list[i] = list[D_80127F18 - 1];
        D_80127F18--;
        D_80127F10 = heap_realloc(list, D_80127F18 * 4);
    }
}
#endif

void func_800B5534(s32 arg0) {
    ((u8 *)arg0)[9] = 0;
}

void func_800B553C(s32 arg0) {
    ((u8 *)arg0)[9] = 1;
}

s32 func_800B5548(Struct_800B5548 *arg0) {
    s32 i;
    u8 *old;

    if (arg0 != NULL) {
        old = (u8 *)arg0;
        for (i = 0; D_80127F10[i] != (s32)arg0 && i < D_80127F18; i++);
        arg0 = defrag(arg0);
        arg0->unk8C = (u8 *)arg0 + (arg0->unk8C - old);
        arg0->unk90 = (u8 *)arg0 + (arg0->unk90 - old);
        arg0->unk94 = (u8 *)arg0 + (arg0->unk94 - old);
        if (i < D_80127F18) {
            D_80127F10[i] = (s32)arg0;
        }
    }
    return (s32)arg0;
}

void func_800B562C(void) {
    D_80127F10 = defrag(D_80127F10);
}

void func_800B5654(s32 arg0, s32 arg1) {
    if (arg1 == 2) {
        D_80127F1C = 1;
    } else {
        D_80127F1C = 0;
    }
}

void func_800B5680(s32 arg0) {
    D_80127F1D = 1;
    D_80127F1A = arg0;
}

s32 func_800B5698(s16 *arg0) {
    if (D_80127F1D) {
        *arg0 = D_80127F1A;
        return 1;
    }
    return 0;
}
