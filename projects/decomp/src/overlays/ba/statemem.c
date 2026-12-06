#include "common.h"
#include "ba/statemem.h"
#include "core1/heap.h"

void bastatemem_entrypoint_0(PlayerState *self, s32 size) {
    self->kazfly = heap_alloc(size);
}

void bastatemem_entrypoint_1(PlayerState *self) {
    heap_free(self->kazfly);
    self->kazfly = NULL;
}

void bastatemem_entrypoint_2(s32 arg0) 
{
}
void bastatemem_entrypoint_3(PlayerState *self) {
    self->kazfly = NULL;
}
