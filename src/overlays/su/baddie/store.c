#define func_8001B7B8 func_8001B7B8_header_proto
#include "su/baddiestore.h"
#undef func_8001B7B8

/* The header declares this void; the original adds its result. */
s32 func_8001B7B8(s16);

extern void* func_8010556C(Actor*);
extern void func_80106EE0(Actor*);
extern void* func_801042B8(Actor*);
extern void func_80104328(Actor*);
extern void* func_80105494(Actor*);
extern void* func_80106F30(Actor*);
extern void func_8008B2DC(AnimCtrl*, f32);
extern void func_8008B238(AnimCtrl*, f32*, f32*);
extern s32 func_8008B29C(AnimCtrl*);
extern f32 func_8008B2AC(AnimCtrl*);
extern f32 func_8008B2D4(AnimCtrl*);
extern s32 _glcutDll_entrypoint_8(void);

extern s32 func_80800260_subaddiestore(Actor*);
extern s32 func_80800330_subaddiestore(Actor*);
extern s32 func_808003AC_subaddiestore(s32*, s32*);
extern u8* func_808004FC_subaddiestore(Actor*, u8*);
extern u8* func_80800AD8_subaddiestore(Actor*, u8*);
extern void func_80800B24_subaddiestore(u8*, Actor*);
extern s32 func_80800F98_subaddiestore(Actor*);
extern u8* func_80800FD0_subaddiestore(Actor*);
extern s32 func_80801054_subaddiestore(s32*, Actor*, Actor**);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/subaddiestore_entrypoint_0.s")
#else
// NONMATCHING: register allocation, stack slots/frame size (-64 vs -80) and order only
void *subaddiestore_entrypoint_0(void *arg0, s32 arg1) {
    Actor *actor;
    u8 *p;
    s32 iter;
    s32 size;
    s32 ofs;
    s32 a;
    s32 b;

    size = func_808003AC_subaddiestore(&a, &b);
    ofs = arg1 - (s32)arg0;
    arg0 = heap_realloc(arg0, ofs + size);
    p = (u8 *)arg0 + ofs;
    *(s16 *)p = a;
    *(s16 *)(p + 2) = b;
    p += 4;
    for (actor = actorList_getLast(&iter); actor != NULL; actor = actorList_getNext(&iter)) {
        p = func_808004FC_subaddiestore(actor, p);
    }
    for (actor = actorList_getLast(&iter); actor != NULL; actor = actorList_getNext(&iter)) {
        p = func_80800AD8_subaddiestore(actor, p);
    }
    return arg0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/subaddiestore_entrypoint_1.s")
#else
// NONMATCHING: frame 0x48 vs 0x58, saved-register set differs (no s4/s5/s6), the store-record pointer and the found/iterator slots are kept in registers instead of being reloaded from sp+0x50 each time, and the 0x70 bit-17 test is `and`+`bnez` vs `sll 0xe`+`bgez`
void subaddiestore_entrypoint_1(u8* arg0, u8* arg1) {
    s32 iter;
    Actor* a;
    Actor* found;
    u8* p;
    s32 i;
    s32 r;

    for (a = actorList_getLast(&iter); a != NULL; a = actorList_getNext(&iter)) {
        if ((*(u32*)((u8*)a + 0x6C) >> 21) == 0) {
            continue;
        }
        r = func_80801054_subaddiestore((s32*)arg1, a, &found);
        if (r != 0) {
            if (r != 1) {
                continue;
            }
            if (!(*(u32*)((u8*)found + 0x70) & 0x20000)) {
                if (!_glcutDll_entrypoint_1()) {
                    continue;
                }
            }
            func_80800B24_subaddiestore((u8*)found, a);
        } else {
            if (*(u32*)((u8*)a + 0x70) & 0x20000) {
                continue;
            }
            if (func_80102F74(a, 0x80000)) {
                continue;
            }
            actor_mark_delete(a);
        }
    }
    p = arg1 + 4;
    for (i = 0; i < *(s16*)arg1; i++) {
        if (func_80800330_subaddiestore((Actor*)p)) {
            func_80800B24_subaddiestore(p,
                func_80108474((*(u32*)(p + 0x6C) << 11) >> 20, (f32*)(p + 4),
                              (s32)*(f32*)(p + 0x48)));
        }
        p = func_80800FD0_subaddiestore((Actor*)p);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800260_subaddiestore.s")
#else
// NONMATCHING: original hoists li a1,0x80 above the unk70 test, homes a0 in the last jal delay slot, and uses beqzl with a dead move a0,zero
s32 func_80800260_subaddiestore(Actor *arg0) {
    s32 b;

    if (arg0->unk0 == NULL) {
        return 0;
    }
    if (!arg0->unk74_17 || arg0->unk64_17) {
        return 0;
    }
    if (arg0->unk70_17) {
        b = func_800DB9B0() && _glcutDll_entrypoint_8() != map_getCurrent();
        if (b) {
            return 1;
        }
        return b;
    }
    if (func_80102F74(arg0, 0x80)) {
        return 2;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800330_subaddiestore.s")
#else
// NONMATCHING: iterator stack slot 4 bytes off (sp+0x2C vs sp+0x28)
s32 func_80800330_subaddiestore(Actor *arg0) {
    s32 iter;
    Actor *a;
    u32 id;

    id = *(u32 *)((u8 *)arg0 + 0x6C) >> 21;
    if (id == 0) {
        return 1;
    }
    for (a = actorList_getLast(&iter); a != NULL; a = actorList_getNext(&iter)) {
        if (id == *(u32 *)((u8 *)a + 0x6C) >> 21) {
            return 0;
        }
    }
    return 1;
}
#endif

s32 func_808003AC_subaddiestore(s32 *arg0, s32 *arg1) {
    Actor *a;
    s32 size;
    s32 n1;
    s32 n2;
    s32 i;
    s32 iter;
    s32 j;

    n1 = 0;
    n2 = 0;
    size = 4;
    for (a = actorList_getLast(&iter); a != NULL; a = actorList_getNext(&iter)) {
        j = 0;
        switch (func_80800260_subaddiestore(a)) {
        case 0:
            break;
        case 1:
            size += 0xB0;
            if ((*(u32 *)((u8 *)a + 0x7C) & 0xFFF) != 0) {
                size += 0x48;
            }
            if (((*(u32 *)((u8 *)a + 0x94) << 2) >> 22) != 0) {
                size += 0x18;
            }
            for (i = 0; i < 3; i++) {
                if (((s16 *)((u8 *)a + 0x82))[i] != 0) {
                    j = 1;
                    size += func_8001B7B8(((s16 *)((u8 *)a + 0x82))[i]);
                }
            }
            if (j) {
                size += 0xC;
            }
            n1++;
            break;
        case 2:
            size += 4;
            n2++;
            break;
        }
    }
    *arg0 = n1;
    *arg1 = n2;
    return size;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_808004FC_subaddiestore.s")

u8 *func_80800AD8_subaddiestore(Actor *arg0, u8 *arg1) {
    u8 *ret;

    if (func_80800260_subaddiestore(arg0) != 2) {
        return arg1;
    }
    ret = arg1 + 4;
    *(u32 *)arg1 = *(u32 *)((u8 *)arg0 + 0x6C) >> 21;
    return ret;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800B24_subaddiestore.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800F98_subaddiestore.s")
#else
// NONMATCHING: register allocation only (counter/pointer/limit in v1/a1/v0)
s32 func_80800F98_subaddiestore(Actor *arg0) {
    s32 i = 0;
    Actor *p = arg0;

    do {
        if (p->unk82[0] != 0) {
            return 1;
        }
        i += 2;
        p = (Actor *)((u8 *)p + 2);
    } while (i != 6);
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800FD0_subaddiestore.s")
#else
// NONMATCHING: register allocation only (loop pointer/counter v0/v1 swapped)
u8 *func_80800FD0_subaddiestore(Actor *arg0) {
    u8 *p;
    s32 i;
    u8 *q;

    p = (u8 *)arg0 + 0xB0;
    if ((*(u32 *)((u8 *)arg0 + 0x7C) & 0xFFF) != 0) {
        p += 0x48;
    }
    if (((*(u32 *)((u8 *)arg0 + 0x94) << 2) >> 22) != 0) {
        p += 0x18;
    }
    if (func_80800F98_subaddiestore(arg0)) {
        q = p;
        p += 0xC;
        i = 0;
        do {
            p = (u8 *)*(u32 *)q + (u32)p;
            i++;
            q += 4;
        } while (i != 3);
    }
    return p;
}
#endif

s32 func_80801054_subaddiestore(s32 *arg0, Actor *arg1, Actor **arg2) {
    u8 *p;
    u32 *q;
    u32 id;
    s32 i;

    id = *(u32 *)((u8 *)arg1 + 0x6C) >> 21;
    p = (u8 *)arg0 + 4;
    for (i = 0; i < *(s16 *)arg0; i++) {
        if (id == *(u32 *)(p + 0x6C) >> 21) {
            *arg2 = (Actor *)p;
            return 1;
        }
        p = func_80800FD0_subaddiestore((Actor *)p);
    }
    q = (u32 *)p;
    for (i = 0; i < *(s16 *)((u8 *)arg0 + 2); i++) {
        if (id == *q) {
            *arg2 = 0;
            return 2;
        }
        q++;
    }
    return 0;
}
