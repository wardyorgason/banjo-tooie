#include "common.h"

s32 func_800BEC10(void);
void func_800DBEFC(void *, s32, f32 *);
u32 character_getActiveIndex(void);
void *character_getPlayerState(s32);
void func_800946C4(void *, s32);
void func_800F7CF4(s32, s32, f32 *);
void func_808004B8_chcoderoombits(Actor *);
void func_8080040C_chcoderoombits(Actor *, s32, s32);
void func_80101FDC(Actor *, u32);
s32 func_800D3F2C(s32);
void _gcfrontend_entrypoint_9(s32);
s32 func_80800FDC_chcoderoombits(void);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void func_80800D90_chcoderoombits(Actor *, s32);
void func_8080091C_chcoderoombits(Actor *);
void func_80800998_chcoderoombits(Actor *);
s32 flag_getValue(GameFlag);
s32 func_80800B40_chcoderoombits();
s32 func_8080077C_chcoderoombits();

extern ActorData D_80801170_chcoderoombits;
ActorData* chcoderoombits_entrypoint_0()
{
    return &D_80801170_chcoderoombits;
}
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[2];
    u8 unkA;
    u8 padB;
    s32 unkC;
} ChCodeRoomBitsNode;

void _susubgame_entrypoint_0(Actor *, void *, s32);
typedef struct {
    u8 pad0[0x18];
    u8 unk18;
} ChCodeRoomBitsMem;
void *actor_getAdditionalMem(Actor *, u32);
void character_getCoords(s32, f32[3]);
s32 character_includedInTransformMask(s32, s32);
s32 func_8010C9B0(f32[3], u32);
s32 ability_getValue(s32);
void _susubgame_entrypoint_5(Actor *, s32, s32, s32, s32);
void flag_setValueTrue(GameFlag);
s32 func_800F6478(s32);
f32 ml_vec3f_distance(f32[3], f32[3]);
s32 character_isStable(s32);
s32 func_800F52B8(s32, s32);
void func_800F497C(s32);
void func_800F49D4(s32, void *, s32);
void func_800F4A8C(s32, f32 *, f32);
void func_800F4A00(s32, s32);
void func_800F7F98(u32, s32);
s32 func_800F5C94(s32);
s32 func_800C064C();
void func_8010D5DC();
void func_80800BF4_chcoderoombits(Actor *);
void _susubgame_entrypoint_12(s32, s32 *);
extern s32 D_80801308_chcoderoombits;
extern ChCodeRoomBitsNode D_808011F4_chcoderoombits;
void func_80800E28_chcoderoombits(Actor *);

void func_8080000C_chcoderoombits(Actor *arg0)
{
    u32 *p;

    p = func_80100074(arg0, 0, 0x182);
    _susubgame_entrypoint_0(arg0, p, 1);
    _susubgame_entrypoint_12((s32)p, &D_80801308_chcoderoombits);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_80800058_chcoderoombits.s")
#else
// NONMATCHING: stack slot offsets of locals differ (frame 72 vs 64); jump table label
void func_80800058_chcoderoombits(Actor *arg0)
{
    f32 sp34[3];
    ChCodeRoomBitsMem *mem;
    s32 ch;
    s32 sp28;
    f32 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    ch = character_getActiveIndex();
    character_getCoords(ch, sp34);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(0x6A) == 0) {
            p = arg0->position;
            if (func_8010C9B0(p, 0x15E) != 0) {
                if (character_includedInTransformMask(ch, 0x201) != 0) {
                    if (ability_getValue(0x16) != 0) {
                        sp28 = 0x1140;
                    } else {
                        sp28 = 0x115C;
                    }
                    _susubgame_entrypoint_5(arg0, (s32)mem, 4, 0, 0);
                    _subaddiedialog_entrypoint_11(arg0->unk0, sp28, 0xE, p, 0);
                    flag_setValueTrue(0x6A);
                }
            }
        } else {
            if (ability_getValue(0x16) != 0) {
                if (func_800F6478(ch) != 0) {
                    p = arg0->position;
                    if (100.0f < ml_vec3f_distance(p, sp34)) {
                        mem->unk18 = 0;
                    } else if (mem->unk18 == 0) {
                        if (character_isStable(ch) != 0) {
                            if (character_includedInTransformMask(ch, 0x201) != 0) {
                                if (func_800F52B8(ch, 0) != 6) {
                                    func_800F497C(ch);
                                    func_800F49D4(ch, func_8010D5DC, (s32)arg0->unk0);
                                    func_800F4A8C(ch, p, 0.6f);
                                    func_800F4A00(ch, 0);
                                    func_800F7F98(ch, 1);
                                    func_808004B8_chcoderoombits(arg0);
                                    func_80101FDC(arg0, 2);
                                    mem->unk18 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case 2:
        if (func_800F5C94(ch) == 4) {
            if (flag_getValue(0x6B) == 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1141, 6, 0, 0);
                flag_setValueTrue(0x6B);
                func_80101FDC(arg0, 3);
            } else {
                func_80101FDC(arg0, 4);
                func_800F7F98(ch, 0);
            }
        }
        break;
    case 4:
        if (func_800F5C94(ch) != 4) {
            func_80101FDC(arg0, 1);
            func_800946C4(character_getPlayerState(ch), 0);
        }
        break;
    case 5:
        if (func_800C064C() == -1) {
            func_80101FDC(arg0, 4);
        }
        break;
    case 3:
        break;
    }
    func_80800BF4_chcoderoombits(arg0);
}
#endif

s32 func_8080033C_chcoderoombits(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];

    switch (arg1) {
    case 0x2E:
        func_8080040C_chcoderoombits(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        func_800DBEFC((void *)func_800BEC10(), 4, sp24);
        func_800F7CF4(character_getActiveIndex(), 0x39, sp24);
        func_800946C4(character_getPlayerState(character_getActiveIndex()), 1);
        break;
    case 0x95:
        func_808004B8_chcoderoombits(arg0);
        func_80101FDC(arg0, 1);
        break;
    default:
        return 0;
    }
    return 1;
}

void _susubgame_entrypoint_4(Actor *, void *);
void func_800F7F98(u32, s32);

void func_8080040C_chcoderoombits(Actor *arg0, s32 arg1, s32 arg2)
{
    void *p;

    switch (arg1) {
    case 0x1140:
    case 0x115C:
        p = actor_getAdditionalMem(arg0, 0);
        _susubgame_entrypoint_4(arg0, p);
        break;
    case 0x1141:
        func_800F7F98(character_getActiveIndex(), 0);
        func_80101FDC(arg0, 4);
        break;
    case 0x115B:
        break;
    default:
        func_800F7F98(character_getActiveIndex(), 0);
        func_80101FDC(arg0, 4);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_808004B8_chcoderoombits.s")
#else
// NONMATCHING: n lands in a2 not a1, extra move v1,a1, the loop store comes out at 2(v1)
void func_808004B8_chcoderoombits(Actor *arg0)
{
    u8 *p;
    s16 *v1;
    ChCodeRoomBitsNode *n;

    p = actor_getAdditionalMem(arg0, 0);
    v1 = (s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x154);
    n = &D_808011F4_chcoderoombits;
    if (n->unk0) {
        *v1 = 0;
        do {
            n = (ChCodeRoomBitsNode *)((u8 *)n + 0xC);
            v1++;
            *v1 = 0;
        } while (n->unk0);
    }
    p[0x19] = 0;
    func_80800E28_chcoderoombits(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_8080052C_chcoderoombits.s")
#else
// NONMATCHING: flags 6/7/2 live in stack slots (not s6/s7/s2) and the node/cursor pointers are swapped in registers; frame 0x50 vs 0x40
s32 func_8080052C_chcoderoombits(Actor *arg0, u8 *arg1) {
    ChCodeRoomBitsNode *node;
    s16 *cur;
    void *mem;
    s32 flag2;
    s32 flag6;
    s32 flag7;
    s32 flag19;
    s32 more;

    flag2 = 0;
    flag6 = 0;
    flag7 = 0;
    cur = (s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x154);
    mem = actor_getAdditionalMem(arg0, 0);
    node = &D_808011F4_chcoderoombits;
    if (node->unk0 != 0) {
        do {
            if (func_80800B40_chcoderoombits(arg0, node) == 0) {
                do {
                    if (arg1[0] != ((u8 *)node->unk0)[*cur]) {
                        *cur = 0;
                        break;
                    }
                    if (node->unkA != 0) {
                        if (((u8 *)mem)[0x19] == 0) {
                            *cur = 0;
                            break;
                        }
                    } else if (((u8 *)mem)[0x19] != 0) {
                        *cur = 0;
                        break;
                    }
                    if (node->unkA == 0) {
                        flag6 = 1;
                    } else {
                        flag7 = 1;
                    }
                    *cur = *cur + 1;
                    if (((u8 *)node->unk0)[*cur] == 0) {
                        func_808004B8_chcoderoombits(arg0);
                        return func_8080077C_chcoderoombits(arg0, (void *)node);
                    }
                    if (node->unkA != 0) {
                        break;
                    }
                    if (flag2 != 0) {
                        break;
                    }
                    flag2 = 1;
                    func_80800D90_chcoderoombits(arg0, arg1[1] - 1);
                    func_800FC660(0xE);
                } while (0);
            }
            more = node->unkC;
            node++;
            cur++;
        } while (more != 0);
    }

    flag19 = ((u8 *)mem)[0x19];
    if (flag7 == 0 && flag6 != 0 && flag19 != 0) {
        func_8080091C_chcoderoombits(arg0);
    }
    if (flag7 != 0 && flag6 == 0) {
        func_80800998_chcoderoombits(arg0);
        func_80800E28_chcoderoombits(arg0);
    }
    if (flag6 != 0) {
        return 0;
    }
    if (flag7 != 0) {
        return 0;
    }
    func_808004B8_chcoderoombits(arg0);
    if (flag19 != 0) {
        return 0;
    }
    func_800FC660(0xF);
    if (flag_getValue(0x668)) {
        return 0;
    }
    flag_setValueTrue(0x668);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0x115A, 6, 0, 0);
    func_800F7F98(character_getActiveIndex(), 1);
    return 1;
}
#endif

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
} Struct_8080077C;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_8080077C_chcoderoombits.s")
#else
// NONMATCHING: v1/a1 register choice; the unkA/unk8 tail is a plain branch instead of branch-likely
s32 func_8080077C_chcoderoombits(Actor *arg0, Struct_8080077C *arg1) {
    void *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    if ((void *)arg1 == (void *)&D_808011F4_chcoderoombits) {
        func_800FC660(0xE);
        ((u8 *)mem)[0x19] = 1;
        return 0;
    }
    func_800FC660(0x10);
    switch (arg1->unk4) {
    case 1:
        func_800D3F2C(arg1->unk6);
        break;
    case 2:
        _gcfrontend_entrypoint_9(arg1->unk6);
        break;
    case 3:
        for (i = 0x20; i < 0x2D; i++) {
            _gcfrontend_entrypoint_9(i);
        }
        for (i = 0x60; i < 0x77; i++) {
            _gcfrontend_entrypoint_9(i);
        }
        for (i = 0x80; i != 0x86; i++) {
            _gcfrontend_entrypoint_9(i);
        }
        flag_setValueTrue(0xC08);
        flag_setValueTrue(0xC09);
        flag_setValueTrue(0xC0A);
        flag_setValueTrue(0xC0C);
        break;
    }
    if (arg1->unk8 == 0) {
        return 1;
    }
    if (func_80800FDC_chcoderoombits() == 1) {
        if (arg1->unkA == 0) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x115B, 6, 0, 0);
        }
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1->unk8, 6, 0, 0);
    func_800F7F98(character_getActiveIndex(), 1);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_8080091C_chcoderoombits.s")
#else
// NONMATCHING: a2 spills to 0x1C instead of 0x18; the unkA test is bnezl instead of beqzl
void func_8080091C_chcoderoombits(Actor *arg0)
{
    s16 *a2;
    u8 *v0;
    ChCodeRoomBitsNode *p;

    a2 = (s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x154);
    v0 = actor_getAdditionalMem(arg0, 0);
    *a2 = 0;
    v0[0x19] = 0;
    p = &D_808011F4_chcoderoombits;
    if (p->unk0) {
        do {
            if (!p->unkA) {
                *a2 = 0;
            }
            p = (ChCodeRoomBitsNode *)((u8 *)p + 0xC);
            a2++;
        } while (p->unk0);
    }
}
#endif

void func_80800998_chcoderoombits(Actor *arg0)
{
    ChCodeRoomBitsNode *p;
    s16 *a0;

    a0 = (s16 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x154);
    p = &D_808011F4_chcoderoombits;
    if (p->unk0) {
        do {
            if (!p->unkA) {
                *a0 = 0;
            }
            p = (ChCodeRoomBitsNode *)((u8 *)p + 0xC);
            a0++;
        } while (p->unk0);
    }
}

extern u8 D_808011B8_chcoderoombits[];
Actor *_subaddiefind_entrypoint_2(s32, s32);
void func_800EC398(Unk80132ED0 *, f32 *);
s32 func_8080052C_chcoderoombits(Actor *, u8 *);

typedef struct {
    u8 cell[12];
} ChCodeRoomBitsRow;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/chcoderoombits_entrypoint_1.s")
#else
// NONMATCHING: frame 0x48 not 0x50, 425.0f/0.005882353f load from .rodata not R_8080114C/R_80801150
void chcoderoombits_entrypoint_1(Actor *arg0, Unk80132ED0 *arg1)
{
    f32 sp44[3];
    f32 sp38[3];
    Actor *actor;
    s32 i;
    s32 j;

    actor = _subaddiefind_entrypoint_2(0x3CE, 0);
    if (actor->unk70_10 != 4) {
        return;
    }
    func_800DBEFC((void *)func_800BEC10(), 4, sp44);
    sp44[0] -= 510.0f;
    sp44[1] -= 425.0f;
    func_800EC398(arg1, sp38);
    i = (s32)((sp38[0] - sp44[0]) * 0.005882353f);
    j = (s32)((sp38[1] - sp44[1]) * 0.005882353f);
    if (i < 0 || i >= 6) {
        return;
    }
    if (j < 0 || j >= 5) {
        return;
    }
    if (((ChCodeRoomBitsRow *)D_808011B8_chcoderoombits)[j].cell[i * 2] == 0xFF) {
        return;
    }
    if (func_8080052C_chcoderoombits(actor, &((ChCodeRoomBitsRow *)D_808011B8_chcoderoombits)[j].cell[i * 2])) {
        func_80101FDC(actor, 5);
        func_808004B8_chcoderoombits(actor);
    }
}
#endif

s32 func_800D3E14(s32);
s32 func_800D3E6C(s32);
s32 func_800D3EC8(s32);
s32 _gcfrontend_entrypoint_3(s32);
s32 flag_getValue(GameFlag);

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u8 pad8[2];
    u8 unkA;
} ChCodeRoomBitsData;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_80800B40_chcoderoombits.s")
#else
// NONMATCHING: switch value in v1 not v0, extra jump to a shared tail, bottom tests are beqz where the original has beqzl/bnezl
s32 func_80800B40_chcoderoombits(Actor *arg0, ChCodeRoomBitsData *arg1)
{
    switch (arg1->unk4) {
    case 1:
        if (arg1->unkA) {
            return func_800D3EC8(arg1->unk6) ? 0 : 1;
        }
        return func_800D3E6C(arg1->unk6) ? 0 : 1;
    case 2:
        return _gcfrontend_entrypoint_3(arg1->unk6) ? 1 : 0;
    case 3:
        return flag_getValue(0xC0C) ? 1 : 0;
    }
    return 0;
}
#endif

s32 func_800BEA88(s32);
s32 timer_reachedValueInc(f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _glid_entrypoint_0(s32, s32, void *, Unk80132ED0 *);
void _chcoderoombits_entrypoint_2(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_80800BF4_chcoderoombits.s")
#else
// NONMATCHING: 0.2f/0.6f load from .rodata not R_80801154/R_80801158, constant registers swapped (f20/f24), actor ptr in s1 not s0
void func_80800BF4_chcoderoombits(Actor *arg0)
{
    u8 *p;
    Unk80132ED0 *owner;
    s32 id;
    s32 i;
    f32 zero;
    f32 one;
    f32 c06;
    f32 c02;

    p = actor_getAdditionalMem(arg0, 0);
    owner = arg0->unk0;
    id = func_800BEA88(0);
    zero = 0.0f;
    one = 1.0f;
    c06 = 0.6f;
    c02 = 0.2f;
    for (i = 0; i != 0x1A; i++, p += 12) {
        switch (*(s32 *)(p + 0x24)) {
        case 0:
            *(f32 *)(p + 0x1C) = zero;
            break;
        case 1:
            if (timer_reachedValueInc((f32 *)(p + 0x20), c02)) {
                *(s32 *)(p + 0x24) = 2;
            }
            *(f32 *)(p + 0x1C) = ml_map_f(*(f32 *)(p + 0x20), c02, c02, zero, one);
            break;
        case 2:
            *(f32 *)(p + 0x1C) = one;
            break;
        case 3:
            if (timer_reachedValueInc((f32 *)(p + 0x20), c06)) {
                *(s32 *)(p + 0x24) = 0;
            }
            *(f32 *)(p + 0x1C) = ml_map_f(*(f32 *)(p + 0x20), c06, c06, one, zero);
            break;
        }
        if (id) {
            _glid_entrypoint_0(id, i + 1, (void *)_chcoderoombits_entrypoint_2, owner);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_80800D90_chcoderoombits.s")
#else
// NONMATCHING: the constant 1 (case test and stores) is kept in v0 instead of a1; 0.6f/0.2f literals go to .rodata, not late_rodata
typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    s32 unk24;
} ChCodeRoomBitsEntry;

void func_80800D90_chcoderoombits(Actor *arg0, s32 arg1)
{
    ChCodeRoomBitsEntry *p;
    f32 t;

    p = (ChCodeRoomBitsEntry *)((u8 *)actor_getAdditionalMem(arg0, 0) + arg1 * 12);
    switch (p->unk24) {
    case 1:
    case 2:
        break;
    case 3:
        p->unk24 = 1;
        t = (0.6f - p->unk20) / 0.6f;
        p->unk20 = t * 0.2f;
        break;
    case 0:
        p->unk24 = 1;
        p->unk20 = 0.0f;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/func_80800E28_chcoderoombits.s")
#else
// NONMATCHING: IDO unrolls the 13-pair loop (original does not); 0.6f/0.2f load from .rodata not R_80801164/R_80801168; scratch registers differ
typedef struct {
    f32 timer;
    s32 state;
    s32 unk8;
} ChRoomBitsAnim;

typedef struct {
    ChRoomBitsAnim a;
    ChRoomBitsAnim b;
} ChRoomBitsAnimPair;

void func_80800E28_chcoderoombits(Actor *arg0)
{
    ChRoomBitsAnimPair *p;
    s32 i;

    p = (ChRoomBitsAnimPair *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x20);
    for (i = 0; i != 0xD; i++, p++) {
        switch (p->a.state) {
        case 0:
            break;
        case 1:
            p->a.state = (s32)(((0.2f - p->a.timer) / 0.2f) * 0.6f);
            break;
        case 2:
            p->a.state = 3;
            p->a.timer = 0.0f;
            break;
        case 3:
            break;
        }
        switch (p->b.state) {
        case 0:
            break;
        case 1:
            p->b.state = (s32)(((0.2f - p->b.timer) / 0.2f) * 0.6f);
            break;
        case 2:
            p->b.state = 3;
            p->b.timer = 0.0f;
            break;
        case 3:
            break;
        }
    }
}
#endif

extern s32 D_80801318_chcoderoombits;
Actor *func_80106790(Unk80132ED0 *);
void func_800F3320(void *, void *, void *, s32);
void func_800F2EA0(u8 *, u8 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/chcoderoombits_entrypoint_2.s")
#else
// NONMATCHING: frame 0x48 instead of 0x38 (arg home area allocated), buffer at sp+0x2C not sp+0x28
void chcoderoombits_entrypoint_2(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3, Unk80132ED0 *arg4)
{
    Actor *actor;
    u8 *p;
    u8 *end;
    u8 buf[0x10];

    actor = func_80106790(arg4);
    p = actor_getAdditionalMem(actor, 0);
    func_800F3320(buf, arg1 + 0xC, &D_80801318_chcoderoombits, *(s32 *)(p + arg0 * 12 + 0x10));
    end = arg1 + arg3 * 0x10;
    while (arg1 < end) {
        func_800F2EA0(arg2 + 0xC, buf);
        arg1 += 0x10;
        arg2 += 0x10;
    }
}
#endif

s32 func_800D3E14(s32);

s32 func_80800FDC_chcoderoombits(void)
{
    s32 count;
    s32 i;

    count = 0;
    for (i = 1; i != 0xD; i++) {
        if (func_800D3E14(i)) {
            count++;
        }
    }
    return count;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801040_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801048_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801054_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_8080105C_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801068_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801074_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_8080107C_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801088_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801090_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_8080109C_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010A8_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010B4_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010C0_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010CC_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010D4_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010E0_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010EC_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_808010F4_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801100_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801108_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_8080111C_chcoderoombits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/coderoombits/R_80801128_chcoderoombits.s")
