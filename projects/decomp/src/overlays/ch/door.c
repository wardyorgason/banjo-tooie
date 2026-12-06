#include "common.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[2];
    union {
        /* 0x08 */ u32 unk8;
        struct {
            /* 0x08 */ u16 pad8;
            /* 0x0A */ s16 unkA;
        };
    };
    /* 0x0C */ u8 padC[6];
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 pad14[10];
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u8 unk20;
    /* 0x21 */ u8 unk21;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 pad2A[2];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
} ChDoorMem;

extern u32 D_808015B0_chdoor;

extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800C4B7C(s32);
extern void func_800C4B70(s32);
extern void func_800C4B64(f32);
extern s32 func_800DA9E4(s32, s32);
extern void _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern s32 _capod_entrypoint_17(f32);
extern s32 _glcutDll_entrypoint_19(u32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void character_getCoords(s32, f32[3]);
extern f32 mlAbsF(f32);
extern f32 ml_cosf(f32);
extern f32 ml_sinf();
extern f32 func_800F5F24(u32);
extern void ml_vec3f_getVecFromYaw(f32*, f32, f32);
extern void ml_vec3f_add(f32*, f32*);
extern s32 func_800F0AA4(f32*, f32*, f32*, f32*);
void func_8080050C_chdoor(Actor*);
void func_808005E4_chdoor(Actor*, s32);
void func_8080069C_chdoor(Actor*, s32);
void func_80800754_chdoor(Actor*);
void func_808008A0_chdoor(Actor*);
void func_808009F4_chdoor(Actor*);
void func_80800B14_chdoor(Actor*, s32);
void func_80800FC0_chdoor(Actor*, s32);
void func_80801330_chdoor(Actor*, s32);
s32 func_808013C0_chdoor(Actor*, s32);
s32 chdoor_entrypoint_1(Actor*, s32, s32);

extern s32 timer_reachedZero(f32*);
extern s32 event_sendToActor(Actor*, ActorEventId, s32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern s32 flag_getValue(s32);
extern void ml_vec3s_to_vec3f(f32[3], s16[3]);
extern void _subaddiefade_entrypoint_1(Actor*, s32);
extern void func_80103014(Actor*);
void func_80800028_chdoor(Actor*);
void func_8080032C_chdoor(Actor*, f32);

void chdoor_entrypoint_0(s32 arg0)
{
    func_80800028_chdoor((Actor*)arg0);
    func_8080050C_chdoor(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_80800028_chdoor.s")
#else
// NONMATCHING: frame 0x40 vs 0x48 (stack slots 8 lower); jump table and float rodata labels
void func_80800028_chdoor(Actor* arg0)
{
    ChDoorMem* mem;
    f32 t;
    s32 flag;
    f32 t2;
    s32 flag2;
    u32 a;
    u32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
        if (mem->unk0 & 4) {
            if (flag_getValue(mem->unk4) != 0) {
                func_80800754_chdoor(arg0);
            }
        } else {
            a = mem->unk20;
            if (a != 0 && _glcutDll_entrypoint_19(a) != 0) {
                func_80800754_chdoor(arg0);
            }
        }
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_80800B14_chdoor(arg0, 3);
        }
        break;
    case 3:
        t = arg0->unk58;
        flag = timer_reachedZero(&arg0->unk58);
        func_8080032C_chdoor(arg0, func_800F12D4(arg0->unk58, 0.0f, mem->unkA * 0.00390625f, 1.0f, 0.0f));
        if (0.2f <= t && arg0->unk58 < 0.2f) {
            func_8080069C_chdoor(arg0, 1);
        }
        if (flag != 0) {
            func_80800B14_chdoor(arg0, 4);
            event_sendToActor(arg0, 0x9D, 0);
        }
        break;
    case 4:
        if (mem->unk0 & 2) {
            if (mem->unk0 & 4) {
                if (flag_getValue(mem->unk4) == 0) {
                    func_808008A0_chdoor(arg0);
                }
            } else {
                b = mem->unk28;
                if (b != 0 && _glcutDll_entrypoint_19(b) != 0) {
                    func_808008A0_chdoor(arg0);
                }
            }
            if (mem->unk0 & 0x400) {
                func_808008A0_chdoor(arg0);
            }
        }
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_80800B14_chdoor(arg0, 6);
        }
        break;
    case 6:
        t2 = arg0->unk58;
        flag2 = timer_reachedZero(&arg0->unk58);
        func_8080032C_chdoor(arg0, func_800F12D4(arg0->unk58, 0.0f, mem->unkA * 0.00390625f, 0.0f, 1.0f));
        if (0.2f <= t2 && arg0->unk58 < 0.2f) {
            func_8080069C_chdoor(arg0, 0);
        }
        if (flag2 != 0) {
            func_80800B14_chdoor(arg0, 1);
            event_sendToActor(arg0, 0x9E, 0);
        }
        break;
    default:
        break;
    }
}
#endif

extern f32 func_800F1DCC(f32, f32);
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern void func_80104004(Actor*, f32*, f32*);
extern void _sudeflect_entrypoint_3(f32*, f32*, f32*, f32*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_8080032C_chdoor.s")
#else
// NONMATCHING: stack slots 8 bytes lower / frame 0x80 vs 0x88; jump table rodata label
void func_8080032C_chdoor(Actor* arg0, f32 arg1)
{
    ChDoorMem* mem;
    f32 spA[3];
    f32 spB[3];
    f32 spC[3];
    f32 spD[3];
    f32 sp44[3];
    f32 sp38[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch ((u32)mem->unk8 >> 26) {
    case 1:
        *(f32*)((u8*)arg0 + 0x48) = func_800F1DCC((f32)*(s16*)((u8*)mem + 0x10), (f32)mem->unk12) * arg1 + (f32)mem->unk12;
        break;
    case 2:
        ml_vec3s_to_vec3f(spA, (s16*)((u8*)mem + 0x10));
        ml_vec3s_to_vec3f(spB, (s16*)((u8*)mem + 0x16));
        func_800EFE50(arg0->position, spA, spB, arg1);
        break;
    case 3:
        *(f32*)((u8*)arg0 + 0x44) = func_800F1DCC((f32)*(s16*)((u8*)mem + 0x10), (f32)mem->unk12) * arg1 + (f32)mem->unk12;
        break;
    case 4:
        ml_vec3s_to_vec3f(spC, (s16*)((u8*)mem + 0x10));
        ml_vec3s_to_vec3f(spD, (s16*)((u8*)mem + 0x16));
        func_800EFE50(arg0->position, spC, spD, arg1);
        *(f32*)((u8*)arg0 + 0x4C) = (f32)*(s16*)((u8*)mem + 0x1C) * 0.00390625f * arg1;
        break;
    case 5:
        _subaddiefade_entrypoint_1(arg0, (s32)((1.0f - arg1) * 255.0f));
        break;
    default:
        break;
    }
    func_80103014(arg0);
    if (mem->unk0 & 0x10000) {
        func_80104004(arg0, sp44, sp38);
        _sudeflect_entrypoint_3(arg0->position, (f32*)((u8*)arg0 + 0x44), sp44, sp38, 2);
    }
}
#endif

void func_8080050C_chdoor(Actor* arg0)
{
    s32 active;
    ChDoorMem* mem;

    active = 0;
    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 3 || arg0->unk70_10 == 6) {
        active = 1;
    }
    if (mem->unk2E != 0 && (active || (!active && arg0->unk5F))) {
        func_800C4B7C(mem->unk2E);
        func_800C4B70(mem->unk30);
        func_800C4B64(mem->unk32 * 0.00390625f);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, active, &D_808015B0_chdoor);
    }
}

void func_808005E4_chdoor(Actor* arg0, s32 arg1)
{
    ChDoorMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk38 != 0) {
        if (arg1 == 0 || mem->unk34 == 0) {
            if (arg1 != 0) {
                return;
            }
            if (mem->unk36 == 0) {
                return;
            }
        }
        func_800C4B7C(mem->unk38);
        func_800C4B70(mem->unk3A);
        func_800C4B64(mem->unk3C * 0.00390625f);
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 4), (s32*)&D_808015B0_chdoor);
    }
}

void func_8080069C_chdoor(Actor* arg0, s32 arg1)
{
    ChDoorMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk42 != 0) {
        if (arg1 == 0 || mem->unk3E == 0) {
            if (arg1 != 0) {
                return;
            }
            if (mem->unk40 == 0) {
                return;
            }
        }
        func_800C4B7C(mem->unk42);
        func_800C4B70(mem->unk44);
        func_800C4B64(mem->unk46 * 0.00390625f);
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)((u8*)arg0 + 4), (s32*)&D_808015B0_chdoor);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_80800754_chdoor.s")
#else
// NONMATCHING: original has a redundant branch-to-next in the sub = 2 / 3 choice; jump table rodata label
void func_80800754_chdoor(Actor* arg0)
{
    ChDoorMem* mem;
    s32 sub;

    mem = actor_getAdditionalMem(arg0, 0);
    sub = 3;
    if (*(s16*)((u8*)mem + 0xC) != 0) {
        sub = 2;
    }
    if (flag_getValue(0x9CC) != 0) {
        if (mem->unk0 & 0x4000) {
            if (!(mem->unk0 & 0x80) || flag_getValue(mem->unk22 & 0x7FFF) == 0) {
                sub = 7;
            }
        }
        func_80800B14_chdoor(arg0, sub);
        switch ((u32)mem->unk8 >> 26) {
        case 1:
            *(f32*)((u8*)arg0 + 0x48) = (f32)mem->unk12;
            break;
        case 2:
            ml_vec3s_to_vec3f(arg0->position, (s16*)((u8*)mem + 0x10));
            break;
        case 3:
            *(f32*)((u8*)arg0 + 0x44) = (f32)mem->unk12;
            break;
        case 4:
            ml_vec3s_to_vec3f(arg0->position, (s16*)((u8*)mem + 0x10));
            *(f32*)((u8*)arg0 + 0x4C) = 0.0f;
            break;
        case 5:
            _subaddiefade_entrypoint_1(arg0, 0xFF);
            break;
        default:
            break;
        }
        func_80103014(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_808008A0_chdoor.s")
#else
// NONMATCHING: branch-likely vs redundant branch in the sub = 5 / 6 choice; jump table rodata label
void func_808008A0_chdoor(Actor* arg0)
{
    ChDoorMem* mem;
    s32 sub;

    mem = actor_getAdditionalMem(arg0, 0);
    sub = 6;
    if (*(s16*)((u8*)mem + 0xE) != 0) {
        sub = 5;
    }
    if (mem->unk0 & 0x4000) {
        if (!(mem->unk0 & 0x80) || flag_getValue(*(u16*)((u8*)mem + 0x2A) & 0x7FFF) == 0) {
            sub = 8;
        }
    }
    func_80800B14_chdoor(arg0, sub);
    switch ((u32)mem->unk8 >> 26) {
    case 1:
        *(f32*)((u8*)arg0 + 0x48) = (f32)*(s16*)((u8*)mem + 0x10);
        break;
    case 2:
        ml_vec3s_to_vec3f(arg0->position, (s16*)((u8*)mem + 0x16));
        break;
    case 3:
        *(f32*)((u8*)arg0 + 0x44) = (f32)*(s16*)((u8*)mem + 0x10);
        break;
    case 4:
        ml_vec3s_to_vec3f(arg0->position, (s16*)((u8*)mem + 0x16));
        *(f32*)((u8*)arg0 + 0x4C) = (f32)*(s16*)((u8*)mem + 0x1C) * 0.00390625f;
        break;
    case 5:
        _subaddiefade_entrypoint_1(arg0, 0);
        break;
    default:
        break;
    }
    func_80103014(arg0);
}
#endif

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} ChDoorMemB;

void func_808009F4_chdoor(Actor* arg0)
{
    ChDoorMemB* mem;
    f32 t;
    s16 saved;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
    case 2:
    case 7:
        saved = mem->unkC;
        mem->unkC = 0;
        func_80800754_chdoor(arg0);
        mem->unkC = saved;
        break;
    case 6:
        t = mem->unkA * 0.00390625f - arg0->unk58;
        func_80800B14_chdoor(arg0, 3);
        arg0->unk58 = t;
        break;
    case 3:
        t = mem->unkA * 0.00390625f - arg0->unk58;
        func_80800B14_chdoor(arg0, 6);
        arg0->unk58 = t;
        break;
    case 4:
    case 5:
    case 8:
        saved = mem->unkE;
        mem->unkE = 0;
        func_808008A0_chdoor(arg0);
        mem->unkE = saved;
        break;
    }
}

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8_26 : 6;
    u32 unk8_25 : 1;
    u32 unk8_0 : 25;
} ChDoorBits;

extern void func_80101FDC(Actor*, u32);
extern void func_80103110(Actor*, u32);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern s32 func_800E1610(s32, f32, f32, f32*);
extern void func_800E148C(s32, f32, f32);
extern void func_80018820(s32, f32, f32);
extern void func_800FC660(s32);
extern void func_8010A624(Actor*);
extern void func_8010A63C(Actor*);
extern void actor_mark_delete(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_80800B14_chdoor.s")
#else
// NONMATCHING: spill slots of a/b one word higher, a few temp registers; jump table rodata label
void func_80800B14_chdoor(Actor* arg0, s32 arg1)
{
    ChDoorMem* mem;
    s32 a;
    s32 b;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = arg0->unk70_10;
    a = (mem->unk0 & 4) ? 1 : 0;
    b = (mem->unk0 & 8) ? 1 : 0;
    if (((ChDoorBits*)mem)->unk8_25) {
        switch (state) {
        case 3:
            func_80101FDC(arg0, 6);
            func_80800FC0_chdoor(arg0, 1);
            arg0->unk58 = (f32)mem->unkA * 0.00390625f;
            break;
        case 6:
            func_80101FDC(arg0, 3);
            if (*(s16*)((u8*)mem + 0xC) == 0) {
                func_80800FC0_chdoor(arg0, 0);
            }
            arg0->unk58 = (f32)mem->unkA * 0.00390625f;
            break;
        default:
            break;
        }
        ((ChDoorBits*)mem)->unk8_25 = 0;
    } else {
        func_80101FDC(arg0, arg1);
        switch (arg1) {
        case 1:
            _subaddieaudioloop_entrypoint_2(arg0);
            func_80103110(arg0, a | b);
            func_80801330_chdoor(arg0, 0);
            if (mem->unk0 & 0x100) {
                func_800E148C(func_800E1610(2, 100.0f, 0.85f, arg0->position), 1000.0f, 4000.0f);
                func_80018820(0, 1.0f, 0.4f);
            }
            break;
        case 2:
            func_80800FC0_chdoor(arg0, 0);
            arg0->unk58 = (f32)*(s16*)((u8*)mem + 0xC) * 0.00390625f;
            func_80103110(arg0, 1);
            break;
        case 3:
            if (mem->unk0 & 0x40) {
                func_800FC660(0x10);
            }
            if (*(s16*)((u8*)mem + 0xC) == 0) {
                func_80800FC0_chdoor(arg0, 0);
            }
            arg0->unk58 = (f32)mem->unkA * 0.00390625f;
            func_808005E4_chdoor(arg0, 1);
            func_80103110(arg0, 1);
            func_80801330_chdoor(arg0, 1);
            break;
        case 4:
            _subaddieaudioloop_entrypoint_2(arg0);
            func_80103110(arg0, a | b);
            if (mem->unk0 & 0x800) {
                func_8010A624(arg0);
            }
            if (mem->unk0 & 0x2000) {
                *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
            }
            if (mem->unk0 & 1) {
                actor_mark_delete(arg0);
            }
            break;
        case 5:
            func_80800FC0_chdoor(arg0, 1);
            arg0->unk58 = (f32)*(s16*)((u8*)mem + 0xE) * 0.00390625f;
            func_80103110(arg0, 1);
            break;
        case 6:
            if (mem->unk0 & 0x1000) {
                func_800FC660(0x17);
            }
            if (*(s16*)((u8*)mem + 0xE) == 0) {
                func_80800FC0_chdoor(arg0, 1);
            }
            if (mem->unk0 & 0x800) {
                func_8010A63C(arg0);
            }
            if (mem->unk0 & 0x2000) {
                *(u8*)((u8*)arg0 + 0x65) |= 1;
            }
            arg0->unk58 = (f32)mem->unkA * 0.00390625f;
            func_808005E4_chdoor(arg0, 0);
            func_80103110(arg0, 1);
            break;
        case 7:
            func_80800FC0_chdoor(arg0, 0);
            func_80103110(arg0, b);
            break;
        case 8:
            func_80800FC0_chdoor(arg0, 1);
            func_80103110(arg0, b);
            break;
        default:
            break;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_80800FC0_chdoor.s")
#else
// NONMATCHING: spill of entry at sp+0x18 instead of sp+0x1C (an extra local fixes it but grows the frame by 8)
typedef struct {
    u8 pad0[0x1E];
    u16 unk1E;
    u8 unk20;
    u8 unk21;
    u16 unk22_15 : 1;
    u16 unk22_0 : 15;
} ChDoorCutEntry;

void func_80800FC0_chdoor(Actor* arg0, s32 arg1)
{
    ChDoorCutEntry* entry;
    ChDoorMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (((ChDoorCutEntry*)((u8*)mem + arg1 * 8))->unk22_15) {
        entry = (ChDoorCutEntry*)((u8*)mem + arg1 * 8);
        if ((mem->unk0 & 0x80) && entry->unk22_0 != 0) {
            entry = (ChDoorCutEntry*)((u8*)mem + arg1 * 8);
            if (func_800DA9E4(entry->unk22_0, 1) == 0) {
                _capod_entrypoint_13(arg0->unk0, 0, entry->unk21, entry->unk1E);
            }
        } else {
            _capod_entrypoint_13(arg0->unk0, 0, entry->unk21, entry->unk1E);
        }
    }
}
#endif

s32 chdoor_entrypoint_1(Actor* arg0, s32 arg1, s32 arg2)
{
    ChDoorMem* mem;
    s32 a;
    s32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 7:
        if (arg2 != 0 && 0.0f == mem->unkA * 0.00390625f) {
            _chdoormake_entrypoint_5(arg0, arg2);
        }
        switch (arg0->unk70_10) {
        case 6:
            ((ChDoorBits*)mem)->unk8_25 = 1;
            break;
        case 1:
            func_80800754_chdoor(arg0);
            break;
        }
        break;
    case 8:
        if (!(mem->unk0 & 2)) {
            return 0;
        }
        switch (arg0->unk70_10) {
        case 3:
            ((ChDoorBits*)mem)->unk8_25 = 1;
            break;
        case 4:
            func_808008A0_chdoor(arg0);
            break;
        }
        break;
    case 0x49:
        a = mem->unk20;
        b = mem->unk28;
        if (a != -1 && _glcutDll_entrypoint_19(a)) {
            func_80800754_chdoor(arg0);
            return 1;
        }
        if (b != -1 && _glcutDll_entrypoint_19(b)) {
            func_808008A0_chdoor(arg0);
            return 1;
        }
        return 0;
    case 0x6F:
        if (!(mem->unk0 & 0x200)) {
            return 0;
        }
        return func_808013C0_chdoor(arg0, arg2);
    case 0xE:
        if (!(mem->unk0 & 0x4000)) {
            return 2;
        }
        if (arg2 == mem->unk21) {
            if (_capod_entrypoint_17(mem->unk24 * 0.00390625f)) {
                func_80800B14_chdoor(arg0, 3);
                return 3;
            }
        } else if (arg2 == mem->unk29) {
            if (_capod_entrypoint_17(mem->unk2C * 0.00390625f)) {
                func_80800B14_chdoor(arg0, 6);
            }
        }
        return 3;
    default:
        return 0;
    }
    return 1;
}

extern void flag_setValue(s32, s32);

void func_80801330_chdoor(Actor* arg0, s32 arg1)
{
    ChDoorMem* mem;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk4 == -1) {
        return;
    }
    if (mem->unk0 & 0x20) {
        return;
    }
    val = arg1 ? 1 : 0;
    if (mem->unk0 & 0x10) {
        flag_setValue(mem->unk4, val ? 0 : 1);
    } else {
        flag_setValue(mem->unk4, val);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/door/func_808013C0_chdoor.s")
#else
// NONMATCHING: same instructions, stack slot offsets differ (arrays 4-8 bytes higher)
s32 func_808013C0_chdoor(Actor* arg0, s32 arg1)
{
    f32 sp58[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    ChDoorMem* mem;
    f32 sp2C;
    f32 sinv;
    f32 y;

    mem = actor_getAdditionalMem(arg0, 0);
    character_getCoords(arg1, sp58);
    if (((u32)mem->unk8 >> 26) == 2) {
        y = (f32)mem->unk12;
    } else {
        y = arg0->position[1];
    }
    if (mlAbsF(sp58[1] - y) > 100.0f) {
        return 0;
    }
    sp2C = ml_cosf(arg0->rotation[1]) * 100.0f;
    sinv = ml_sinf() * 100.0f;
    sp48[0] = arg0->position[0] - sp2C;
    sp48[2] = arg0->position[2] - sinv;
    sp3C[0] = arg0->position[0] + sp2C;
    sp3C[2] = arg0->position[2] + sinv;
    ml_vec3f_getVecFromYaw(sp30, func_800F5F24(arg1), 200.0f);
    ml_vec3f_add(sp30, sp58);
    if (func_800F0AA4(sp48, sp3C, sp58, sp30) == 0) {
        return 0;
    }
    func_808009F4_chdoor(arg0);
    return 1;
}
#endif
