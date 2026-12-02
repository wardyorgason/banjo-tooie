#include "core2/1EA3AA0.h"

#define FOFF(p, off) (*(f32 *)((u8 *)(p) + (off)))

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA1B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA218.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA2A8.s")

void func_800CA314(void* arg0, void* arg1)
{
    aligned4_memcpy(arg0, arg1, 0x168);
}

extern void func_800CA440(void *);

s32 func_800CA334(void)
{
    void *sp1C;

    sp1C = heap_alloc(0x168);
    func_800CA440(sp1C);
    return (s32)sp1C;
}

void func_800CA364(void* arg0) 
{
    heap_free(arg0);
}

void* func_800CA384(void* arg0) 
{
    return defrag(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA3A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA3F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA440.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA510.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA558.s")

//dupe
void func_800CA5B8(f32* dst, f32* src)
{
    ml_vec3f_copy(dst,src);
}

//dupe
void func_800CA5D8(f32* dst, s32* src)
{
    ml_vec3i_to_vec3f(dst,src);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA5F8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA628.s")

void func_800CA668(void *arg0, f32 *arg1) {
    ml_vec3f_copy(&FOFF(arg0, 0x18), arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA688.s")

void func_800CA6C0(void *arg0, f32 arg1, f32 arg2) {
    FOFF(arg0, 0xEC) = arg1;
    FOFF(arg0, 0xF0) = arg2;
}

void func_800CA6D4(void *arg0, f32 *arg1, f32 *arg2) {
    *arg1 = FOFF(arg0, 0xEC);
    *arg2 = FOFF(arg0, 0xF0);
}

f32 func_800CA6E8(f32 *arg0) {
    return arg0[0x164 / 4];
}

void func_800CA6F0(void *arg0, f32 arg1) {
    FOFF(arg0, 0x164) = arg1;
}

f32 func_800CA6FC(void *arg0) {
    return FOFF(arg0, 0xE8);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA704.s")

void func_800CA740(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, arg0 + 3);
}

f32 func_800CA768(f32 *arg0, f32 *arg1)
{
    return ml_vec3f_distance(arg1, arg0);
}

f32 func_800CA794(void *arg0) {
    return FOFF(arg0, 0xE4);
}

f32 func_800CA79C(void *arg0) {
    return FOFF(arg0, 0xF4);
}

void *func_800CA7A4(void *arg0) {
    return (u8 *)arg0 + 0x64;
}

MtxF *func_800CA7AC(s32 arg0) {
    return (MtxF *)(arg0 + 0xA4);
}

f32 func_800CA7B4(void *arg0) {
    return FOFF(arg0, 0xEC);
}

void func_800CA7BC(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    *arg1 = FOFF(arg0, 0xE4);
    *arg2 = FOFF(arg0, 0xE8);
    *arg3 = FOFF(arg0, 0xEC);
    *arg4 = FOFF(arg0, 0xF0);
}

f32 func_800CA7E4(s32 arg0, f32 *arg1)
{
    ml_vec3f_copy(arg1, (f32 *)arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA810.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA8B4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA8F4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CA934.s")

void func_800CA9D8(f32 *arg0, s32 *arg1)
{
    ml_vec3f_copy((f32 *)arg1, arg0 + 6);
}

void func_800CAA00(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = FOFF(arg0, 0x18);
    *arg2 = FOFF(arg0, 0x1C);
    *arg3 = FOFF(arg0, 0x20);
}

f32 func_800CAA1C(s32 arg0) {
    return FOFF(arg0, 0x1C);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAA24.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAB70.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CACEC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAD9C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAEA4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAF00.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CAF34.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CB0E8.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EA3AA0/func_800CB124.s")
