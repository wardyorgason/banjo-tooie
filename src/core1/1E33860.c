#include "memory.h"

// __heap_align
s32 func_8001BD30(s32 size) {
    s32 misalign = size & 0xf;
    return(misalign) ? (size - misalign + 0x10) : size;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BD50.s")

void *func_8001BDAC(s32 *out, s32 n) {
    struct EmptyHeapBlock *block = LAST_BLOCK();

    for (; n != 0; n--) {
        block = block->prev_free;
        if (block == FIRST_BLOCK()) {
            return NULL;
        }
    }
    *out = GET_BLOCK_MEM_SIZE(&block->header);
    return GET_BLOCK_CONTENTS(block);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BE94.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BF80.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001C070.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001C0A0.s")
