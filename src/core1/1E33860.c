#include "memory.h"

// __heap_align
s32 func_8001BD30(s32 size) {
    s32 misalign = size & 0xf;
    return(misalign) ? (size - misalign + 0x10) : size;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BD50.s")
#else
// NONMATCHING: only register allocation / scheduling differs (f4/f6/f8 vs mine)
s32 func_8001BD50(f32 arg0) {
    s32 largest;

    heap_largest_free(&largest);
    return (f32)largest < (f32)heap_bytes_free() * arg0 ? 1 : 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BDAC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BE94.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BF80.s")

struct EmptyHeapBlock* func_8001BF80(s32 size);

s32 func_8001C070(s32 arg0) {
    s32 ret;

    if (func_8001BF80(arg0) != NULL) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001C0A0.s")
