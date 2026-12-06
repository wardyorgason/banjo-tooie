#include "common.h"

typedef struct {
    s16 size;
    s16 count;
    s16 head;
    s16 unk6;
} Pool;

typedef struct {
    s16 next;
    s16 len;
} PoolElem;

typedef struct {
    s16 size;
    s16 count;
    u8 data[1];
} PoolData;

void *func_800B39D0(void *arg0, s32 arg1)
{
    return &((PoolData *)arg0)->data[arg1 * ((PoolData *)arg0)->size];
}

void func_800B39E8(Pool *arg0)
{
    s16 *head;
    PoolElem *e;

    arg0->unk6 = 0;
    head = &arg0->head;
    if (arg0->count != 0) {
        *head = 1;
        e = func_800B39D0(arg0, *head);
        e->next = 0;
        e->len = arg0->count - 1;
    } else {
        arg0->head = 0;
    }
}

void func_800B3A40(void *arg0, PoolElem *arg1, s32 arg2, s32 arg3)
{
    PoolElem *e;
    PoolElem *n;

    e = func_800B39D0(arg0, arg2);
    if (arg1->next == arg2 + arg3) {
        n = func_800B39D0(arg0, arg1->next);
        e->next = n->next;
        e->len = n->len + arg3;
    } else {
        e->next = arg1->next;
        e->len = arg3;
    }
    if (func_800B39D0(arg0, arg2 - arg1->len) == arg1) {
        arg1->len += e->len;
        arg1->next = e->next;
    } else {
        arg1->next = arg2;
    }
}

void *func_800B39D0(void *, s32);
void func_800B3A40(void *, PoolElem *, s32, s32);

void func_800B3B08(void *arg0, s32 arg1, s32 arg2)
{
    s16 *ptr;
    s16 temp;

    ptr = (s16 *)((u8 *)arg0 + 4);
    if (*(s16 *)((u8 *)arg0 + 4) != 0) {
        do {
            temp = *ptr;
            if (temp >= arg1 + arg2) {
                break;
            }
            ptr = func_800B39D0(arg0, temp);
        } while (*ptr != 0);
    }
    func_800B3A40(arg0, ptr, arg1, arg2);
}

void *func_800B39D0(void *, s32);

void func_800B3B8C(void *arg0, void *arg1, s16 *arg2, s32 arg3)
{
    void *result;

    *arg2 += arg3;
    result = func_800B39D0(arg0, *arg2);
    *(s16 *)result = *(s16 *)arg1;
    *(s16 *)((u8 *)result + 2) = *(s16 *)((u8 *)arg1 + 2) - arg3;
}

void func_800B3B8C(void *, void *, s16 *, s32);
void *func_800B39D0(void *, s32);

void *func_800B3BDC(void *arg0, s16 *arg1)
{
    s16 *result;

    result = func_800B39D0(arg0, *arg1);
    if (result[1] == 1) {
        *arg1 = result[0];
    } else {
        func_800B3B8C(arg0, result, arg1, 1);
    }
    return result;
}

PoolElem *func_800B3C40(Pool **arg0, s32 arg1, s32 arg2)
{
    Pool *p;
    s32 old;
    s32 new;
    PoolElem *n;
    PoolElem *e;

    p = *arg0;
    old = p->count;
    new = old + arg2;
    p = heap_realloc(p, p->size * new + 4);
    p->count = new;
    *arg0 = p;
    e = func_800B39D0(p, arg1);
    e->next = old;
    n = func_800B39D0(p, e->next);
    n->next = 0;
    n->len = arg2;
    return e;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8D2C0/func_800B3CDC.s")
#else
// NONMATCHING: frame 8 bytes too small; stack slot and instruction order differ
PoolElem *func_800B3CDC(Pool **arg0, s16 *arg1)
{
    Pool *p;
    PoolElem *e;
    PoolElem *el;
    PoolElem *old;
    PoolElem *new;
    s32 start;
    s32 limit;
    s32 prev;

    p = *arg0;
    el = NULL;
    e = (PoolElem *)&p->head;
    if (e->next == 0) {
        e = func_800B3C40(arg0, 0, 10);
        p = *arg0;
    }
    if (*arg1 == 0) {
        *arg1 = e->next;
        el = func_800B3BDC(p, e);
    } else {
        limit = *arg1 + arg1[1];
        if (e->next != 0) {
            do {
                if (limit == e->next) {
                    break;
                }
                e = func_800B39D0(p, e->next);
            } while (e->next != 0);
        }
        if (e->next != 0) {
            el = func_800B3BDC(p, e);
        } else {
            start = *arg1;
            limit = arg1[1] + 1;
            prev = 0;
            e = (PoolElem *)&p->head;
            if (e->next != 0) {
                do {
                    el = func_800B39D0(p, e->next);
                    if (el->len >= limit) {
                        break;
                    }
                    prev = e->next;
                    e = el;
                } while (e->next != 0);
            }
            if (el == NULL || el->len < limit) {
                e = func_800B3C40(arg0, prev, limit + 5);
                p = *arg0;
            }
            new = func_800B39D0(p, e->next);
            old = func_800B39D0(p, *arg1);
            *arg1 = e->next;
            func_800B3B8C(p, new, e, arg1[1]);
            aligned4_memcpy(new, old, arg1[1] * p->size);
            el = func_800B3BDC(p, e);
            func_800B3B08(p, start, arg1[1]);
        }
    }
    arg1[1]++;
    return el;
}
#endif

void func_800B3EDC(Pool **arg0, s32 arg1)
{
    Pool *p;
    PoolElem *e;
    PoolElem *prev;
    s32 idx;
    s32 len;
    s32 shrink;
    s32 total;

    p = *arg0;
    idx = 0;
    prev = NULL;
    e = (PoolElem *)&p->head;
    if (p->head != 0) {
        do {
            prev = e;
            idx = e->next;
            e = func_800B39D0(p, e->next);
        } while (e->next != 0);
    }
    len = e->len;
    if (len + idx == p->count && len >= arg1) {
        shrink = (arg1 > 0) ? arg1 : len;
        total = p->count - shrink;
        if (arg1 == 0 || arg1 == len) {
            prev->next = 0;
        } else {
            e->len = len - arg1;
        }
        p = heap_realloc(p, p->size * total + 4);
        p->count = total;
        *arg0 = p;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E8D2C0/func_800B3FD0.s")
#else
// NONMATCHING: frame 56 vs 48, bne operand order, v0 vs v1 in a few loads
void func_800B3FD0(Pool **arg0, s16 *arg1, s32 arg2)
{
    Pool *p;
    PoolElem *e;
    s32 idx;
    s32 flag;
    s32 count;
    void *dst;

    p = *arg0;
    flag = 0;
    if (arg2 == 0) {
        e = (PoolElem *)&p->head;
        idx = 0;
        if (e->next != 0) {
            do {
                if (e->len + idx == *arg1) {
                    func_800B3B08(p, *arg1, 1);
                    *arg1 = *arg1 + 1;
                    flag = 1;
                    break;
                }
                idx = e->next;
                e = func_800B39D0(p, e->next);
            } while (e->next != 0);
        }
    }
    if (flag == 0) {
        count = arg1[1] - arg2 - 1;
        if (count > 0) {
            dst = func_800B39D0(p, arg1[0] + arg2);
            aligned4_memcpy(dst, func_800B39D0(p, arg1[0] + arg2 + 1), p->size * count);
        }
        func_800B3B08(p, arg1[0] + arg1[1] - 1, 1);
    }
    func_800B3EDC(arg0, 10);
    arg1[1]--;
    if (arg1[1] == 0) {
        arg1[0] = 0;
    }
}
#endif

s32 func_800B4134(Pool **arg0, PoolElem *arg1)
{
    Pool *p;
    PoolElem *e;
    PoolElem *prev;
    s32 idx;
    s32 len;

    p = *arg0;
    prev = NULL;
    idx = 0;
    e = (PoolElem *)&p->head;
    if (p->head != 0) {
        do {
            if (e->len + idx == arg1->next) {
                prev->next = e->next;
                len = e->len;
                aligned4_memcpy(e, func_800B39D0(p, arg1->next), arg1->len * p->size);
                arg1->next = idx;
                func_800B3B08(p, arg1->next + arg1->len, len);
                return 1;
            }
            prev = e;
            idx = e->next;
            e = func_800B39D0(p, e->next);
        } while (e->next != 0);
    }
    return 0;
}

void func_800B422C(Pool **arg0, PoolElem *arg1)
{
    Pool *p;
    s32 n;

    p = *arg0;
    n = arg1->next;
    if (n != 0) {
        func_800B3B08(p, n, arg1->len);
        func_800B3EDC(arg0, 10);
        arg1->len = 0;
        arg1->next = arg1->len;
    }
}

void func_800B4290(s16 *arg0)
{
    arg0[1] = 0;
    arg0[0] = arg0[1];
}

void *func_800B42A0(void *arg0, s16 *arg1)
{
    s16 temp;
    void *result;

    temp = *arg1;
    if (temp != 0) {
        result = func_800B39D0(arg0, temp);
    } else {
        result = (void *)0;
    }
    return result;
}

void func_800B42DC(void* arg0) 
{
    heap_free(arg0);
}
Pool *func_800B42FC(s32 arg0, s32 arg1)
{
    Pool *p;

    arg1++;
    p = heap_alloc(arg0 * arg1 + 4);
    p->size = arg0;
    p->count = arg1;
    func_800B39E8(p);
    return p;
}

void func_800B4354(s32 arg0)
{
    func_800B3EDC(arg0,0);
}

s16 func_800B4374(void *arg0)
{
    return *(s16 *)((u8 *)arg0 + 4);
}
