#include "core2/1EB93C0.h"
#include "core1/heap.h"
#include "core1/1E32FE0.h"
#include "core2/1EB2C90.h"
#include "core2/1EC8070.h"
#include "memory.h"

typedef struct {
    f32 rot[4];
    f32 pos[3];
    f32 scale[3];
} BoneTransform_1EB93C0;

typedef struct {
    BoneTransform_1EB93C0 *ptr;
    s32 count;
    BoneTransform_1EB93C0 data[0x6D];
} BoneTransformList_1EB93C0;

void func_800D9600(f32 dst[4], f32 src[4]);
s32 func_800D97E8(f32[4], f32[4]);
void func_800D9AD4(f32[4], f32[4], f32[4], f32);

void func_800DFAD0(BoneTransformList_1EB93C0 *arg0) {
    BoneTransform_1EB93C0 *p;
    BoneTransform_1EB93C0 *end;

    p = arg0->ptr;
    end = p + arg0->count;
    for (; p < end; p++) {
        p->rot[0] = p->rot[1] = p->rot[2] = 0.0f;
        p->rot[3] = 1;
        p->pos[0] = p->pos[1] = p->pos[2] = 1.0f;
        p->scale[0] = p->scale[1] = p->scale[2] = 0.0f;
    }
}

void func_800DFB40(BoneTransformList_1EB93C0 *arg0, s32 arg1, f32 arg2[4]) {
    func_800D9600(arg2, arg0->ptr[arg1].rot);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB93C0/func_800DFB7C.s")
#else
// NONMATCHING: register numbers only, and the cached pointer spills to 0x1C not 0x18
void func_800DFB7C(BoneTransformList_1EB93C0 *arg0, s32 arg1, f32 arg2[4], f32 arg3[3], f32 arg4[3]) {
    BoneTransform_1EB93C0 *p;

    p = &arg0->ptr[arg1];
    func_800D9600(arg2, p->rot);
    ml_vec3f_copy(arg3, p->pos);
    ml_vec3f_copy(arg4, p->scale);
}
#endif

void func_800DFBE0(BoneTransformList_1EB93C0 *arg0, s32 arg1, f32 arg2[3]) {
    ml_vec3f_copy(arg2, arg0->ptr[arg1].pos);
}

void func_800DFC20(BoneTransformList_1EB93C0 *arg0, s32 arg1, f32 arg2[3]) {
    ml_vec3f_copy(arg2, arg0->ptr[arg1].scale);
}

void func_800DFC60(void* arg0)
{
    heap_free(arg0);
}
BoneTransformList_1EB93C0 *func_800DFC80(void) {
    BoneTransformList_1EB93C0 *l = heap_alloc(sizeof(BoneTransformList_1EB93C0));

    l->ptr = l->data;
    l->count = 0x6D;
    func_800DFAD0(l);
    return l;
}

void func_800DFCC0(s16 arg0) {
    func_8001B754(arg0);
}

void *func_800DFCE8(s16 arg0) {
    return func_8001B798(arg0);
}

s16 func_800DFD10(void) {
    s16 h = func_8001B668(1, sizeof(BoneTransformList_1EB93C0));
    BoneTransformList_1EB93C0 *l = func_8001B798(h);

    l->ptr = l->data;
    l->count = 0x6D;
    func_800DFAD0(l);
    return h;
}

void func_800DFD64(BoneTransformList_1EB93C0 *arg0, BoneTransformList_1EB93C0 *arg1, BoneTransformList_1EB93C0 *arg2, f32 arg3) {
    BoneTransform_1EB93C0 *d;
    BoneTransform_1EB93C0 *end;
    BoneTransform_1EB93C0 *a;
    BoneTransform_1EB93C0 *b;

    d = arg0->ptr;
    end = d + arg0->count;
    a = arg1->ptr;
    b = arg2->ptr;
    for (; d < end; d++, a++, b++) {
        if (func_800D97E8(a->rot, b->rot)) {
            func_800D9600(d->rot, a->rot);
        } else {
            func_800D9AD4(d->rot, a->rot, b->rot, arg3);
        }
        d->pos[0] = a->pos[0] + (b->pos[0] - a->pos[0]) * arg3;
        d->pos[1] = a->pos[1] + (b->pos[1] - a->pos[1]) * arg3;
        d->pos[2] = a->pos[2] + (b->pos[2] - a->pos[2]) * arg3;
        d->scale[0] = a->scale[0] + (b->scale[0] - a->scale[0]) * arg3;
        d->scale[1] = a->scale[1] + (b->scale[1] - a->scale[1]) * arg3;
        d->scale[2] = a->scale[2] + (b->scale[2] - a->scale[2]) * arg3;
    }
}

void func_800DFEA8(BoneTransformList_1EB93C0 *arg0, BoneTransformList_1EB93C0 *arg1) {
    BoneTransform_1EB93C0 *s;
    BoneTransform_1EB93C0 *end;
    BoneTransform_1EB93C0 *d;

    s = arg0->ptr;
    end = s + arg0->count;
    d = arg1->ptr;
    for (; s < end; s++, d++) {
        func_800D9600(d->rot, s->rot);
        ml_vec3f_copy(d->pos, s->pos);
        ml_vec3f_copy(d->scale, s->scale);
    }
}

void func_800DFF2C(s32 arg0, s32 arg1, f32 arg2[4]) {
    func_800D9600(((BoneTransformList_1EB93C0 *)arg0)->ptr[arg1].rot, arg2);
}

void func_800DFF64(BoneTransformList_1EB93C0 *arg0, s32 arg1, f32 arg2[3]) {
    ml_vec3f_copy(arg0->ptr[arg1].pos, arg2);
}

void func_800DFFA0(s32 arg0, s32 arg1, f32 *arg2) {
    ml_vec3f_copy((*(BoneTransformList_1EB93C0 **)&arg0)->ptr[arg1].scale, arg2);
}

void func_800DFFDC(s32 arg0, s32 arg1, f32 arg2[3]) {
    f32 sp18[4];

    func_800D93A0(sp18, arg2);
    func_800DFF2C(arg0, arg1, sp18);
}

BoneTransformList_1EB93C0 *func_800E0018(BoneTransformList_1EB93C0 *arg0) {
    arg0 = defrag(arg0);
    arg0->ptr = arg0->data;
    return arg0;
}

void func_800E0040(BoneTransformList_1EB93C0 *arg0) {
    arg0->ptr = arg0->data;
}
