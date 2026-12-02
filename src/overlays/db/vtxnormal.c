#include "common.h"

s32 *dbvtxnormal_entrypoint_0(s32 *arg0, s32 arg1) {
    return &arg0[arg1];
}

void dbvtxnormal_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
s32 func_800B2840(void *);
s32 func_800B2344(s32);
void *func_800B27A0(void *);
void aligned4_memcpy(void *dst, void *src, int length);

void *dbvtxnormal_entrypoint_2(void *arg0) {
    void *dst;
    s32 size;

    size = func_800B2344(func_800B2840(arg0)) * 4;
    dst = heap_alloc(size);
    aligned4_memcpy(dst, func_800B27A0(arg0), size);
    return dst;
}
