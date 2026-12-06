#include "ba/dronemem.h"
#include "core1/heap.h"

void badronemem_entrypoint_0(PlayerState *self, s32 size) {
    self->unk18C = (s32)heap_alloc(size);
}

void badronemem_entrypoint_1(PlayerState *self) {
    heap_free((void *)self->unk18C);
    self->unk18C = 0;
}

void badronemem_entrypoint_2(s32 arg0) {}

void badronemem_entrypoint_3(PlayerState *self) {
    self->unk18C = 0;
}
