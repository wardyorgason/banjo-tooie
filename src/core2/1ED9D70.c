#include "common.h"
#include "freelist.h"
#include "memory.h"
#include "core1/heap.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void* unk8;
} ImageAlloc;

typedef struct {
    void* unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
} ImageSlot;

extern ImageAlloc D_801243A0[];
extern s32 D_801243DC;
typedef struct {
    FreeList* unk0;
    FreeList* unk4;
    s32 unk8;
} ImageLists;

extern ImageLists D_80135A60;
extern FreeList* D_80135A64;
extern s32 D_80135A68;

extern s32 func_8001211C(void);
extern void func_800B23E0(void*);
extern void _glpackvtx_entrypoint_1(void*);
extern u32 _glpackvtx_entrypoint_0(s32, void*, s32);
extern void* asset_load(s32);
extern s32 func_800B2840(void*);
extern void* func_800B2400(s32, s32);
extern s32 func_8010072C(s32*, u8*);
extern void func_800F2F20(u8*, s32*);
extern void func_800F31EC(u8*, s32, s32, s32);
extern void* func_80100690(s32*);
extern void* func_801006E0(s32*);
extern void func_80100938(s32);
extern void func_801009C4(void*, s32);
extern void func_80100C74(void);
extern s32 func_801007B8(void*, s32, s32, s32);


s32 func_80100480(s32 arg0, s32 arg1) {
    ImageAlloc* alloc;
    void* buf;

    alloc = &D_801243A0[arg0];
    buf = alloc->unk8;
    if (buf == NULL) {
        alloc->unk2 = arg1;
        alloc->unk8 = heap_alloc(alloc->unk0 * alloc->unk2);
    } else if (alloc->unk2 < arg1) {
        alloc->unk2 = arg1;
        alloc->unk8 = heap_realloc(buf, alloc->unk0 * alloc->unk2);
    }
    alloc->unk4 = func_8001211C();
    return (s32)alloc->unk8;
}


void func_8010052C(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED9D70/func_80100534.s")
#else
// NONMATCHING: the two addiu %lo instructions before the loop are scheduled in the other order
void func_80100534(void) {
    ImageAlloc* alloc;
    s32 now;

    now = func_8001211C();
    alloc = D_801243A0;
    do {
        if (alloc->unk8 != 0) {
            if (now - alloc->unk4 >= 0x1F) {
                heap_free(alloc->unk8);
                alloc->unk8 = NULL;
                alloc->unk2 = 0;
                alloc->unk4 = 0;
            }
        }
        alloc++;
    } while (alloc != (ImageAlloc*)&D_801243DC);
}
#endif

void func_801005B8(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801243A0[i].unk8 != NULL) {
            D_801243A0[i].unk8 = defrag(D_801243A0[i].unk8);
        }
    }
}

void func_80100610(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_801243A0[i].unk8 != NULL) {
            heap_free(D_801243A0[i].unk8);
            D_801243A0[i].unk8 = NULL;
            D_801243A0[i].unk2 = 0;
            D_801243A0[i].unk4 = 0;
        }
    }
}

void func_80100670()
{
    func_80100610();
}

void* func_80100690(s32* arg0) {
    if (D_80135A60.unk0 == NULL) {
        D_80135A60.unk0 = freelist_new(0xC, 2);
    }
    return freelist_next(&D_80135A60.unk0, arg0);
}


void* func_801006E0(s32* arg0) {
    s32* list;

    list = &D_80135A60.unk4;
    if (*list == NULL) {
        *list = (s32)freelist_new(0xC, 2);
    }
    return freelist_next(list, arg0);
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED9D70/func_8010072C.s")
#else
// NONMATCHING: the && result is built in v1 and copied to v0 (extra moves, beqzl+move) where the original uses v0 directly
s32 func_8010072C(s32* arg0, u8* arg1) {
    if (arg0 != NULL) {
        return (arg0[0] == arg1[0]) && (arg0[1] == arg1[1]) && (arg0[2] == arg1[2]);
    }
    return (arg1[0] == 0xFF) && (arg1[1] == 0xFF) && (arg1[2] == 0xFF);
}
#endif

s32 func_801007B8(void* arg0, s32 arg1, s32 arg2, s32 arg3) {
    void* buf;
    ImageSlot* slot;
    s32 i;

    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                slot = (ImageSlot*)freelist_at(D_80135A60.unk4, i);
                if (arg1 == slot->unk4 && arg2 == slot->unk6 && func_8010072C((s32*)arg3, (u8*)slot + 9)) {
                    slot->unk8++;
                    return i;
                }
            }
        }
    }
    slot = (ImageSlot*)func_801006E0(&i);
    if (arg2 != 0) {
        buf = asset_load(arg2);
    } else {
        buf = NULL;
    }
    slot->unk0 = (void*)_glpackvtx_entrypoint_0(func_800B2840(arg0), buf, arg3);
    slot->unk4 = arg1;
    slot->unk6 = arg2;
    slot->unk8 = 1;
    if (arg3 != 0) {
        func_800F2F20((u8*)slot + 9, (s32*)arg3);
    } else {
        func_800F31EC((u8*)slot + 9, 0xFF, 0xFF, 0xFF);
    }
    return i;
}

void func_80100938(s32 arg0) {
    ImageSlot* img;

    img = (ImageSlot*)freelist_at(D_80135A60.unk4, arg0);
    if (--img->unk8 == 0) {
        _glpackvtx_entrypoint_1(img->unk0);
        img->unk0 = 0;
        img->unk4 = 0;
        freelist_erase(D_80135A60.unk4, arg0);
        if (freelist_used_count(D_80135A60.unk4) == 0) {
            freelist_free(D_80135A60.unk4);
            D_80135A60.unk4 = NULL;
        }
    }
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED9D70/func_801009C4.s")
#else
// NONMATCHING: unk8 is loaded straight into a0 where the original loads it into v0 and copies it to a0 in the jal delay slot
typedef struct {
    void* unk0[2];
    u8 unk8;
    u8 unk9;
} ImageSlot9C4;

void func_801009C4(void* arg0_, s32 arg1) {
    ImageSlot9C4* arg0 = (ImageSlot9C4*)arg0_;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (arg0->unk0[i] != NULL) {
            func_800B23E0(arg0->unk0[i]);
        }
    }
    if (arg0->unk8 != 0) {
        func_80100938(arg0->unk8);
    }
    arg0->unk9 = 0;
    freelist_erase(D_80135A60.unk0, arg1);
    if (freelist_used_count(D_80135A60.unk0) == 0) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED9D70/func_80100A74.s")
#else
// NONMATCHING: lw t7 (arg1 reload) and lw ra are scheduled in the other order around the beqz
typedef struct {
    s32 unk0[2];
    u8 unk8;
    u8 unk9;
} ImageSlotA74;

s32 func_80100A74(s16 arg0, s32 arg1) {
    ImageSlotA74* img;
    s32 ret;

    img = (ImageSlotA74*)freelist_at(D_80135A60.unk0, arg0);
    if (img->unk9 != 0) {
        ret = img->unk0[arg1];
    } else {
        ret = 0;
    }
    return ret;
}
#endif

s32 func_80100AC4(s16 arg0) {
    ImageSlot* img;
    ImageSlot* img2;
    s32 ret;

    img = (ImageSlot*)freelist_at(D_80135A60.unk0, arg0);
    if (img->unk8 == 0) {
        return 0;
    }
    img2 = (ImageSlot*)freelist_at(D_80135A60.unk4, img->unk8);
    if (img2->unk8 != 0) {
        ret = (s32)img2->unk0;
    } else {
        ret = 0;
    }
    return ret;
}

void func_80100B3C(void) {
    D_80135A68 = 0x3667;
}


void func_80100C74(void);

void func_80100B4C(void) {
    ImageSlot* img;
    s32 i;

    func_80100C74();
    func_80100C74();
    for (i = 1; (D_80135A60.unk0 != NULL) && (i < freelist_capacity(D_80135A60.unk0)); i++) {
        if (freelist_is_element_alive(D_80135A60.unk0, i)) {
            func_801009C4((ImageSlot*)freelist_at(D_80135A60.unk0, i), i);
        }
    }
    if (D_80135A60.unk0 != NULL) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                img = (ImageSlot*)freelist_at(D_80135A60.unk4, i);
                _glpackvtx_entrypoint_1(img->unk0);
            }
        }
        freelist_free(D_80135A60.unk4);
        D_80135A60.unk4 = NULL;
    }
}

void func_80100C74(void) {
    ImageSlot* img;
    s32 i;

    for (i = 1; (D_80135A60.unk0 != NULL) && (i < freelist_capacity(D_80135A60.unk0)); i++) {
        if (freelist_is_element_alive(D_80135A60.unk0, i)) {
            img = (ImageSlot*)freelist_at(D_80135A60.unk0, i);
            if ((img->unkA != 0) && (--img->unkA == 0)) {
                func_801009C4(img, i);
            }
        }
    }
}

typedef struct {
    void* unk0[2];
    u8 unk8;
    u8 unk9;
    u8 unkA;
} ImageSlotD24;

typedef struct {
    u8 pad0[0x17];
    u8 unk17_1 : 7;
    u8 unk17_0 : 1;
} TexFlagD24;

s16 func_80100D24(void* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ImageSlotD24* slot;
    s32 idx;
    s32 tex;
    s32 i;

    slot = (ImageSlotD24*)func_80100690(&idx);
    tex = func_800B2840(arg0);
    for (i = 0; i < 2; i++) {
        if (i < arg2) {
            slot->unk0[i] = func_800B2400(tex, 0);
            ((TexFlagD24*)slot->unk0[i])->unk17_0 = 1;
        } else {
            slot->unk0[i] = NULL;
        }
    }
    if (arg3 != 0) {
        slot->unk8 = func_801007B8(arg0, arg1, arg4, arg5);
    } else {
        slot->unk8 = 0;
    }
    slot->unk9 = 1;
    slot->unkA = 0;
    return idx;
}

void func_80100E18(s16 arg0) {
    ImageSlot* img;

    img = (ImageSlot*)freelist_at(D_80135A60.unk0, arg0);
    img->unkA = 2;
}


void func_80100E54(void) {
    ImageSlot* img;
    s32 i;

    if (D_80135A60.unk0 != NULL) {
        D_80135A60.unk0 = freelist_defrag(D_80135A60.unk0);
    }
    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                img = (ImageSlot*)freelist_at(D_80135A60.unk4, i);
                img->unk0 = defrag(img->unk0);
            }
        }
        D_80135A60.unk4 = freelist_defrag(D_80135A60.unk4);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED9D70/func_80100F0C.s")
#else
// NONMATCHING: local passed to func_801006E0 sits at sp+0x2C instead of sp+0x24
void func_80100F0C(s16 arg0, s32 arg1) {
    ImageSlot* slot;
    ImageSlot* slot2;
    s32 idx;
    s32 size;

    slot = (ImageSlot*)freelist_at(D_80135A60.unk0, arg0);
    if (slot->unk8 != 0) {
        slot2 = (ImageSlot*)freelist_at(D_80135A64, slot->unk8);
        if (slot2->unk8 != 0) {
            size = slot2->unk4;
            if (slot2->unk6 < 0x3666) {
                func_80100938(slot->unk8);
                slot2 = (ImageSlot*)func_801006E0(&idx);
                slot->unk8 = idx;
            } else {
                _glpackvtx_entrypoint_1(slot2->unk0);
            }
            slot2->unk0 = _glpackvtx_entrypoint_0(func_800B2840(asset_load(size)), arg1, 0);
            slot2->unk4 = size;
            slot2->unk6 = D_80135A60.unk8;
            D_80135A60.unk8++;
            slot2->unk8 = 1;
        }
    }
}
#endif
