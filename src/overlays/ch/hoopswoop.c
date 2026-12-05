#include "common.h"
#include "ba/playerstate.h"

void* actor_getAdditionalMem(Actor*, u32);
s32 func_800CEAA8(s32);
void func_800CE88C(s32, s32);
void _sumultiscore_entrypoint_6(void*);
s32 _subaddiefind_entrypoint_9(s32);
s32 _susubgame_entrypoint_9(void);
s32 func_800D9154(f32*, f32);
s32 func_800C954C(void);
s32 timer_reachedZero(f32*);
void func_808015A4_chhoopswoop(Actor*);
void func_80101FDC(Actor*, u32);
void func_80108B04(Actor*, u32);
void func_8010D930(s32, s32, f32*, s32*);
s32 func_800B53A4(s32);
void func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, s32);
void func_800BA22C(s32, s32);
void func_800BF744(s32, s32);
void func_800BF544(s32, s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_percentChance(f32);
u32 character_getActiveIndex(void);
PlayerState* character_getPlayerState(s32);
void func_800946C4(PlayerState*, s32);
void func_800FDC28(u32);
void func_800D2770(s32, s32);
void func_800CE8D8(s32, f32, s32);
void flag_setValueFalse(s32);
void func_80800094_chhoopswoop(Actor*);
void func_808006A0_chhoopswoop(Actor*);
s32 func_80801A10_chhoopswoop(Actor*, s32, s32);
void func_80801D8C_chhoopswoop(Actor*);
s32 func_80801AB4_chhoopswoop(Actor*);
s32 _subaddiefade_entrypoint_0(Actor*);
s32 func_800CEAD0(s32);
void func_8010A800(Actor*, s32);
s32 timer_reachedZero_dupe(f32*);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
s32 flag_getValue(s32);
void _susubgame_entrypoint_11(s32);
s32 _susubgame_entrypoint_10(Actor*, s32, s32, s32);
void _susubgame_entrypoint_6(Actor*, void*, s32, s32, s32);
void _susubgame_entrypoint_5(Actor*, void*, s32, s32, s32);
void _chintrotext_entrypoint_2(s32);
void _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
s32 func_800D2054(s32, s32, s32);
s32 collectable_isSpawned(s32, s32);
void func_800FC6B0(s32);
s32 func_800D395C(void);
void func_800A16BC(s32);
void func_800F82D4(s32, s32);
void func_800F8300(s32, s32, f32*);
s32 _susubgame_entrypoint_2(Actor*, void*);
void _susubgame_entrypoint_4(Actor*, void*);
void _sumultiscore_entrypoint_12(void*, s32, s32);
void _subaddiemulti_entrypoint_1(s32, s32);
void _subaddiemulti_entrypoint_3(s32);
void _sumultiscore_entrypoint_3(void*);
void _sumultiscore_entrypoint_4(void*, s32, s32, s32);
s32 _gcstatusDll_entrypoint_11(void);
s32 _subaddiemulti_entrypoint_2();
void _subaddiefade_entrypoint_5();
void _gcfrontend_entrypoint_10();
s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
void ml_vec3s_copy(s16*, s16*);
void func_80108B04(Actor*, u32);
void flag_setValueTrue(s32);
s16 func_800D211C(s32);
void func_80800C9C_chhoopswoop(Actor*, s32, s32);
void func_80801DCC_chhoopswoop(Actor*);
s32 func_80800C04_chhoopswoop(Actor*, s32, s32);
Actor* func_80106790(Unk80132ED0*);
s32 func_808013F8_chhoopswoop(Actor*, s32, s32);
void func_80801494_chhoopswoop(Actor*, s32, s32);
s32 func_80801500_chhoopswoop(Actor*, s32, s32);
void func_8080153C_chhoopswoop(Actor*);
void func_80800D28_chhoopswoop(Actor*, s32);
void func_80801130_chhoopswoop(Actor*);
void func_808004BC_chhoopswoop(Actor*);
s32 func_808007A4_chhoopswoop(Actor*, s32*);
void func_80801838_chhoopswoop(Actor*);
extern s32 D_80801F98_chhoopswoop;
extern s32 D_80801FB0_chhoopswoop;
extern s32 D_80801FDC_chhoopswoop;

extern ActorData D_80801EC0_chhoopswoop;
ActorData* chhoopswoop_entrypoint_0()
{
    return &D_80801EC0_chhoopswoop;
}
extern ActorData D_80801F08_chhoopswoop;
ActorData* chhoopswoop_entrypoint_1()
{
    return &D_80801F08_chhoopswoop;
}
extern ActorData D_80801F50_chhoopswoop;
ActorData* chhoopswoop_entrypoint_2()
{
    return &D_80801F50_chhoopswoop;
}
void func_80800024_chhoopswoop(Actor* arg0)
{
    PlayerState* ps;

    ps = character_getPlayerState(character_getActiveIndex());
    func_800946C4(ps, 1);
    flag_setValueFalse(0);
    flag_setValueFalse(3);
    flag_setValueFalse(2);
    flag_setValueFalse(1);
    *(u16*)((u8*)arg0 + 0x6E) &= 0xFE00;
    func_80800094_chhoopswoop(arg0);
    _susubgame_entrypoint_11(0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800094_chhoopswoop.s")
#else
// NONMATCHING: register allocation, scheduling and one extra count spill only
void func_80800094_chhoopswoop(Actor* arg0)
{
    Prop* props[0x64];
    u8* mem;
    u8* p;
    s16* pos;
    Prop** pp;
    s32 i;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    n = _gccubesearch_entrypoint_9(0x154, props, 0x64);
    *(s32*)mem = n;
    if (n > 0) {
        p = mem;
        pos = (s16*)(mem + 0x16);
        pp = props;
        i = 0;
        do {
            ml_vec3s_copy(pos, (*pp)->position);
            *(f32*)(p + 0x1C) = 0.0f;
            *(s16*)(p + 0x14) = ((*pp)->FlagOrRotation << 1) | (*(s16*)(p + 0x14) & 1);
            *(u8*)(p + 0x15) &= 0xFE;
            i++;
            p += 0xC;
            pos += 6;
            pp++;
        } while (i < n);
    }
}
#endif

void func_800D24E8(s32, s32, s32);
void func_800F7ECC(s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_8080016C_chhoopswoop.s")
#else
// NONMATCHING: li a0,194 scheduled after lw a1 in the original; li a2,0 vs move a2,zero for the func_800F7ECC arg; jump table in .rodata
void func_8080016C_chhoopswoop(Actor* arg0)
{
    u8* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 3:
        func_800D24E8(0xC2, *(s32*)(mem + 4), 0);
        for (i = 0; i < *(s32*)mem; i++) {
            timer_reachedZero_dupe((f32*)(mem + 0x1C + i * 0xC));
        }
        if (func_800D9154((f32*)((u8*)arg0 + 0x58), rand_fBounded(0.5f, 1.0f))) {
            func_80108B04(arg0, -1);
        }
        if (func_800CEAD0(arg0->unk6C_0)) {
            *(s32*)(mem + 0xC) = func_808007A4_chhoopswoop(arg0, (s32*)(mem + 0x10));
            func_800F7ECC(character_getActiveIndex(), 3, 0);
            func_800F8300(character_getActiveIndex(), 2, NULL);
            *(f32*)(mem + 0x9F8) = 3.0f;
            func_80101FDC(arg0, 4);
        }
        break;
    case 4:
        if (!_susubgame_entrypoint_9()) {
            if (!timer_reachedZero((f32*)(mem + 0x9F8))) {
                return;
            }
        }
        _susubgame_entrypoint_5(arg0, mem + 0x4C4, 5, 1, 0);
        func_80101FDC(arg0, 5);
        _subaddiedialog_entrypoint_11(arg0->unk0, *(s32*)(mem + 0xC), *(s32*)(mem + 0x10), NULL, 0x22);
        break;
    case 1:
    case 2:
    case 5:
    case 6:
        break;
    }
}
#endif

void func_80800910_chhoopswoop(Actor*, s32, s32);
s32 _susubgame_entrypoint_3(Actor*, s32, s32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800320_chhoopswoop.s")
#else
// NONMATCHING: arg0 in stack slot instead of s0 (frame 32 vs 40); dlg constant load order; jump table in .rodata
s32 func_80800320_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    s32 dlg;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        func_80800910_chhoopswoop(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x2F:
        func_80800C9C_chhoopswoop(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x30:
        return func_80800C04_chhoopswoop(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
    case 0x3D:
        func_80800D28_chhoopswoop(arg0, arg2);
        return 1;
    case 0x32:
        if (func_800D395C()) {
            dlg = 0x1119;
        } else {
            dlg = 0x10C1;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, dlg, 0x46, arg0->position, 0x22);
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (s32)(mem + 0x4C4), arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        func_808004BC_chhoopswoop(arg0);
        return 1;
    case 0x31:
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
    default:
        return 0;
    }
}
#endif

void func_808004BC_chhoopswoop(Actor* arg0)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_800BF744(1, 0);
    func_800BF744(2, 1);
    if (func_800D395C() != 0) {
        func_800A16BC(1);
    }
    if (arg0->unk70_10 == 1) {
        if (_susubgame_entrypoint_10(arg0, 1, 0x320, 0x1AD)) {
            _chintrotext_entrypoint_2(1);
            _susubgame_entrypoint_6(arg0, mem + 0x4C4, 0, 0x20, 0);
        } else {
            _susubgame_entrypoint_5(arg0, mem + 0x4C4, 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, arg0->position, 0x22);
            func_800F82D4(character_getActiveIndex(), 2);
        }
        func_80101FDC(arg0, 2);
    } else {
        func_800F8300(character_getActiveIndex(), 2, NULL);
        _susubgame_entrypoint_5(arg0, mem + 0x4C4, 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
    }
}

void func_80800620_chhoopswoop(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (func_800CEAA8(arg0->unk6C_0)) {
        func_800CE88C(arg0->unk6C_0, 0);
    }
    if (_susubgame_entrypoint_2(arg0, mem + 0x4C4)) {
        _susubgame_entrypoint_4(arg0, mem + 0x4C4);
    }
}

void func_808006A0_chhoopswoop(Actor* arg0)
{
    u8* mem;
    s32 i;
    f32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    val = arg0->unk74_7;
    _subaddiemulti_entrypoint_2();
    for (i = 0; i < *(s32*)mem; i++) {
        *(f32*)(mem + i * 0xC + 0x1C) = 0.0f;
        mem[i * 0xC + 0x15] &= 0xFFFE;
    }
    func_80101FDC(arg0, 3);
    func_800D2770(0xC2, 0);
    func_800CE8D8(arg0->unk6C_0, val, (s32)val);
    func_800CE88C(arg0->unk6C_0, 1);
    flag_setValueFalse(0);
    func_800FDC28(0xC);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808007A4_chhoopswoop.s")
#else
// NONMATCHING: frame size, spill slots and block/branch layout of the bool temps (same calls, constants and logic; original looks unoptimised)
s32 func_808007A4_chhoopswoop(Actor* arg0, s32* arg1)
{
    s32 sp38;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 b1;
    s32 b2;
    s32 unk28;
    s32 unk18;
    s32 u;
    s32 ret;

    sp38 = *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 4);
    sp24 = collectable_isSpawned(0x15, 1);
    sp20 = func_800D395C();
    sp1C = func_800D2054(0, 0x81, sp38);
    b1 = (sp1C == 1);
    if (b1 != 0) {
        b1 = (sp24 != 0);
        if (b1 == 0) {
            b1 = (sp20 != 0);
        }
    }
    b2 = (sp38 >= 0x1E);
    if (b2 != 0) {
        b2 = (sp24 == 0);
        if (b2 != 0) {
            b2 = (sp20 == 0);
        }
    }
    unk28 = b2;
    func_800FDC28(0);
    unk18 = b2;
    u = 0x17;
    if ((unk18 != 0) || (b1 != 0)) {
        u = 0x16;
    }
    func_800FC6B0(u);
    *arg1 = 6;
    if (unk28 != 0) {
        ret = 0x10D1;
    } else if (b1 != 0) {
        ret = 0x10C3;
    } else if (func_800D395C() != 0) {
        *arg1 = 0x46;
        ret = 0xCEB;
    } else if (sp24 == 0) {
        ret = 0x10F5;
    } else if (sp1C != 0) {
        ret = 0x10F6;
    } else {
        ret = 0x10F7;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800910_chhoopswoop.s")
#else
// NONMATCHING: original keeps arg1 in a3 (both args spilled to 44/48(sp)) and its switch uses branch-likely;
// register choice, one extra a2 spill and delay-slot filling differ only
void _plcamera_entrypoint_8(s32);
void _gcfrontend_entrypoint_9(s32);
void _gcfrontend_entrypoint_10(void);
void _gcfrontend_entrypoint_11(void);
u32 _gcgoto_entrypoint_1(u32, u32);
void _glcutDll_entrypoint_6(u32, u32);
void _subaddiefade_entrypoint_3(Actor*);
s32 actor_disableCollision(Actor*);
Actor* _subaddiefind_entrypoint_2(s32, s32);

void func_80800910_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    Actor* a;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg2) {
    case 0x10C1:
    case 0x1119:
        if (arg2 > 0) {
            flag_setValueTrue(0);
            _susubgame_entrypoint_6(arg0, mem + 0x4C4, 7, 0x20, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10C2, 0x44, NULL, 0x22);
            func_80108B04(arg0, 0);
        } else {
            _plcamera_entrypoint_8(character_getActiveIndex());
            _susubgame_entrypoint_5(arg0, (s32)(mem + 0x4C4), 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
        }
        flag_setValueTrue(0x1AD);
        _gcfrontend_entrypoint_9(0x67);
        break;
    case 0x10C2:
        _plcamera_entrypoint_8(character_getActiveIndex());
        _susubgame_entrypoint_5(arg0, (s32)(mem + 0x4C4), 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
        break;
    case 0x10C3:
    case 0x10F5:
    case 0x10F6:
    case 0x10F7:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEB, 0x46, NULL, 0x22);
        break;
    case 0xCEB:
        func_800F82D4(character_getActiveIndex(), 0);
        func_80101FDC(arg0, 6);
        if (func_800D395C()) {
            func_800A16BC(0);
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else {
            if (arg2 > 0) {
                _gcgoto_entrypoint_1(0xE5, 1);
            } else {
                a = _subaddiefind_entrypoint_2(0x21A, 0);
                if (a) {
                    _subaddiefade_entrypoint_3(a);
                    actor_disableCollision(a);
                }
                _susubgame_entrypoint_4(arg0, mem + 0x4C4);
            }
        }
        break;
    case 0xCEC:
        _susubgame_entrypoint_4(arg0, mem + 0x4C4);
        func_808006A0_chhoopswoop(arg0);
        break;
    case 0x10D1:
        _susubgame_entrypoint_4(arg0, mem + 0x4C4);
        func_800F82D4(character_getActiveIndex(), 0);
        _glcutDll_entrypoint_6(0xE1, 0x21);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800C04_chhoopswoop.s")
#else
// NONMATCHING: branch-likely vs plain branch, instruction order and registers only
s32 func_80800C04_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10C1:
            return arg2 ? 0x1E : ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7);
        case 0x10C3:
        case 0x10F6:
            return func_800D211C(0x81);
        case 0x1119:
            return arg2 ? func_800D211C(0x81) : ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7);
    }
    return 0;
}
#endif

void func_80800C9C_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
        case 1:
            func_80108B04(arg0, 1);
            flag_setValueTrue(3);
            break;
        case 2:
            func_80108B04(arg0, 2);
            flag_setValueTrue(2);
            break;
        case 3:
            flag_setValueTrue(1);
            arg0->unk3C = NULL;
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80800D28_chhoopswoop.s")
#else
// NONMATCHING: frame 0x68 vs 0x70 with different spill slots, 0.1666f from .rodata instead of
// R_80801EB8_chhoopswoop, branch-likely vs plain branches and a shared loop tail; same calls/stores
f32 rand_f(void);
s32 rand_iBounded(s32, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3s_to_vec3f(f32[3], s16[3]);
Actor* func_80108474(u32, f32*, s32);
void _subaddiefade_entrypoint_2(Actor*);
s32 func_800D3948(void);
void func_80103140(Actor*, u32, u16);
s32 func_8010114C(Unk80132ED0*, ActorEventId, s32);
void func_80102424(Actor*, s32);

void func_80800D28_chhoopswoop(Actor* arg0, s32 arg1)
{
    u8* mem;
    u8* rec;
    u8* amem;
    f32 fwd[3];
    s32 flag;
    s32 randIdx;
    s32 count;
    s32 idx;
    s32 n;
    s32 found;
    s32 kind;
    s32 val;
    s32 id;
    f32 r;
    Actor* actor;

    flag = flag_getValue(0);
    mem = actor_getAdditionalMem(arg0, 0);
    randIdx = rand_iBounded(0, *(s32*)mem);
    found = 0;
    idx = -1;
    rec = mem - 0xC;
    if (flag != 0) {
        ml_vec3f_assign_value(fwd, 1400.0f, 260.0f, -1400.0f);
    } else {
        idx = randIdx;
        count = *(s32*)mem;
        for (n = 0; n < count; n++) {
            if (*(f32*)(mem + idx * 0xC + 0x1C) == 0.0f && (*(u16*)(mem + idx * 0xC + 0x14) & 1) == 0) {
                found = 1;
                break;
            }
            idx++;
            if (idx >= count) {
                idx = 0;
            }
        }
        if (found == 0) {
            return;
        }
        rec = mem + idx * 0xC;
        ml_vec3s_to_vec3f(fwd, (s16*)(rec + 0x16));
    }
    actor = func_80108474(0x356, fwd, *(s32*)(rec + 0x14) >> 17);
    amem = actor_getAdditionalMem(actor, 0);
    _subaddiefade_entrypoint_2(actor);
    r = rand_f();
    if (r < 0.1666f) {
        kind = 0;
    } else if (r < 0.5f) {
        kind = 1;
    } else {
        kind = 2;
    }
    if (arg1 != -1) {
        kind = arg1;
    }
    *(s32*)(amem + 0x40) = 2 - kind;
    switch (kind) {
    case 0:
        if (func_800D3948()) {
            id = 0x958;
        } else {
            id = 0x878;
        }
        func_80103140(actor, id & 0xFFFF, arg0->unk0->unk16);
        func_80102424(actor, 4);
        val = 0x64;
        actor->unk58 = 10.0f;
        break;
    case 1:
        if (func_800D3948()) {
            id = 0x957;
        } else {
            id = 0x877;
        }
        func_80103140(actor, id & 0xFFFF, arg0->unk0->unk16);
        func_80102424(actor, 3);
        val = 0x96;
        actor->unk58 = 10.0f;
        break;
    case 2:
        if (func_800D3948()) {
            id = 0x956;
        } else {
            id = 0x7A1;
        }
        func_80103140(actor, id & 0xFFFF, arg0->unk0->unk16);
        func_80102424(actor, 2);
        val = 0xC8;
        actor->unk58 = 10.0f;
        break;
    }
    if (flag == 0) {
        actor->position[1] = val + 80.0f;
    }
    *(s32*)((u8*)actor + 0x2C) = randIdx;
    actor->unk3C = arg0->unk0;
    *(u16*)((u8*)actor + 0x6E) = (*(u16*)((u8*)actor + 0x6E) & 0xFE00) | (*(u32*)((u8*)arg0 + 0x6C) & 0x1FF);
    if (found != 0) {
        rec[0x15] |= 1;
    }
    if (flag != 0) {
        actor->unk58 = 60.0f;
        if (arg0->unk3C != NULL) {
            func_8010114C(arg0->unk3C, 0x4F, 1);
        }
        arg0->unk3C = actor->unk0;
    }
}
#endif

void func_80801130_chhoopswoop(Actor* arg0)
{
    u8* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 5;
    func_80800094_chhoopswoop(arg0);
    _subaddiemulti_entrypoint_3(0xA);
    _sumultiscore_entrypoint_3(mem + 0x4DC);
    _sumultiscore_entrypoint_4(mem + 0x4DC, 7, 0, 1);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800946C4(character_getPlayerState(i), 1);
    }
}

void func_808011DC_chhoopswoop(Actor* arg0)
{
    u8* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _sumultiscore_entrypoint_6(mem + 0x4DC);
    switch (arg0->unk70_10) {
    case 1:
        if (func_800C954C()) {
            return;
        }
        if (flag_getValue(0x6AD) != 0) {
            return;
        }
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCEC, 7, NULL, 0x22);
        func_80101FDC(arg0, 2);
        return;
    case 3:
        for (i = 0; i < *(s32*)mem; i++) {
            timer_reachedZero_dupe((f32*)(mem + 0x1C + i * 0xC));
        }
        if (_subaddiefind_entrypoint_9(0x356) < 5) {
            if (func_800D9154((f32*)((u8*)arg0 + 0x58), rand_fBounded(0.5f, 1.0f) / _gcstatusDll_entrypoint_11())) {
                func_80108B04(arg0, -1);
            }
        }
        if (func_800CEAD0(arg0->unk6C_0)) {
            func_808015A4_chhoopswoop(arg0);
        }
        return;
    case 4:
        if (!_susubgame_entrypoint_9()) {
            if (!timer_reachedZero((f32*)(mem + 0x9F8))) {
                return;
            }
        }
        _susubgame_entrypoint_5(arg0, mem + 0x4C4, 5, 1, 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, *(s32*)(mem + 0xC), *(s32*)(mem + 0x10), NULL, 0x22);
        func_80101FDC(arg0, 5);
        break;
    }
}

void func_808013C4_chhoopswoop(Actor* arg0, s32 arg1)
{
    _sumultiscore_entrypoint_12((u8*)actor_getAdditionalMem(arg0, 0) + 0x4DC, arg1, 1);
}

s32 func_808013F8_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    s16* sz;

    sz = (s16*)&arg2;
    switch (arg1) {
    case 0x2E:
        func_80801494_chhoopswoop(arg0, sz[0], sz[1]);
        break;
    case 0x30:
        return func_80801500_chhoopswoop(arg0, sz[0], sz[1]);
    case 0x3D:
        func_80800D28_chhoopswoop(arg0, -1);
        break;
    case 0x95:
        func_8080153C_chhoopswoop(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80801494_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0xCEC:
            func_808006A0_chhoopswoop(arg0);
            break;
        case 0x10CD:
        case 0x10CE:
            _subaddiemulti_entrypoint_2();
            func_80101FDC(arg0, 6);
            _gcfrontend_entrypoint_10();
            break;
    }
}

s32 func_80801500_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x10CD) {
        return *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 8) + 1;
    }
    return 0;
}

void func_8080153C_chhoopswoop(Actor* arg0)
{
    func_800BF744(1, 0);
    func_800BF744(2, 1);
    func_800BF544(0, 0, 0);
    if (arg0->unk70_10 == 1) {
        _subaddiemulti_entrypoint_1(0, 0);
    }
}

s32 _sumultiscore_entrypoint_8(void*, s32, s32);
void _sumultiscore_entrypoint_11(void*, s32, s32, f32);
void func_800AA20C(s32, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_808015A4_chhoopswoop.s")
#else
// NONMATCHING: frame 128 vs 120 and s-register/temp numbers (same loops, calls, constants)
void func_808015A4_chhoopswoop(Actor* arg0)
{
    s32 arr[8];
    u8* mem;
    s32 max;
    s32 i;
    s32 j;
    s32 t;
    s32 type;

    mem = actor_getAdditionalMem(arg0, 0);
    max = -1;
    i = 0;
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            t = _sumultiscore_entrypoint_8(mem + 0x4DC, i, 7);
            arr[i] = t;
            if (max < t) {
                max = t;
            }
            func_800AA20C(i, arr[i]);
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
        i = 0;
    }
    if (_gcstatusDll_entrypoint_11() > 0) {
        do {
            if (max == arr[i]) {
                _sumultiscore_entrypoint_11(mem + 0x4DC, i, 7, 3.0f);
            }
            i++;
        } while (i < _gcstatusDll_entrypoint_11());
    }
    for (j = 1; j < _gcstatusDll_entrypoint_11(); j++) {
        for (i = j; i > 0 && arr[i - 1] < arr[i]; i--) {
            t = arr[i];
            arr[i] = arr[i - 1];
            arr[i - 1] = t;
        }
    }
    func_800FC6B0(0x16);
    type = 0x10CE;
    if (arr[0] != arr[1]) {
        i = 0;
        while (_sumultiscore_entrypoint_8(mem + 0x4DC, i, 7) != arr[0]) {
            i++;
        }
        *(s32*)(mem + 8) = i;
        type = 0x10CD;
    }
    _subaddiemulti_entrypoint_1(0, 0);
    *(s32*)(mem + 0xC) = type;
    *(s32*)(mem + 0x10) = 6;
    *(f32*)(mem + 0x9F8) = 3.0f;
    func_80101FDC(arg0, 4);
}
#endif

void func_808017C4_chhoopswoop(Actor* arg0)
{
    f32 s;

    if (rand_percentChance(0.5f)) {
        s = 1.0f;
    } else {
        s = -1.0f;
    }
    arg0->unk50 = rand_fBounded(50.0f, 100.0f) * s;
    func_80801D8C_chhoopswoop(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801838_chhoopswoop.s")
#else
// NONMATCHING: tail boolean block order/branch shape and a1/a2 for the fade arg (same logic; stack slots match)
void func_80801838_chhoopswoop(Actor* arg0)
{
    f32 dt;
    s32 r30;
    s32 flag;
    s32 sp28;
    s32 sp24;
    s32 x;
    s32 fa;

    dt = time_getDelta();
    flag = flag_getValue(0);
    sp28 = 0;
    sp24 = 1;
    if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
        fa = 1;
    } else {
        fa = 0;
    }
    func_8010A800(arg0, fa);
    r30 = timer_reachedZero_dupe(&arg0->unk58);
    if (!flag) {
        if (func_800CEAD0(arg0->unk6C_0)) {
            ((u8*)arg0)[0x65] |= 0x10;
        }
    }
    switch (arg0->unk70_10) {
    case 4:
        sp28 = flag_getValue(3);
        break;
    case 3:
        sp28 = flag_getValue(2);
        break;
    case 2:
        sp28 = flag_getValue(1);
        break;
    case 5:
        sp24 = 0;
        if (_subaddiefade_entrypoint_0(arg0) == 0) {
            func_80801DCC_chhoopswoop(arg0);
            actor_mark_delete(arg0);
            return;
        }
        break;
    }
    if (!flag) {
        func_80801AB4_chhoopswoop(arg0);
    }
    arg0->rotation[2] = ml_normalizeAngle_f(arg0->unk50 * dt + arg0->rotation[2]);
    if (sp24) {
        if (flag) {
            if (sp28 == 0) {
                return;
            }
            x = (r30 != 0);
        } else {
            x = (r30 != 0);
            if (!x && !arg0->unk64_20) {
                return;
            }
        }
        if (x) {
            x = (flag == 0);
        }
        func_80801A10_chhoopswoop(arg0, 0x4F, x);
    }
}
#endif

s32 func_80801A10_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x4F) {
        if (arg0->unk70_10 != 5) {
            if (arg2) {
                func_8010D930(5, arg0->unk70_0, arg0->position, &D_80801F98_chhoopswoop);
            }
            _subaddiefade_entrypoint_5(arg0);
            func_80101FDC(arg0, 5);
        }
        return 1;
    }
    return 0;
}

void func_80101870();
void func_80801A94_chhoopswoop()
{
    func_80101870();
}

void func_80801D20_chhoopswoop(Actor*, s32, s32);
typedef struct {
    /* 0x00 */ s32 dir[8];
    /* 0x20 */ s32 flag[8];
    /* 0x40 */ s32 score;
} HoopLocal;
f32 func_80103F38(Actor*, s32);
void _sumultiscore_entrypoint_7(void*, s32, s32, s32);
void _chscorepoints_entrypoint_2(s32, s32, f32*, s32);
f32 ml_vec3f_magnitude_sq(f32[3]);
f32 ml_vec3f_dot_product(f32[3], f32[3]);
void ml_vec3f_subtract(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800EF934(f32[3], f32[3], f32);
void character_getCoords(s32, f32[3]);
s32 func_800F6438(u32);
s32 func_800D3948();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801AB4_chhoopswoop.s")
#else
// NONMATCHING: extra zero f-reg (f30), saved-reg/stack slot assignment, sign branch shape; same logic
s32 func_80801AB4_chhoopswoop(Actor* arg0)
{
    u8* gmem;
    HoopLocal* mem;
    f32 radius;
    f32 diff[3];
    f32 fwd[3];
    s32 sign;
    s32 i;
    s32 pts;
    f32* pos;

    gmem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    radius = func_80103F38(arg0, 0);
    if (arg0->unk64_20) {
        return 0;
    }
    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        if (func_800F6438(i)) {
            pos = arg0->position;
            character_getCoords(i, diff);
            diff[1] += 50.0f;
            ml_vec3f_subtract(diff, pos);
            if (mem->flag[i] != 0 && ml_vec3f_magnitude_sq(diff) < radius * radius) {
                ml_vec3f_assign_value(fwd, 0.0f, 0.0f, 1.0f);
                func_800EF934(fwd, fwd, arg0->rotation[1]);
                sign = -1;
                if (ml_vec3f_dot_product(diff, fwd) >= 0.0f) {
                    sign = 1;
                }
                if (sign == -mem->dir[i]) {
                    pts = mem->score + 1;
                    if (func_800D3948()) {
                        _sumultiscore_entrypoint_7(gmem + 0x4DC, i, 7, pts);
                    } else {
                        *(s32*)(gmem + 4) += pts;
                        func_80801D20_chhoopswoop(arg0, 0x9E2, 0xA);
                    }
                    arg0->unk64_20 = 1;
                    _chscorepoints_entrypoint_2(pts, i, pos, 1);
                    return 1;
                }
            }
            mem->flag[i] = 1;
            mem->dir[i] = sign;
        }
    }
    return 0;
}
#endif

void func_80801D20_chhoopswoop(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 handle = func_800B53A4(arg2);

    func_800BABB8(handle, arg0->position, arg0->position, 1.0f, &D_80801FB0_chhoopswoop);
    func_800BA3FC(handle, arg1);
    func_800BA22C(handle, arg2);
}

void func_80801D8C_chhoopswoop(Actor* arg0)
{
    func_8010D930(4, arg0->unk70_0, arg0->position, &D_80801FDC_chhoopswoop);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/hoopswoop/func_80801DCC_chhoopswoop.s")
#else
// NONMATCHING: only operand order of one addu (addu v1,v0,t8 vs addu v1,t8,v0)
void func_80801DCC_chhoopswoop(Actor* arg0)
{
    Actor* other;
    u8* mem;

    other = func_80106790(arg0->unk3C);
    if (arg0->actorData[5] != -1) {
        mem = actor_getAdditionalMem(other, 0);
        mem[arg0->actorData[5] * 0xC + 0x15] &= 0xFFFE;
        *(f32*)(mem + arg0->actorData[5] * 0xC + 0x1C) = 5.0f;
    }
}
#endif
