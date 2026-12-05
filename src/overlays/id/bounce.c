#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} IdBounceState;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} IdBounceRec;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    u8 pad8[8];
} IdBouncePt;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    f32 unk4[3];
    u8 pad10[0xC];
    f32 unk1C;
    f32 unk20;
    f32 *unk24;
    f32 *unk28;
    f32 *unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54[3];
    f32 unk60;
} IdBounce;

extern s32 D_80800E50_idbounce[];
extern u8 D_8013546C[];

extern s32 activePlayer_getTransformation(void);
extern u32 character_getActiveIndex(void);
extern s32 character_isStable(s32);
extern s32 func_800F55FC(s32);
extern void func_800F83E4(s32, f32);
extern void func_800F5D70(s32, f32 *);
extern void character_getCoords(s32, f32 *);
extern void ml_vec3f_subtract(f32 *, f32 *);
extern void ml_vec3f_apply_scale(f32 *, f32);
extern void ml_vec3f_copy(f32 *, f32 *);
extern void *heap_alloc(s32);
extern void heap_free(void *);
extern f32 time_getDelta(void);
extern f32 sqrtf(f32);
extern s32 func_80106314(void);
extern Actor *func_80106790(Unk80132ED0 *);
extern s32 map_getCurrent(void);
extern s16 _glidmake_entrypoint_3(s32, s32);
extern void _glid_entrypoint_0(s32, s32, void *, void *);
extern void _glid_entrypoint_1(s32, s32, void *, void *);
extern void _idbounce_entrypoint_0();
extern void _idbounce_entrypoint_1();
extern void _idbounce_entrypoint_2();

f32 func_80800000_idbounce(void);
s32 func_80800874_idbounce(s32);
s32 func_808008B4_idbounce(void);
void idbounce_entrypoint_0(s32, s16 *, s16 *, s32, IdBounce *, s32);
void idbounce_entrypoint_1(s32, IdBouncePt *, IdBouncePt *, s32, IdBounce *, s32);
void idbounce_entrypoint_3(IdBounce *);
void idbounce_entrypoint_4(IdBounce *, s32, s32, s32, s32);
void idbounce_entrypoint_5(IdBounce *, s32, s32);
void idbounce_entrypoint_6(void);
void idbounce_entrypoint_7(void);

f32 func_80800000_idbounce(void)
{
    s32 t;

    t = activePlayer_getTransformation();
    switch (t) {
    case 0x11:
        return 0.1f;
    case 0xA:
        return 0.7f;
    case 0xB:
        return 0.4f;
    }
    return 1.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_0.s")
#else
// NONMATCHING: frame 136 vs 128; sqrtf result spilled to the stack instead of kept in $f30; the
// source pointer and the global D_8013546C+0x14 base are recomputed per access instead of kept in
// s4/s2; force negation built as mul(f24 = -radius ...) with add.s instead of sub.s from 0.0f
void idbounce_entrypoint_0(s32 arg0, s16 *arg1, s16 *arg2, s32 arg3, IdBounce *b, s32 arg5)
{
    u8 *st;
    IdBouncePt *end;
    IdBouncePt *p;
    IdBouncePt *q;
    f32 y0;
    f32 z0;
    f32 radius;
    f32 yScale;
    f32 zScale;
    f32 damp;
    f32 dist;
    f32 force;
    f32 dx;
    f32 dz;
    f32 vel;

    end = (IdBouncePt *)arg2 + arg3;
    y0 = b->unk4[0];
    z0 = b->unk4[2];
    yScale = b->unk40;
    radius = b->unk20;
    zScale = b->unk44;
    damp = b->unk1C;
    q = arg1;
    p = arg2;
    st = D_8013546C + 0x14;
    if (p < end) {
        do {
            force = 0.0f;
            if (st[1] != 0) {
                dx = (f32)p->unk0 - y0;
                dz = (f32)p->unk4 - z0;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < b->unk34) {
                    force = 0.0f - radius;
                } else if (dist < b->unk38) {
                    force = 0.0f - radius * (1.0f - (dist - b->unk34) * b->unk3C);
                }
            }
            vel = b->unk28[0];
            b->unk28[0] = vel + (force + ((f32)(q->unk2 - p->unk2) * yScale - vel * zScale)) * damp;
            p->unk2 = (s16)(s32)((f32)p->unk2 + b->unk28[0] * damp);
            if (st[1] != 0 && st[2] == 0 && dist < b->unk34) {
                vel = b->unk28[0];
                if (2000.0f < vel) {
                    vel = 2000.0f;
                }
                func_800F83E4(character_getActiveIndex(), vel);
                st[2] = 1;
            }
            q++;
            p++;
            b->unk28++;
        } while (p < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_1.s")
#else
// NONMATCHING: sqrtf result spilled to a stack slot instead of kept in $f30, and one dead compare dropped
void idbounce_entrypoint_1(s32 arg0, IdBouncePt *arg1, IdBouncePt *arg2, s32 arg3, IdBounce *b, s32 arg5)
{
    u8 *st;
    IdBouncePt *end;
    IdBouncePt *p;
    IdBouncePt *q;
    f32 y0;
    f32 z0;
    f32 yScale;
    f32 radius;
    f32 zScale;
    f32 dist;
    f32 damp;
    f32 force;
    f32 dx;
    f32 dz;
    f32 vel;
    u8 flag;

    end = arg2 + arg3;
    y0 = b->unk4[0];
    z0 = b->unk4[2];
    yScale = b->unk40;
    radius = b->unk20;
    zScale = b->unk44;
    damp = b->unk1C;
    st = D_8013546C + 0x14;
    q = arg1;
    p = arg2;
    if (p < end) {
        do {
            force = 0.0f;
            if (st[1] != 0) {
                dx = (f32)p->unk0 - y0;
                dz = (f32)p->unk4 - z0;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < b->unk34) {
                    force = 0.0f - radius;
                } else if (dist < b->unk38) {
                    force = 0.0f - radius * (1.0f - (dist - b->unk34) * b->unk3C);
                }
            }
            vel = b->unk28[0];
            b->unk28[0] = vel + (force + ((f32)(q->unk2 - p->unk2) * yScale - vel * zScale)) * damp;
            p->unk2 = (s16)(s32)((f32)p->unk2 + b->unk28[0] * damp);
            if (st[1] != 0) {
                flag = st[2];
                if (flag == 0 && dist < b->unk34) {
                    vel = b->unk28[0] / b->unk50;
                    if (flag == 0) {
                        if (vel > 2000.0f) {
                            vel = 2000.0f;
                        }
                        func_800F83E4(character_getActiveIndex(), vel);
                        st[2] = 1;
                    }
                }
            }
            q++;
            if (p->unk2 < 0) {
                p->unk2 = 0;
            }
            p++;
            b->unk28++;
        } while (p < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_2.s")
#else
// NONMATCHING: sqrtf result spilled to a stack slot instead of kept in $f0/$f12; global base rematerialised
void idbounce_entrypoint_2(s32 arg0, IdBouncePt *arg1, IdBouncePt *arg2, s32 arg3, IdBounce *b, s32 arg5)
{
    u8 *st;
    IdBouncePt *end;
    IdBouncePt *p;
    IdBouncePt *q;
    IdBouncePt *r;
    f32 y0;
    f32 z0;
    f32 yScale;
    f32 zScale;
    f32 damp;
    f32 radius;
    f32 dist;
    f32 force;
    f32 dx;
    f32 dz;
    f32 vel;
    f32 v;
    u32 isTwo;
    u8 flag;

    end = arg1 + arg3;
    z0 = b->unk4[2];
    y0 = b->unk4[0];
    yScale = b->unk40;
    radius = b->unk20;
    zScale = b->unk44;
    isTwo = (b->unk0 == 2);
    q = arg0;
    r = arg1;
    p = arg2;
    damp = b->unk1C;
    st = D_8013546C + 0x14;
    if (r < end) {
        do {
            force = 0.0f;
            if (st[1] != 0) {
                dx = (f32)p->unk0 - y0;
                dz = (f32)p->unk4 - z0;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < b->unk34) {
                    force = 0.0f - radius;
                } else if (dist < b->unk38) {
                    force = 0.0f - radius * (1.0f - (dist - b->unk34) * b->unk3C);
                }
            }
            vel = b->unk28[0];
            b->unk28[0] = vel + (force + ((f32)(q->unk2 - p->unk2) * yScale - vel * zScale)) * damp;
            r->unk2 = (s16)(s32)((f32)p->unk2 + b->unk28[0] * damp);
            if (st[1] != 0) {
                flag = st[2];
                if (flag == 0 && dist < b->unk34) {
                    v = b->unk28[0];
                    if (v < 0.0f) {
                        v = v / b->unk50;
                    } else if (v < 10.0f * b->unk50) {
                        v = -1.0f;
                    } else if (b->unk48 < v) {
                        v = v * b->unk4C;
                    } else {
                        v = v / b->unk50;
                    }
                    if (flag == 0) {
                        if (v > 2000.0f) {
                            v = 2000.0f;
                        }
                        func_800F83E4(character_getActiveIndex(), v);
                        st[2] = 1;
                    }
                }
            }
            q++;
            if (isTwo != 0 && r->unk2 < 0) {
                r->unk2 = 0;
            }
            r++;
            p++;
            b->unk28++;
        } while (r < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/func_80800874_idbounce.s")
#else
// NONMATCHING: the second &D_80800E50_idbounce lui/addiu pair is CSE'd into one, so the
// first *p load uses the same base; branch sense is inverted (bne/beq with the loop back-edge
// as bnel) and -1 sits in a3 rather than a1
s32 func_80800874_idbounce(s32 arg0)
{
    s32 *p;
    s32 *q;
    s32 v;

    p = D_80800E50_idbounce;
    if (*p != -1) {
        q = D_80800E50_idbounce;
        v = *q;
        while (arg0 != v) {
            p += 8;
            v = *p;
            if (v == -1) {
                break;
            }
        }
    }
    return (s32)p;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/func_808008B4_idbounce.s")
#else
// NONMATCHING: branch sense inverted (original bnez + li v0,1 in delay slot; ours beqz + move) with the same logic
s32 func_808008B4_idbounce(void)
{
    s32 idx;
    s32 flags;

    idx = character_getActiveIndex();
    if (!character_isStable(idx)) {
        return 0;
    }
    flags = func_800F55FC(idx);
    if (flags & 0x8000) {
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_3.s")
#else
// NONMATCHING: the last two stores (addiu t7 / sb) sit before lw ra / addiu sp instead of in the jr delay slot
void idbounce_entrypoint_3(IdBounce *arg0)
{
    u8 *p;

    heap_free(arg0->unk24);
    p = D_8013546C;
    p += 0x14;
    p[3]--;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_4.s")
#else
// NONMATCHING: -2700.0f lands in .rodata not R_80800E3C_idbounce; count spilled to sp+0x20 instead of
// sp+0x28; zero in $f2 not $f0; map switch emits bne+inline arm instead of beql with the else arm
// out of line; the seven scale multiplies are scheduled in a different order
void idbounce_entrypoint_4(IdBounce *b, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    IdBounceRec *rec;
    u8 *p;
    Actor *actor;
    s32 count;
    s32 map;
    u32 id;

    rec = (IdBounceRec *)func_80800874_idbounce(arg1);
    count = _glidmake_entrypoint_3(arg2, arg3);
    b->unk24 = heap_alloc(count << 2);
    b->unk28 = b->unk24;
    b->unk2C = &b->unk24[count];
    while (b->unk28 < b->unk2C) {
        *b->unk28 = 0.0f;
        b->unk28 = b->unk28 + 1;
    }
    b->unk20 = 0.0f;
    b->unk30 = -rec->unk4 / -2700.0f;
    b->unk34 = rec->unk8;
    b->unk38 = rec->unkC;
    b->unk40 = rec->unk10;
    b->unk44 = rec->unk14;
    b->unk48 = rec->unk18;
    b->unk4C = rec->unk1C;
    if (arg4 == 4) {
        actor = func_80106790((Unk80132ED0 *)func_80106314());
        b->unk50 = 1.0f / actor->scale;
        ml_vec3f_copy(b->unk54, actor->position);
        id = actor->unk6C_9;
        switch (id) {
        case 0x34C:
            b->unk0 = 2;
            break;
        case 0x47E:
        case 0x4C4:
        case 0x4C5:
        case 0x4C6:
        case 0x4C7:
        case 0x50B:
        case 0x50C:
        case 0x531:
            b->unk0 = 3;
            break;
        default:
            b->unk0 = 1;
            break;
        }
    } else {
        b->unk54[2] = 0.0f;
        b->unk54[1] = 0.0f;
        b->unk54[0] = 0.0f;
        map = map_getCurrent();
        if (map == 0xE2 || map == 0xE4 || map == 0xE5 || map == 0xF8 || map == 0x138) {
            b->unk0 = 3;
            b->unk50 = 1.0f;
        } else {
            b->unk50 = 0.0f;
            b->unk0 = 0;
        }
    }
    if (b->unk50 != 0.0f) {
        b->unk30 = b->unk30 * b->unk50;
        b->unk34 = b->unk34 * b->unk50;
        b->unk38 = b->unk38 * b->unk50;
        b->unk40 = b->unk40 * b->unk50;
        b->unk44 = b->unk44 * b->unk50;
        b->unk48 = b->unk48 * b->unk50;
        b->unk4C = b->unk4C / b->unk50;
    }
    b->unk3C = 1.0f / (rec->unkC - rec->unk8);
    p = D_8013546C;
    p += 0x14;
    p[3]++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_5.s")
#else
// NONMATCHING: one stack slot off; -2700.0f lands in .rodata not R_80800E40
void idbounce_entrypoint_5(IdBounce *arg0, s32 arg1, s32 arg2)
{
    f32 vec[3];
    f32 *pos;

    arg0->unk1C = time_getDelta();
    pos = arg0->unk4;
    character_getCoords(character_getActiveIndex(), pos);
    ml_vec3f_subtract(pos, arg0->unk54);
    if (arg0->unk50 != 0.0f) {
        ml_vec3f_apply_scale(pos, arg0->unk50);
    }
    arg0->unk20 = func_80800000_idbounce() * -arg0->unk30 * -2700.0f;
    if (D_8013546C[0x14] != 0) {
        func_800F5D70(character_getActiveIndex(), vec);
        arg0->unk20 -= arg0->unk30 * func_80800000_idbounce() * vec[1] / arg0->unk1C;
    }
    arg0->unk28 = arg0->unk24;
    switch (arg0->unk0) {
    case 0:
        _glid_entrypoint_0(arg1, arg2, _idbounce_entrypoint_0, arg0);
        break;
    case 1:
        _glid_entrypoint_0(arg1, arg2, _idbounce_entrypoint_1, arg0);
        break;
    case 2:
    case 3:
        _glid_entrypoint_1(arg1, arg2, _idbounce_entrypoint_2, arg0);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_6.s")
#else
// NONMATCHING: scheduling only: lui at (second store base) hoisted before sltiu, and sb v1 placed after lw ra
void idbounce_entrypoint_6(void)
{
    u8 *p;
    u32 v;
    s32 r;

    r = func_808008B4_idbounce();
    p = D_8013546C;
    p += 0x14;
    v = p[1];
    p[2] = 0;
    v = (v < 1);
    if (v != 0) {
        v = (u32)r != 0;
    }
    p[0] = v;
    D_8013546C[0x15] = r;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/bounce/idbounce_entrypoint_7.s")
#else
// NONMATCHING: prologue scheduled before the address computation
void idbounce_entrypoint_7(void)
{
    u8 *p;

    p = D_8013546C;
    p += 0x14;
    if (p[1] && !p[2]) {
        func_800F83E4(character_getActiveIndex(), -1.0f);
    }
}
#endif
