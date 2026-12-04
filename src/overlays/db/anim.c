#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} DbAnimHdr;

u8 *func_800B2190(void *);
s32 func_80100480(s32, s32);
s32 func_800ADE2C(s32, s32);
void func_80116568(s32, void *, void *, s32);
s32 func_800B2344(s32);
extern void osWritebackDCache(void *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/anim/dbanim_entrypoint_0.s")
#else
// NONMATCHING: register allocation, addu operand order, delay slots only
typedef struct {
    s16 unk0;
    s16 unk2;
} DbAnimHdr;

void dbanim_entrypoint_0(DbAnimHdr *arg0, void *arg1, void *arg2)
{
    s16 *p;
    s16 *q;
    s16 *r;
    s16 *src;
    s16 *dst;
    u8 *verts;
    s32 i;
    s16 idx;

    verts = func_800B2190(arg1);
    p = (s16 *)((u8 *)arg0 + 4);
    i = 0;
    if (arg0->unk2 > 0)
    {
        do
        {
            src = (s16 *)func_80100480(4, p[1]);
            q = (s16 *)((u8 *)p + 6);
            func_80116568(func_800ADE2C(arg2, p[0]), q, src, p[1]);
            r = q + p[1] * 3;
            if (arg0->unk0 != 0)
            {
                r = (s16 *)((u8 *)r + p[2] * 4);
            }
            idx = r[0];
            while (idx >= -1)
            {
                if (idx == -1)
                {
                    src = (s16 *)((u8 *)src + 6);
                }
                else
                {
                    dst = (s16 *)(verts + idx * 16);
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                }
                idx = r[1];
                r++;
            }
            i++;
            p = (s16 *)((u8 *)r + 2);
        } while (i < arg0->unk2);
    }
    osWritebackDCache(verts, func_800B2344(arg1) * 16);
}
#endif

void func_801163B0(void *, s32, void *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/anim/dbanim_entrypoint_1.s")
#else
// NONMATCHING: register allocation, one load hoisted into a delay slot, beqzl
void dbanim_entrypoint_1(DbAnimHdr *arg0, void *arg1, void *arg2, u8 *arg3)
{
    s16 *p;
    s16 *q;
    s16 *r;
    f32 *f;
    s16 *src;
    s16 *dst;
    u8 *verts;
    u8 *o;
    s32 i;
    s16 idx;
    s32 n;

    verts = func_800B2190(arg1);
    p = (s16 *)((u8 *)arg0 + 4);
    i = 0;
    if (arg0->unk2 > 0)
    {
        do
        {
            src = (s16 *)func_80100480(4, p[1]);
            q = (s16 *)((u8 *)p + 6);
            func_80116568(func_800ADE2C(arg2, p[0]), q, src, p[1]);
            r = q + p[1] * 3;
            f = (f32 *)func_80100480(2, p[2]);
            func_801163B0(r, func_800ADE2C(arg2, p[0]), f, p[2]);
            r += p[2] * 2;
            idx = r[0];
            while (idx >= -1)
            {
                if (r[0] == -1)
                {
                    src = (s16 *)((u8 *)src + 6);
                }
                else
                {
                    dst = (s16 *)(verts + idx * 16);
                    dst[0] = src[0];
                    dst[1] = src[1];
                    dst[2] = src[2];
                    o = arg3 + r[0] * 4;
                    o[0] = (s8)(f[0] * 127.0f);
                    o[1] = (s8)(f[1] * 127.0f);
                    o[2] = (s8)(f[2] * 127.0f);
                    f += 3;
                }
                idx = r[1];
                r++;
            }
            i++;
            p = (s16 *)((u8 *)r + 2);
        } while (i < arg0->unk2);
    }
    n = func_800B2344(arg1);
    osWritebackDCache(verts, n * 16);
    osWritebackDCache(arg3, n * 4);
}
#endif
