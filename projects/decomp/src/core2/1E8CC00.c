#include "common.h"

typedef struct {
    f32 unk0[3];
    s32 unkC[3];
    f32 unk18;
} Unk800B3310Elem;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    Unk800B3310Elem *unk10;
    Unk800B3310Elem *unk14;
    Unk800B3310Elem unk18[1];
} Unk800B3310;

s32 func_800B36C0(Unk800B3310 *, f32 *, s32 *, f32);
void func_800B38C8();
void *heap_alloc(s32 size);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void aligned4_memcpy(void* dst, void* src, int length);
void* defrag(void* mem);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C8800(s32, f32 *);
void func_800C8898(s32, f32 *);
void func_800C8900(s32, s32 *);
f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
Unk800B3310Elem *func_800B3390(Unk800B3310 *arg0, f32 arg1);
s32 func_800B3784(Unk800B3310 *arg0);
void func_800C8960(f32 *, f32 *);

Unk800B3310 *func_800B3310(s32 arg0)
{
    Unk800B3310 *ptr;

    ptr = (Unk800B3310 *)heap_alloc(arg0 * sizeof(Unk800B3310Elem) + 0x18);
    func_800B38C8(ptr);
    ptr->unk10 = ptr->unk18;
    ptr->unk14 = ptr->unk10 + arg0;
    ptr->unkC = arg0;
    return ptr;
}

void func_800B3370(void* arg0) 
{
    heap_free(arg0);
}
Unk800B3310Elem *func_800B3390(Unk800B3310 *arg0, f32 arg1)
{
    Unk800B3310Elem *elem;
    s32 size;
    u32 *dst;
    u32 *src;
    s32 n;

    size = sizeof(Unk800B3310Elem);
    for (elem = arg0->unk18; elem < arg0->unk10; elem++)
    {
        if (arg1 < elem->unk18)
        {
            break;
        }
    }
    if (elem == arg0->unk10)
    {
        if (arg0->unk10 < arg0->unk14)
        {
            arg0->unk10++;
            return elem;
        }
        return NULL;
    }
    if (arg0->unk10 == arg0->unk14)
    {
        arg0->unk10--;
    }
    dst = (u32 *)(arg0->unk10 + 1);
    src = (u32 *)arg0->unk10;
    n = (((u8 *)arg0->unk10 - (u8 *)elem) / size) * size;
    dst--;
    src--;
    while (n > 0)
    {
        n -= 4;
        *dst-- = *src--;
    }
    arg0->unk10++;
    return elem;
}

s32 func_800B3494(Unk800B3310 *arg0, f32 *arg1, f32 arg2)
{
    s32 iter;
    Unk800B3310Elem *elem;
    f32 dist;
    s32 i;
    f32 sp8C[3];
    f32 sp80[3];
    f32 sp74[3];
    s32 sp68[3];
    f32 scale;

    arg0->unk10 = arg0->unk18;
    for (iter = func_800C8760(0, 1); iter != 0; iter = func_800C878C(iter, 0, 1))
    {
        func_800C8800(iter, sp80);
        func_800C8898(iter, sp74);
        ml_getdiff_vec3f(sp8C, sp80, arg1);
        dist = ml_vec3f_magnitude(sp8C);
        if (sp74[1] + arg2 <= dist)
        {
            continue;
        }
        elem = func_800B3390(arg0, dist);
        if (elem == NULL)
        {
            continue;
        }
        elem->unk18 = dist;
        scale = 1.0f / dist;
        for (i = 0; i < 3; i++)
        {
            elem->unk0[i] = sp8C[i] * scale;
        }
        dist -= arg2;
        func_800C8900(iter, sp68);
        if (dist <= sp74[0])
        {
            ml_vec3i_copy(elem->unkC, sp68);
            continue;
        }
        scale = 1.0f - (dist - sp74[0]) * sp74[2];
        for (i = 0; i < 3; i++)
        {
            elem->unkC[i] = sp68[i] * scale;
        }
    }
    return func_800B3784(arg0);
}

s32 func_800B36C0(Unk800B3310 *arg0, f32 *arg1, s32 *arg2, f32 arg3)
{
    Unk800B3310Elem *elem;

    elem = arg0->unk10;
    if (elem < arg0->unk14)
    {
        ml_vec3f_copy(elem->unk0, arg1);
        ml_vec3i_copy(arg0->unk10->unkC, arg2);
        arg0->unk10->unk18 = arg3;
        arg0->unk10++;
        return 1;
    }
    return 0;
}

void func_800B3748(Unk800B3310 *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    func_800C8960(sp18, sp24);
    func_800B36C0(arg0, sp24, (s32 *)sp18, 500.0f);
}

s32 func_800B3784(Unk800B3310 *arg0)
{
    return arg0->unk10 - arg0->unk18;
}

void func_800B37A4(Unk800B3310 *arg0, Unk800B3310Elem **arg1, Unk800B3310Elem **arg2)
{
    *arg1 = arg0->unk18;
    *arg2 = arg0->unk10;
}

void func_800B37B8(s32 *arg0, s32 *arg1)
{
    ml_vec3i_copy(arg1, arg0);
}

void func_800B37E4(Unk800B3310 *arg0, Unk800B3310 *arg1)
{
    Unk800B3310Elem *elem;

    arg0->unk10 = arg0->unk18;
    for (elem = arg1->unk18; (elem < arg1->unk10) && (arg0->unk10 < arg0->unk14); elem++)
    {
        aligned4_memcpy(arg0->unk10, elem, sizeof(Unk800B3310Elem));
        arg0->unk10++;
    }
    ml_vec3i_copy(arg0, arg1);
}

void func_800B388C(Unk800B3310 *arg0, s32 arg1)
{
    arg0->unk14 = &arg0->unk18[arg1];
}

void func_800B38A8()
{
    ml_vec3i_copy();
}

void func_800B38C8()
{
    func_800C87B8();
}

Unk800B3310 *func_800B38E8(Unk800B3310 *arg0)
{
    s32 sp1C;
    s32 sp18;
    Unk800B3310 *temp_v0;

    sp1C = arg0->unk10 - arg0->unk18;
    sp18 = arg0->unk14 - arg0->unk18;
    temp_v0 = (Unk800B3310 *)defrag(arg0);
    if (temp_v0 != arg0)
    {
        arg0 = temp_v0;
        arg0->unk10 = sp1C + arg0->unk18;
        arg0->unk14 = sp18 + arg0->unk18;
    }
    return arg0;
}
