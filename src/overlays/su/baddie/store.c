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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_808004FC_subaddiestore.s")
#else
// NONMATCHING: frame 0x60 vs 0x68 (two float temps at sp+0x5C/0x58 vs 0x5C/0x58 shifted), registers t*/s* numbering, one `lw a2,0(s0)` where the original keeps the size in a register (move a2,s0), first-block store order
u8 *func_808004FC_subaddiestore(Actor *arg0, u8 *arg1)
{
    u8 *s1;
    u8 *s2;
    u8 *s4;
    u8 *s0;
    AnimCtrl *anim;
    s32 i;
    s32 ti;
    f32 sp5C;
    f32 sp58;

    if (func_80800260_subaddiestore(arg0) != 1) {
        return arg1;
    }
    rare_memcpy(arg1, arg0, 0x9C);
    *(u16 *)(arg1 + 0x60) = 0;
    *(u8 *)(arg1 + 0x5F) = 0;
    *(u32 *)(arg1 + 0x40) = 0;
    *(u32 *)(arg1 + 0x3C) = 0;
    *(u16 *)(arg1 + 0x90) = 0;
    *(u16 *)(arg1 + 0x80) = 0;
    *(u16 *)(arg1 + 0x8E) = 0;
    *(u8 *)(arg1 + 0x75) &= 0xFFFB;
    *(u8 *)(arg1 + 0x64) &= 0xFFFB;
    *(u8 *)(arg1 + 0x73) &= 0xFFF7;
    *(u8 *)(arg1 + 0x74) &= 0xFF7F;
    *(u16 *)(arg1 + 0x9C) =
        (u16)(((*(u32 *)((u8 *)arg0->unk0 + 0x24) >> 22) << 3 & 0x1FF8) |
              (*(u16 *)(arg1 + 0x9C) & 0xE007));
    *(u16 *)(arg1 + 0xAC) =
        (u16)((((u32)*(u16 *)((u8 *)arg0->unk0 + 0x12) >> 1) & 0x7FFF) |
              (*(u16 *)(arg1 + 0xAC) & 0x8000));
    *(u8 *)(arg1 + 0x9C) =
        (u8)((((*(u32 *)((u8 *)arg0->unk0 + 0x28) << 21) >> 31) << 6 & 0x40) |
             (*(u8 *)(arg1 + 0x9C) & 0xFFBF));
    *(u8 *)(arg1 + 0x9C) =
        (u8)((((*(u32 *)((u8 *)arg0->unk0 + 0x28) << 22) >> 31) << 5 & 0x20) |
             (*(u8 *)(arg1 + 0x9C) & 0xDF));
    *(u8 *)(arg1 + 0x9F) =
        (u8)(((func_8010A698(arg0) << 1) & 2) | (*(u8 *)(arg1 + 0x9F) & 0xFFFD));
    *(u8 *)(arg1 + 0xAE) =
        (u8)(((((*(u32 *)((u8 *)arg0->unk0 + 0x28) << 23) >> 24) << 1) & 0x7E) |
             (*(u8 *)(arg1 + 0xAE) & 0xFF81));
    *(u8 *)(arg1 + 0xAE) =
        (u8)((*(u32 *)((u8 *)arg0->unk0 + 0x10) & 1) | (*(u8 *)(arg1 + 0xAE) & 0xFE));
    *(u8 *)(arg1 + 0xAF) =
        (u8)(((*(u32 *)((u8 *)arg0->unk0 + 0x18) << 7) & 0x80) | (*(u8 *)(arg1 + 0xAF) & 0xFF7F));
    if (*(s16 *)((u8 *)arg0 + 0x8C) != 0) {
        anim = func_80104248(arg0);
        *(u16 *)(arg1 + 0x9E) =
            (u16)((anctrl_getIndex(anim) << 2) | (*(u16 *)(arg1 + 0x9E) & 3));
        *(u8 *)(arg1 + 0x9D) =
            (u8)((anctrl_getPlaybackType(anim) & 7) | (*(u8 *)(arg1 + 0x9D) & 0xFFF8));
        *(u8 *)(arg1 + 0xAC) =
            (u8)((func_8008B28C(anim) << 7) | (*(u8 *)(arg1 + 0xAC) & 0xFF7F));
        *(u8 *)(arg1 + 0x9C) =
            (u8)((func_8008B29C(anim) << 7) | (*(u8 *)(arg1 + 0x9C) & 0xFF7F));
        *(f32 *)(arg1 + 0xA0) = func_8008B2AC(anim);
        func_8008B238(anim, &sp5C, &sp58);
        ti = (s32)(u32)(sp5C * 32768.0f);
        *(s16 *)(arg1 + 0xA8) = ti;
        ti = (s32)(u32)(sp58 * 32768.0f);
        *(s16 *)(arg1 + 0xAA) = ti;
        ti = (s32)(u32)(anctrl_getAnimTimer(anim) * 32768.0f);
        *(s16 *)(arg1 + 0xA4) = ti;
        ti = (s32)(u32)(func_8008B2D4(anim) * 32768.0f);
        *(s16 *)(arg1 + 0xA6) = ti;
    }
    if (*(s16 *)((u8 *)arg0 + 0x8C) != 0) {
        *(u8 *)(arg1 + 0xAE) |= 0x80;
    } else {
        *(u8 *)(arg1 + 0xAE) &= 0xFF7F;
    }
    *(u16 *)(arg1 + 0x8C) = 0;
    *(u32 *)arg1 = 0;
    s1 = arg1 + 0xB0;
    s4 = s1;
    if ((*(u32 *)((u8 *)arg0 + 0x7C) & 0xFFF) != 0) {
        s0 = s1;
        rare_memcpy(s1, func_80105494(arg0), 0x48);
        s4 = s0 + 0x48;
    }
    if (((*(u32 *)((u8 *)arg0 + 0x94) << 2) >> 22) != 0) {
        s0 = s4;
        rare_memcpy(s4, func_80106F30(arg0), 0x18);
        s4 = s0 + 0x18;
    }
    if (func_80800F98_subaddiestore(arg0)) {
        s2 = s4;
        s4 = s4 + 0xC;
        s1 = (u8 *)arg0;
        i = 0;
        do {
            if (*(s16 *)(s1 + 0x82) != 0) {
                *(s32 *)s2 = func_8001B7B8(*(s16 *)(s1 + 0x82));
                s0 = (u8 *)*(s32 *)s2;
                rare_memcpy(s4, func_8001B798(*(s16 *)(s1 + 0x82)), *(s32 *)s2);
                s4 = s4 + (s32)s0;
            } else {
                *(s32 *)s2 = 0;
            }
            i += 4;
            s1 += 2;
            s2 += 4;
        } while (i != 0xC);
    }
    return s4;
}
#endif

u8 *func_80800AD8_subaddiestore(Actor *arg0, u8 *arg1) {
    u8 *ret;

    if (func_80800260_subaddiestore(arg0) != 2) {
        return arg1;
    }
    ret = arg1 + 4;
    *(u32 *)arg1 = *(u32 *)((u8 *)arg0 + 0x6C) >> 21;
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/store/func_80800B24_subaddiestore.s")
#else
// NONMATCHING: frame 0x68 vs 0x70, register names throughout, some delay-slot fill order differs (move a1 before/after jal), s0/s5 setup scheduled later
extern f32 ml_clamp_f(f32, f32, f32);
extern void func_80106EE0(Actor*);

void func_80800B24_subaddiestore(u8 *arg0, Actor *arg1)
{
    u8 *s5;
    u8 *s1;
    u8 *s2;
    u8 *s0;
    AnimCtrl *anim;
    s32 i;
    s32 ofs;
    f32 r1;
    f32 r2;
    f32 minv;
    f32 maxv;
    f32 lo;

    *(u32 *)arg0 = *(u32 *)arg1;
    *(s16 *)((u8 *)arg0 + 0x8C) = *(s16 *)((u8 *)arg1 + 0x8C);
    if ((*(u32 *)((u8 *)arg1 + 0x7C) & 0xFFF) != 0) {
        func_80105634(arg1);
    }
    if (((*(u32 *)((u8 *)arg1 + 0x94) << 2) >> 22) != 0) {
        func_80106EE0(arg1);
    }
    s5 = (u8 *)arg0 + 0xB0;
    if ((*(u32 *)((u8 *)arg0 + 0x7C) & 0xFFF) != 0) {
        *(u16 *)((u8 *)arg0 + 0x7E) &= 0xF000;
        rare_memcpy(func_8010556C(arg0), s5, 0x48);
        s5 = s5 + 0x48;
    }
    if (((*(u32 *)((u8 *)arg0 + 0x94) << 2) >> 22) != 0) {
        *(u16 *)((u8 *)arg0 + 0x94) &= 0xC00F;
        rare_memcpy((void *)func_80106E88(arg0), s5, 0x18);
        s5 = s5 + 0x18;
    }
    if (func_80800F98_subaddiestore(arg0)) {
        s1 = s5;
        s5 = s5 + 0xC;
        s2 = (u8 *)arg1;
        ofs = 0;
        i = 0;
        do {
            if (*(s16 *)(s2 + 0x82) != 0) {
                func_8001B754(*(s16 *)(s2 + 0x82));
                *(s16 *)(s2 + 0x82) = 0;
            }
            if (*(s32 *)s1 > 0) {
                s0 = (u8 *)arg0 + ofs;
                *(s16 *)(s0 + 0x82) = func_8001B668(0, *(s32 *)s1);
                rare_memcpy(func_8001B798(*(s16 *)(s0 + 0x82)), s5, *(s32 *)s1);
                s5 = s5 + *(s32 *)s1;
            }
            i += 4;
            ofs += 2;
            s2 += 2;
            s1 += 4;
        } while (i != 0xC);
    }
    rare_memcpy(arg1, arg0, 0x9C);
    if (*(s16 *)((u8 *)arg1 + 0x8C) != 0 || *(s16 *)((u8 *)arg0 + 0xAE) < 0) {
        anim = func_80104248(arg1);
        if (*(s16 *)((u8 *)arg0 + 0xAE) < 0) {
            if (anim == NULL) {
                anim = (AnimCtrl *)func_801042B8(arg1);
            }
            if ((*(u16 *)((u8 *)arg0 + 0x9C) & 7) != 0) {
                anctrl_setPlaybackType(anim, *(u16 *)((u8 *)arg0 + 0x9C) & 7);
            }
            anctrl_setIndex(anim, (u32)*(u16 *)((u8 *)arg0 + 0x9E) >> 2);
            func_8008B188(anim, *(u32 *)((u8 *)arg0 + 0xAC) >> 31);
            anctrl_setSmoothTransition(anim, *(u32 *)((u8 *)arg0 + 0x9C) >> 31);
            anctrl_setDuration(anim, *(f32 *)((u8 *)arg0 + 0xA0));
            minv = (f32)(u32)*(u16 *)((u8 *)arg0 + 0xA8) * 3.0517578125e-05f;
            maxv = (f32)(u32)*(u16 *)((u8 *)arg0 + 0xAA) * 3.0517578125e-05f;
            lo = (f32)(u32)*(u16 *)((u8 *)arg0 + 0xA4) * 3.0517578125e-05f;
            r1 = ml_clamp_f(lo, minv, maxv);
            lo = (f32)(u32)*(u16 *)((u8 *)arg0 + 0xA6) * 3.0517578125e-05f;
            r2 = ml_clamp_f(lo, minv, maxv);
            func_8008B10C(anim, r1);
            anctrl_setSubrange(anim, minv, maxv);
            anctrl_start(anim);
            func_8008B2DC(anim, r2);
            func_8008B10C(anim, r1);
        } else {
            func_80104328(arg1);
        }
    }
    *(u16 *)((u8 *)arg1->unk0 + 0x12) =
        (u16)((*(u16 *)((u8 *)arg0 + 0xAC) << 1) | (*(u16 *)((u8 *)arg1->unk0 + 0x12) & 1));
    func_8010A654(arg1, (*(u32 *)((u8 *)arg0 + 0x9C) << 30) >> 31);
    *(u8 *)((u8 *)arg1->unk0 + 0x2A) =
        (u8)((((*(u32 *)((u8 *)arg0 + 0x9C) << 1) >> 31) << 2) |
             (*(u8 *)((u8 *)arg1->unk0 + 0x2A) & 0xFFFB));
    *(u8 *)((u8 *)arg1->unk0 + 0x2A) =
        (u8)((((*(u32 *)((u8 *)arg0 + 0x9C) << 2) >> 31) << 1) |
             (*(u8 *)((u8 *)arg1->unk0 + 0x2A) & 0xFFFD));
    *(u8 *)((u8 *)arg1 + 0x7E) &= 0xFF7F;
    *(u8 *)((u8 *)arg1 + 0x7E) &= 0xEF;
    *(u16 *)((u8 *)arg1->unk0 + 0x2A) =
        (u16)(((((*(u32 *)((u8 *)arg0 + 0xAC) << 17) >> 26) << 1) & 0x1FE) |
              (*(u16 *)((u8 *)arg1->unk0 + 0x2A) & 0xFE01));
    *(u8 *)((u8 *)arg1->unk0 + 0x13) =
        (u8)((*(u8 *)((u8 *)arg0 + 0xAE) & 1) | (*(u8 *)((u8 *)arg1->unk0 + 0x13) & 0xFFFE));
    *(u8 *)((u8 *)arg1->unk0 + 0x1B) =
        (u8)(((*(u8 *)((u8 *)arg0 + 0xAF) >> 7) & 1) | (*(u8 *)((u8 *)arg1->unk0 + 0x1B) & 0xFFFE));
    func_80103014(arg1);
}
#endif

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
