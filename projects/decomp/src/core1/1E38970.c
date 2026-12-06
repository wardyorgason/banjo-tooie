#include "common.h"

typedef struct ListNode1E38970 {
    struct ListNode1E38970 *unk0;
    struct ListNode1E38970 *unk4;
} ListNode1E38970;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38970/func_80020E40.s")
#else
// NONMATCHING: -O0 original: stores scheduled in the other order and a1->unk0 reloaded instead of reused
void func_80020E40(void *arg0, void *arg1) {
    ListNode1E38970 *n0 = arg0;
    ListNode1E38970 *n1 = arg1;

    n0->unk0 = n1->unk0;
    n0->unk4 = n1;
    if (n1->unk0 != NULL) {
        n1->unk0->unk4 = n0;
    }
    n1->unk0 = n0;
}
#endif

void func_80020E6C(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E38970/func_80020E74.s")
#else
// NONMATCHING: -O0 original: fields reloaded at every use and branch delay slots left unfilled (beqz+nop vs beqzl)
void func_80020E74(void *arg0) {
    ListNode1E38970 *n = arg0;

    if (n->unk0 != NULL) {
        n->unk0->unk4 = n->unk4;
    }
    if (n->unk4 != NULL) {
        n->unk4->unk0 = n->unk0;
    }
}
#endif

void func_80020EAC(void) {
}
