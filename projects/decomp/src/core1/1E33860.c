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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33860/func_8001BF80.s")
#else
// NONMATCHING: only the result register in the tail differs (v1 vs a0)
struct EmptyHeapBlock* func_8001BF80(s32 size) {
    struct EmptyHeapBlock* cur_block;
    struct EmptyHeapBlock* ret;
    u32 aligned;

    cur_block = FIRST_BLOCK()->next_free;
    aligned = func_8001BD30(size > 0 ? size : 1);

    while (!BLOCK_CAN_HOLD(&cur_block->header, aligned) &&
           cur_block->next_free != LAST_BLOCK()) {
        cur_block = cur_block->next_free;
    }

    if (!BLOCK_CAN_HOLD(&cur_block->header, aligned)) {
        ret = NULL;
    } else {
        ret = cur_block;
    }
    return ret;
}
#endif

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
