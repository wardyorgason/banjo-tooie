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

struct HeapHeader *func_8001BE94(s32 size) {
    struct HeapHeader *block = LAST_BLOCK()->header.prev;

    size = func_8001BD30(size > 0 ? size : 1);
    while ((!BLOCK_CAN_HOLD(block, size) || block->state != HEAP_BLOCK_STATE_EMPTY)
           && block->prev != &FIRST_BLOCK()->header) {
        block = block->prev;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (!BLOCK_CAN_HOLD(block, size)) {
        return NULL;
    }
    return block;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BF80.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001C070.s")

struct HeapHeader *func_8001C0A0(s32 size) {
    struct HeapHeader *block = FIRST_BLOCK()->header.next;

    size = func_8001BD30(size > 0 ? size : 1);
    while ((!BLOCK_CAN_HOLD(block, size) || block->state != HEAP_BLOCK_STATE_EMPTY)
           && block->next != &LAST_BLOCK()->header) {
        block = block->next;
    }
    if (block->state != HEAP_BLOCK_STATE_EMPTY) {
        return NULL;
    }
    if (!BLOCK_CAN_HOLD(block, size)) {
        return NULL;
    }
    return block;
}
