#include "core2/1EDDA60.h"

extern FreeList* D_80136E70;

void func_80104170(void)
{
	D_80136E70 = freelist_new(func_8008B4F4(), 0x20);
}

void func_801041A0(void)
{
    freelist_free(D_80136E70);
    D_80136E70 = NULL;
}

void func_801041C8()
{
    if(D_80136E70)
    {
       D_80136E70 = freelist_defrag(D_80136E70);
    }
}


void *func_8008B518(void *, s32);
void func_8008B5E8(void *);

void *func_80104200(s16 arg0)
{
    void *ret;

    if (arg0 != 0) {
        ret = freelist_at(D_80136E70, arg0);
    } else {
        ret = NULL;
    }
    return ret;
}

void *func_80104248(Actor *arg0)
{
    return func_80104200(*(s16 *)((u8 *)arg0 + 0x8C));
}

void *func_80104268(s16 *arg0)
{
    s32 idx = 0;
    void *p;

    p = freelist_next(&D_80136E70, &idx);
    func_8008B518(p, 0);
    *arg0 = idx;
    return p;
}

void *func_801042B8(Actor *arg0)
{
    return func_80104268((s16 *)((u8 *)arg0 + 0x8C));
}

void func_801042D8(s16 *arg0)
{
    void *p;

    p = func_80104200(*arg0);
    if (p != NULL) {
        func_8008B5E8(p);
        freelist_erase(D_80136E70, *arg0);
        *arg0 = 0;
    }
}

void func_80104328(Actor *arg0)
{
    func_801042D8((s16 *)((u8 *)arg0 + 0x8C));
}
