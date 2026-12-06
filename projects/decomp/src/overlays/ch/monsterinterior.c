#include "common.h"

s32 func_80800C38_chmonsterinterior(Actor *, u8 *);
f32 rand_fBounded(f32, f32);
void func_800D2498(s32, s32, s32);
s32 func_800CEAD0(s32);
s32 func_800D9154(f32 *, f32);
f32 rand_f(void);
void func_80108B04(Actor *, u32);
s32 _susubgame_entrypoint_9(void);
void _susubgame_entrypoint_5(Actor *, s32, s32, s32, s32);
s32 _subaddiedialog_entrypoint_11(void *, u32, u32, f32 *, u32);
s32 collectable_isCollected(s32, s32);
void func_80801114_chmonsterinterior(Actor *, s32, s32);
s32 func_80801180_chmonsterinterior(Actor *, s32, s32);
void func_80800A44_chmonsterinterior(Actor *, s32);
void _subaddiemulti_entrypoint_1(s32, s32);
void func_800BF544(s32, s32, s32);
void _subaddiemulti_entrypoint_2();
s32 _gcstatusDll_entrypoint_11(void);
s32 func_800D3948(void);
s32 func_800F7B9C(s32, u32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
u32 func_800FDC28(u32);
void func_80101FDC(Actor *, u32);
void func_800F7C0C(s32, s32, f32);
void func_800F8300(s32, s32, f32 *);
void _sumultiscore_entrypoint_6(void *);
s32 _subaddiefind_entrypoint_9(s32);
s32 func_800C954C(void);
s32 flag_getValue(s32);
s32 _sumultiscore_entrypoint_8(void *, s32, s32);
void _sumultiscore_entrypoint_11(void *, s32, s32, f32);
void func_800AA20C(s32, s32);
void func_800FC6B0(u32);
s32 func_800D2054(s32, s32, s32);
s32 collectable_isSpawned(s32, s32);
s32 func_800D395C(void);

typedef struct {
    u8 pad0[8];
    f32 unk8;
    u8 padC[0x1C];
    f32 unk28;
} MonsterInteriorTimer;
s32 func_80801C1C_chmonsterinterior(MonsterInteriorTimer *);
s32 func_80801C78_chmonsterinterior(MonsterInteriorTimer *);
f32 time_getDelta(void);
s32 actor_disableCollision(Actor *);
void _subaddiefade_entrypoint_3(Actor *);
void func_8010C93C(Actor *, f32 *, f32);
f32 _subaddiejoy_entrypoint_9(Actor *, f32 *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
void func_8010C3A8(Actor *, u32, f32);
s32 _subaddierouteDll_entrypoint_4(Actor *);
void _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
void _subaddierouteDll_entrypoint_6(Actor *, void *, u32, u32, f32, s32, s32);
void _subaddierouteDll_entrypoint_5(Actor *, void *, u32, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
s32 func_8010B990(Actor *, s32);
s32 timer_reachedZero(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 func_8010D930(s32, s32, f32 *, s32 *);
extern s32 D_80802030_chmonsterinterior;

/* prototypes for this unit (monsterinterior) */
void func_80101074(void *);
s32 func_801015D0(Actor *);
void func_8010DC50(s32);
void func_8010DCB4(s32);
void func_8010DD20(Actor *, s32, s32);
extern s32 D_80801E58_chmonsterinterior;
s32 func_808017F0_chmonsterinterior(Actor *, s32, s32);
void func_80801930_chmonsterinterior(Actor *, s32);
void func_80800E0C_chmonsterinterior(Actor *);
void func_808011BC_chmonsterinterior(Actor *);
void func_808014E8_chmonsterinterior(Actor *);

extern ActorData D_80801E80_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_0()
{
    return &D_80801E80_chmonsterinterior;
}
extern ActorData D_80801EC8_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_1()
{
    return &D_80801EC8_chmonsterinterior;
}
extern ActorData D_80801F10_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_2()
{
    return &D_80801F10_chmonsterinterior;
}
extern ActorData D_80801F58_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_3()
{
    return &D_80801F58_chmonsterinterior;
}
extern ActorData D_80801FA0_chmonsterinterior;
ActorData* chmonsterinterior_entrypoint_4()
{
    return &D_80801FA0_chmonsterinterior;
}
void _susubgame_entrypoint_11(s32);
void func_8080003C_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (!func_800F6438(character_getActiveIndex())) {
        actor_mark_delete(arg0);
        return;
    }
    *(s32 *)mem = 0;
    _susubgame_entrypoint_0(arg0, mem + 0x10, 0);
    _susubgame_entrypoint_11(0);
    arg0->unk6C_0 = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808000BC_chmonsterinterior.s")
#else
// NONMATCHING: registers/stack slots/scheduling only (no callee-saved regs in original, frame 0x28)
void func_808000BC_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    f32 r;

    switch (arg0->unk70_10) {
        case 1:
            break;
        case 3:
            idx = character_getActiveIndex();
            func_800D2498(0xF7, *(s32 *)mem, 0);
            if (func_800CEAD0(arg0->unk6C_0)) {
                *(s32 *)(mem + 8) = func_80800C38_chmonsterinterior(arg0, mem + 0xC);
                func_800F8300(idx, 2, NULL);
                func_800F7C0C(idx, 0x5F, 0.0f);
                func_80101FDC(arg0, 4);
            } else {
                r = rand_fBounded(0.5f, 1.0f);
                if (func_800D9154((f32 *)((u8 *)arg0 + 0x58), r)) {
                    r = rand_f();
                    if (r < 0.166666f) {
                        func_80108B04(arg0, 0);
                    } else if (r < 0.5f) {
                        func_80108B04(arg0, 1);
                    } else {
                        func_80108B04(arg0, 2);
                    }
                }
            }
            break;
        case 4:
            if (_susubgame_entrypoint_9()) {
                _susubgame_entrypoint_5(arg0, (s32)(mem + 0x10), 5, 1, 0);
                _subaddiedialog_entrypoint_11(arg0->unk0, *(s32 *)(mem + 8), *(s32 *)(mem + 0xC), NULL, 0xB3);
                func_80101FDC(arg0, 5);
            }
            break;
        case 7:
            if (collectable_isCollected(0x2E, 1)) {
                func_800F8300(character_getActiveIndex(), 2, NULL);
                *(s32 *)(mem + 8) = 0xCEB;
                *(s32 *)(mem + 0xC) = 0x46;
                func_80101FDC(arg0, 4);
            }
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808002D4_chmonsterinterior.s")
#else
// NONMATCHING: func_808009C0 called via jalr (its prototype has f32 arg2, original passes an int, so it is cast); register numbers, schedule, jump table label
void func_8080078C_chmonsterinterior(Actor *, s32, s32);
s32 func_808009C0_chmonsterinterior(Actor *, s32, f32);
void func_8080068C_chmonsterinterior(Actor *);
extern void _bsfirstp_entrypoint_18();
s32 func_808002D4_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *p = actor_getAdditionalMem(arg0, 0);
    s32 idx;

    switch (arg1) {
    default:
    case 0x2F:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x36:
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x4A:
    case 0x4B:
    case 0x4C:
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x58:
        return 0;
    case 0x2E:
        func_8080078C_chmonsterinterior(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x30:
        return ((s32 (*)(Actor *, s32, s32))func_808009C0_chmonsterinterior)(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
    case 0x3D:
        func_80800A44_chmonsterinterior(arg0, arg2);
        return 1;
    case 0xB:
        if (arg2 == 6) {
            _susubgame_entrypoint_4(arg0, p + 0x10);
            func_800F7B9C(character_getActiveIndex(), 0x62);
            func_800F82D4(character_getActiveIndex(), 0);
            func_80101FDC(arg0, 7);
            return 4;
        }
        return 3;
    case 0x49:
        idx = character_getActiveIndex();
        if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) != 1) {
            return 0;
        }
        if (_glcutDll_entrypoint_20()) {
            actor_mark_delete(arg0);
            return 0;
        }
        if (!func_800DA9E4(0x370, 1)) {
            func_800F49D4(idx, _bsfirstp_entrypoint_18, 0);
            _susubgame_entrypoint_6(arg0, p + 0x10, 0, 0x20, 0);
            _chintrotext_entrypoint_2(1);
        } else {
            func_800F49D4(idx, 0, 0);
            func_800F7B9C(idx, 0x8F);
            func_800F7B9C(idx, 0x63);
            func_800F7C58(idx, 0x61, 0);
            _susubgame_entrypoint_5(arg0, (s32)(p + 0x10), 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 0x46, 0, 0xB3);
            func_800F82D4(character_getActiveIndex(), 2);
        }
        func_80101FDC(arg0, 2);
        return 1;
    case 0x77:
        _subaddiedialog_entrypoint_11(arg0->unk0, func_800D395C() ? 0x181A : 0x17F2, 0x46, 0, 0xB3);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, p + 0x10, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
    case 0x59:
        if (arg2 == 0xCEB) {
            _susubgame_entrypoint_4(arg0, p + 0x10);
        } else if (arg2 == 0xCEC) {
            func_8080068C_chmonsterinterior(arg0);
            _susubgame_entrypoint_4(arg0, p + 0x10);
        }
        return 1;
    }
}
#endif

void func_8080060C_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    if (func_800CEAA8(arg0->unk6C_0)) {
        func_800CE88C(arg0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, mem + 0x10)) {
        _susubgame_entrypoint_4(arg0, mem + 0x10);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_8080068C_chmonsterinterior.s")
#else
// NONMATCHING: register names; float 0.01f in .rodata vs R_ label; 0x3C arg const-folded vs cvt.s.w
void func_8080068C_chmonsterinterior(Actor *arg0)
{
    s32 i;

    _subaddiemulti_entrypoint_2();
    func_80101FDC(arg0, 3);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (!func_800D3948()) {
            func_800F7B9C(i, 0x73);
            func_800F7C0C(i, 0x5F, -1.0f);
        } else {
            func_800F7C0C(i, 0x5F, -1.0f);
        }
    }
    func_800CE8D8(arg0->unk6C_0, 0x3C, 0x3C);
    func_800CE88C(arg0->unk6C_0, 1);
    arg0->unk58 = 0.01f;
    func_800FDC28(0xC);
}
#endif

void func_80108BD4(Actor *, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_8080078C_chmonsterinterior.s")
#else
// NONMATCHING: only the jump table label / .rodata position differs
void func_8080078C_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *p = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
    case 0x17F2:
    case 0x181A:
        if (arg2 > 0) {
            _susubgame_entrypoint_6(arg0, p + 0x10, 3, 0x20, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17F3, 0x44, 0, 0xB3);
            func_80108B04(arg0, 0);
        } else {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, 0, 0xB3);
        }
        _gcfrontend_entrypoint_9(0x6B);
        break;
    case 0x17F3:
        _susubgame_entrypoint_5(arg0, (s32)(p + 0x10), 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, 0, 0xB3);
        break;
    case 0xCEB:
        func_800F82D4(character_getActiveIndex(), 0);
        func_80101FDC(arg0, 6);
        if (func_800D395C()) {
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else if (arg2 > 0) {
            _gcgoto_entrypoint_1(0x123, 1);
        } else {
            func_80108BD4(arg0, 0xCEB);
        }
        break;
    case 0xCEC:
        func_80108BD4(arg0, 0xCEC);
        break;
    case 0x17FA:
        _susubgame_entrypoint_6(arg0, p + 0x10, 6, 0x20, 0);
        collectable_spawnItem(0x2E, 1, 0, 1, 0);
        break;
    case 0x17F4:
    case 0x17F5:
    case 0x17F6:
    case 0x17F8:
    case 0x17F9:
    case 0x17FB:
    case 0x17FC:
    case 0x17FD:
    case 0x17FE:
    case 0x17FF:
    case 0x1800:
    case 0x1801:
    case 0x1802:
    case 0x1803:
    case 0x1804:
    case 0x1805:
    case 0x1806:
    case 0x180A:
    case 0x180B:
    case 0x180C:
    case 0x180D:
    case 0x180E:
    case 0x180F:
    case 0x1810:
    case 0x1811:
    case 0x1812:
    case 0x1813:
    case 0x1814:
    case 0x1815:
    case 0x1816:
    case 0x1817:
    case 0x1818:
    case 0x1819:
        break;
    case 0x17F7:
    case 0x1807:
    case 0x1808:
    case 0x1809:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, 0, 0xB3);
        break;
    }
}
#endif

s32 func_800D211C(s32);
s32 func_808009C0_chmonsterinterior(Actor *arg0, s32 arg1, f32 arg2)
{
    s32 *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
        case 0x17F7:
            return *mem;
        case 0x17F3:
            return 0x4B;
        case 0x1808:
        case 0x181A:
            return func_800D211C(0x85);
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800A44_chmonsterinterior.s")
#else
// NONMATCHING: frame 72 vs 80, stack slots 4-8 low, regs; the 0x70 store is in the jal delay slot in the original
extern void func_800CD08C(s32, f32 *);
extern s32 func_80105138(Actor*, f32*, f32, f32, f32*);
extern Actor* func_80108528(s32, f32[3], s32, Actor **);
void func_80800BC8_chmonsterinterior(Actor *, s32);

void func_80800A44_chmonsterinterior(Actor *arg0, s32 arg1)
{
    f32 sp40[3];
    Actor *actor;
    u8 *mem;
    f32 sp3C;
    s32 flag;

    switch (arg1) {
    case 0:
    case 1:
    case 2:
        flag = func_800D3948();
        mem = actor_getAdditionalMem(arg0, 0);
        if (_susubgame_entrypoint_2(arg0, mem + 0x10)) {
            ml_vec3f_copy(sp40, arg0->position);
        } else {
            func_800CD08C(arg0->unk70_25 - 1, sp40);
        }
        sp40[1] = arg0->position[1];
        func_80105138(arg0, sp40, 200.0f, -200.0f, &sp3C);
        sp40[1] = sp3C;
        actor = func_80108528(arg1 + 0x452, sp40, rand_iBounded(0, 0x167), &arg0);
        actor->unk3C = arg0->unk0;
        actor->actorData[5] = arg1;
        *(u8 *)((u8 *)actor + 0x65) = (*(u8 *)((u8 *)actor + 0x65) & 0xEF) | ((flag << 4) & 0x10);
        actor->unk6C_0 = arg0->unk6C_0;
        *(u8 *)((u8 *)actor + 0x65) = (*(u8 *)((u8 *)actor + 0x65) & 0xF7) | ((_susubgame_entrypoint_2(arg0, mem + 0x10) << 3) & 8);
        *(u8 *)((u8 *)actor + 0x70) = (*(u8 *)((u8 *)actor + 0x70) & 0xFE) | ((flag == 0) & 1);
        func_80800BC8_chmonsterinterior(actor, arg1);
        break;
    }
}
#endif

extern u16 D_80801FE8_chmonsterinterior[];
extern u16 D_80801FF0_chmonsterinterior[];
void func_80800BC8_chmonsterinterior(Actor *arg0, s32 arg1)
{
    if (func_800D3948()) {
        func_801032B0(arg0, D_80801FF0_chmonsterinterior[arg1], arg0->unk0->unk16);
    } else {
        func_801032B0(arg0, D_80801FE8_chmonsterinterior[arg1], arg0->unk0->unk16);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800C38_chmonsterinterior.s")
#else
// NONMATCHING: original is -O0 style: frame 0x40 vs 0x30, every value spilled/reloaded, unfilled delay slots, xori/sltiu compare shapes; same calls, constants and stores
s32 func_80800C38_chmonsterinterior(Actor *arg0, u8 *arg1)
{
    s32 mem0 = *(s32 *)actor_getAdditionalMem(arg0, 0);
    s32 spawned = collectable_isSpawned(0x2E, 1);
    s32 a = func_800D395C();
    s32 bRaw = func_800D2054(0, 0x85, mem0);
    s32 b;
    s32 c;
    s32 r;

    b = 0;
    if (bRaw == 1) {
        b = (spawned != 0) || (a != 0);
    }
    c = 0;
    if (mem0 >= 0x4B && spawned == 0) {
        c = (a == 0);
    }
    func_800FDC28(0);
    func_800FC6B0((c != 0 || b != 0) ? 0x16 : 0x17);
    *(s32 *)arg1 = 6;
    if (c != 0) {
        r = 0x17FA;
    } else if (b != 0) {
        r = 0x17F7;
    } else if (func_800D395C() != 0) {
        *(s32 *)arg1 = 0x46;
        r = 0xCEB;
    } else if (spawned == 0) {
        r = 0x1807;
    } else {
        r = (bRaw != 0) ? 0x1808 : 0x1809;
    }
    return r;
}
#endif

void _sumultiscore_entrypoint_3(void*);
void _sumultiscore_entrypoint_4(void*, s32, s32, s32);
void _subaddiemulti_entrypoint_3(s32);
void func_80800DA4_chmonsterinterior(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);

    _subaddiemulti_entrypoint_3(0xA);
    arg0->unk6C_0 = 5;
    _sumultiscore_entrypoint_3(mem + 0x28);
    _sumultiscore_entrypoint_4(mem + 0x28, 8, 0, 1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80800E0C_chmonsterinterior.s")
#else
// NONMATCHING: frame 0x38 vs 0x40, stack slots 8 low, register names, scheduling; 0.6f from .rodata vs R_ label
void func_80800E0C_chmonsterinterior(Actor *arg0)
{
    u8 *mem;
    s32 s1;
    s32 s2;
    s32 s3;
    f32 r;
    Actor *a;

    a = arg0;
    mem = actor_getAdditionalMem(a, 0);
    _sumultiscore_entrypoint_6(mem + 0x28);
    switch (a->unk70_10) {
    case 1:
        if (func_800C954C()) {
            return;
        }
        if (flag_getValue(0x6AD)) {
            return;
        }
        _subaddiedialog_entrypoint_11(a->unk0, 0xCEC, 7, NULL, 0xB3);
        func_80101FDC(a, 2);
        break;
    case 3:
        if (func_800CEAD0(a->unk6C_0 & 0x1FF)) {
            func_808011BC_chmonsterinterior(a);
            return;
        }
        s1 = _subaddiefind_entrypoint_9(0x453);
        s2 = _subaddiefind_entrypoint_9(0x452);
        s3 = _subaddiefind_entrypoint_9(0x454);
        if (s3 + s2 + s1 >= 5) {
            return;
        }
        r = rand_fBounded(0.5f, 1.0f);
        if (func_800D9154((f32 *)((u8 *)a + 0x58), r / (f32)_gcstatusDll_entrypoint_11())) {
            r = rand_f();
            if (r < 0.25f) {
                s1 = 0;
            } else if (r < 0.6f) {
                s1 = 1;
            } else {
                s1 = 2;
            }
            func_80108B04(a, s1);
        }
        break;
    case 4:
        if (!_susubgame_entrypoint_9()) {
            return;
        }
        _susubgame_entrypoint_5(a, (s32)(mem + 0x10), 5, 1, 0);
        _subaddiedialog_entrypoint_11(a->unk0, *(s32 *)(mem + 8), *(s32 *)(mem + 0xC), NULL, 0xB3);
        func_80101FDC(a, 5);
        break;
    }
}
#endif

void _sumultiscore_entrypoint_12(void*, s32, s32);
void func_8080101C_chmonsterinterior(Actor *arg0, s32 arg1)
{
    _sumultiscore_entrypoint_12((u8*)actor_getAdditionalMem(arg0, 0) + 0x28, arg1, 1);
}

s32 func_80801050_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x2E:
            func_80801114_chmonsterinterior(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x30:
            return func_80801180_chmonsterinterior(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        case 0x3D:
            func_80800A44_chmonsterinterior(arg0, arg2);
            break;
        case 0x95:
            _subaddiemulti_entrypoint_1(0, 0);
            func_800BF544(0, 0, 0);
            func_800BF544(1, 0, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080068C_chmonsterinterior(Actor *);
void func_80801114_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0xCEC:
            func_8080068C_chmonsterinterior(arg0);
            break;
        case 0x17F8:
        case 0x17F9:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(arg0, 6);
            _gcfrontend_entrypoint_10();
            break;
    }
}

s32 func_80801180_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x17F8) {
        return ((s32 *)actor_getAdditionalMem(arg0, 0))[1] + 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808011BC_chmonsterinterior.s")
#else
// NONMATCHING: frame 0x78 vs 0x80, arr at sp+0x54 vs sp+0x5C, register names, scheduling in the sort loop
void func_808011BC_chmonsterinterior(Actor *arg0)
{
    u8 *mem;
    s32 arr[8];
    s32 best;
    s32 i;
    s32 j;
    s32 tmp;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    best = -1;
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        arr[i] = _sumultiscore_entrypoint_8(mem + 0x28, i, 8);
        if (best < arr[i]) {
            best = arr[i];
        }
        func_800AA20C(i, arr[i]);
    }
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (best == arr[i]) {
            _sumultiscore_entrypoint_11(mem + 0x28, i, 8, 3.0f);
        }
    }
    for (j = 1; j < _gcstatusDll_entrypoint_11(); j++) {
        for (i = j; i > 0 && arr[i - 1] < arr[i]; i--) {
            tmp = arr[i];
            arr[i] = arr[i - 1];
            arr[i - 1] = tmp;
        }
    }
    func_800FC6B0(0x16);
    i = 0;
    if (arr[0] != arr[1]) {
        while (_sumultiscore_entrypoint_8(mem + 0x28, i, 8) != arr[0]) {
            i++;
        }
        *(s32 *)(mem + 4) = i;
        val = 0x17F8;
    } else {
        val = 0x17F9;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    func_80101FDC(arg0, 4);
    *(s32 *)(mem + 8) = val;
    *(s32 *)(mem + 0xC) = 6;
}
#endif

extern void func_8010A3E8(Actor*, f32);
extern void func_80102FDC(Actor*, f32);
extern s32 _subaddieDll_entrypoint_1(Actor*);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
extern void _subaddierouteDll_entrypoint_1(Actor*);
extern s32 func_8010D930(s32, s32, f32*, s32*);
extern s32 D_8080201C_chmonsterinterior;
f32 func_80801ADC_chmonsterinterior(s32, f32 *);
f32 func_80801B7C_chmonsterinterior(s32);

void func_808013D0_chmonsterinterior(Actor *arg0)
{
    u8 *mem;
    s32 mode;

    mem = actor_getAdditionalMem(arg0, 0);
    mode = arg0->actorData[5];
    func_8010A3E8(arg0, 0.3f);
    *(s32 *)(mem + 0xC) = 0;
    arg0->position[1] -= 250.0f;
    *(f32 *)&arg0->actorData[4] = 0.6f;
    *(f32 *)((u8 *)arg0 + 0x30) = func_80801ADC_chmonsterinterior(mode, (f32 *)(mem + 0x28));
    arg0->unk58 = func_80801B7C_chmonsterinterior(mode);
    func_80102FDC(arg0, rand_fBounded(0.6f, 0.8f));
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    _subaddierouteDll_entrypoint_1(arg0);
    if (arg0->unk64_19) {
        *(u8 *)((u8 *)arg0 + 0x64) &= ~1;
        arg0->unk58 = 5.5f;
    }
    func_8010D930(4, arg0->unk70_0, arg0->position, &D_8080201C_chmonsterinterior);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808014E8_chmonsterinterior.s")
#else
// NONMATCHING: float constants in .rodata not R_ labels; one lwc1 scheduled after the sb; register names
void func_808014E8_chmonsterinterior(Actor *arg0)
{
    u8 *mem;
    f32 dt;
    f32 f0;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    if (arg0->unk70_10 != 4 && func_800CEAD0(arg0->unk6C_0) && !arg0->unk64_19) {
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 4);
        _subaddiefade_entrypoint_3(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        if (func_80801C1C_chmonsterinterior((MonsterInteriorTimer *)arg0)) {
            func_80101FDC(arg0, 2);
        }
        break;
    case 2:
        func_8010C93C(arg0, arg0->position, 1.0f);
        if (arg0->unk64_29) {
            f0 = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
            *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)(mem + 0x28) * 1.4f;
            func_80102BF8(arg0, 0.2f, 8.0f, 600.0f);
            func_8010C3A8(arg0, 0x200025, f0);
        } else {
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                _subaddierouteDll_entrypoint_7(arg0, mem, *(f32 *)((u8 *)arg0 + 0x48),
                    arg0->unk54, 400.0f, 0x4802);
                *(s32 *)(mem + 0xC) = *(u16 *)(mem + 6);
            }
            _subaddierouteDll_entrypoint_6(arg0, mem, *(s32 *)(mem + 0xC), 0x3F, 0.4f, 0x14, 0x28);
            _subaddierouteDll_entrypoint_5(arg0, mem, *(u32 *)(mem + 0xC), 0.2f, 4.0f, 200.0f);
            *(f32 *)((u8 *)arg0 + 0x24) = func_800F15F8(*(f32 *)((u8 *)arg0 + 0x24),
                *(f32 *)((u8 *)arg0 + 0x30), dt * 800.0f);
            if (!arg0->unk64_19) {
                func_8010B990(arg0, 0x325);
            }
        }
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 3);
            *(u8 *)((u8 *)arg0 + 0x64) &= ~1;
            *(f32 *)((u8 *)arg0 + 0x28) = 0.6f;
        }
        break;
    case 3:
        if (!arg0->unk64_19) {
            f0 = ml_map_f(*(f32 *)((u8 *)arg0 + 0x28), 0.0f, 0.6f, 1.0f, 0.0f);
            if (f0 > 0.3f) {
                func_8010D930(5, arg0->unk70_0, arg0->position, &D_80802030_chmonsterinterior);
                *(u8 *)((u8 *)arg0 + 0x65) |= 8;
            }
        }
        if (func_80801C78_chmonsterinterior((MonsterInteriorTimer *)arg0)) {
            actor_mark_delete(arg0);
        }
        break;
    case 4:
        break;
    }
}
#endif

void func_808017E8_chmonsterinterior(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_808017F0_chmonsterinterior.s")
#else
// NONMATCHING: case-body block order, one beql vs beq, and arg2 kept in a stack slot
s32 func_808017F0_chmonsterinterior(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x1F:
            if (arg0->unk64_20)
            {
                func_8010DD20(arg0, arg0->unk6C_9 - 0x44B, arg2);
            }
            else
            {
                func_801015D0(arg0);
            }
            return 1;
        case 0x29:
            if (!arg0->unk64_20)
            {
                return 1;
            }
            func_8010DC50(arg0->unk6C_9 - 0x44B);
            return 1;
        case 0x2A:
            if (!arg0->unk64_20)
            {
                return 1;
            }
            func_8010DCB4(arg0->unk6C_9 - 0x44B);
            return 1;
        case 0x40:
            func_80801930_chmonsterinterior(arg0, arg2);
            return 1;
        case 0x99:
            func_80101074(arg0->unk64_20 ? NULL : &D_80801E58_chmonsterinterior);
            return 1;
    }
    return 0;
}
#endif

extern s16 D_80801E50_chmonsterinterior[];
extern s16 D_8080208C_chmonsterinterior[];
extern s32 D_80802044_chmonsterinterior[];
extern s32 D_8080207C_chmonsterinterior[];
s32 _sumultiscore_entrypoint_7(void *, s32, s32, s32);
s32 _subaddiemulti_entrypoint_5(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/monsterinterior/func_80801930_chmonsterinterior.s")
#else
// NONMATCHING: stack slots of locals shifted by 4 (same frame size); otherwise identical
void func_80801930_chmonsterinterior(Actor *arg0, s32 arg1)
{
    s32 *mem;
    s32 var;
    s32 obj;
    s32 a;
    f32 sp38[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    if (func_800D3948()) {
        var = 2;
    } else {
        var = rand_iBounded(6, 8);
    }
    obj = func_800B53A4(var);
    a = _subaddiemulti_entrypoint_5(arg1);
    func_80103DFC(arg0, sp38);
    func_800BABB8(obj, sp38, sp38, 1.0f, D_80802044_chmonsterinterior);
    func_800BA670((void *)obj, D_8080208C_chmonsterinterior[arg0->actorData[5]]);
    func_800BA22C(obj, var);
    if (func_800D3948()) {
        _sumultiscore_entrypoint_7((u8 *)mem + 0x28, a, 8, D_80801E50_chmonsterinterior[arg0->actorData[5]]);
    } else {
        mem[0] += D_80801E50_chmonsterinterior[arg0->actorData[5]];
    }
    func_8010D930(1, arg0->unk70_0, sp38, D_8080207C_chmonsterinterior);
    func_80103DFC(arg0, sp2C);
    _chscorepoints_entrypoint_2(D_80801E50_chmonsterinterior[arg0->actorData[5]], a, sp2C, 1);
    actor_mark_delete(arg0);
    if (*(u16 *)(arg1 + 0x18) & 1) {
        func_8010114C((void *)arg1, 0x98, 0);
    }
}
#endif

f32 rand_fBounded(f32, f32);
f32 func_80801ADC_chmonsterinterior(s32 arg0, f32 *arg1)
{
    switch (arg0) {
        case 0:
            return rand_fBounded(500.0f, *arg1 = 600.0f);
        case 1:
            return rand_fBounded(350.0f, *arg1 = 450.0f);
        case 2:
            return rand_fBounded(200.0f, *arg1 = 300.0f);
    }
    return -1.0f;
}

f32 func_80801B7C_chmonsterinterior(s32 arg0)
{
    switch (arg0) {
        case 0:
            return rand_fBounded(2.5f, 3.0f);
        case 1:
            return rand_fBounded(3.0f, 3.5f);
        case 2:
            return rand_fBounded(3.5f, 4.5f);
    }
    return -1.0f;
}

s32 timer_reachedZero(f32*);
f32 func_800F12D4(f32, f32, f32, f32, f32);

s32 func_80801C1C_chmonsterinterior(MonsterInteriorTimer *arg0)
{
    s32 ret = timer_reachedZero(&arg0->unk28);
    arg0->unk8 = func_800F12D4(arg0->unk28, 0.0f, 0.6f, 0.0f, -250.0f);
    return ret;
}

s32 func_80801C78_chmonsterinterior(MonsterInteriorTimer *arg0)
{
    s32 ret = timer_reachedZero(&arg0->unk28);
    arg0->unk8 = func_800F12D4(arg0->unk28, 0.0f, 0.6f, -250.0f, 0.0f);
    return ret;
}
