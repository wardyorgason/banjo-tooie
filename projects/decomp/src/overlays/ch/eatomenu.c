#include "common.h"
#include "core2/1ED8C80.h"
#include "gc/newoption.h"
#include "ca/pod.h"

void func_80101870(Actor*, void*);

s32 ml_min_i(s32, s32);
s32 func_80800800_chcheatomenu(void);
void func_8080058C_chcheatomenu(Actor*);
void func_80800668_chcheatomenu(Actor*);
void func_80800720_chcheatomenu(Actor*);
void func_808007B8_chcheatomenu(Actor*);
void func_80101FDC(Actor*, u32);
void func_80090708(s32);
s32 _subaddiedialog_entrypoint_2(f32*, u32, u32, u32);
void func_80800428_chcheatomenu(Actor*, OptionState*);
void func_80800194_chcheatomenu(Actor*, void*, s32, s32);
s32 func_800D3DD0(s32);
s32 func_800D3E14(s32);
u16 func_800D3FC0(s32);
s32 cheat_isActive(u32);
void _gcnewoption_entrypoint_22(OptionState*, s32);
void func_8080052C_chcheatomenu(Actor*, void*, s32, s32);

extern ActorData D_8080089C_chcheatomenu;
ActorData* chcheatomenu_entrypoint_0()
{
    return &D_8080089C_chcheatomenu;
}
void func_8080000C_chcheatomenu(s32 arg0) 
{
}
void func_80800014_chcheatomenu(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 1:
        func_8080058C_chcheatomenu(arg0);
        break;
    case 3:
        func_80800668_chcheatomenu(arg0);
        func_80800720_chcheatomenu(arg0);
        break;
    case 4:
        _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0U));
        break;
    case 5:
        _gcnewoption_entrypoint_6((OptionState*)arg0, 0U);
        func_808007B8_chcheatomenu(arg0);
        func_80090708(0);
        func_80101FDC(arg0, 1);
        break;
    }
}

void func_80101FDC(Actor*, u32);
void func_808007B8_chcheatomenu(Actor *);
void func_8080052C_chcheatomenu(Actor *, void *, s32, s32);

s32 func_808000D4_chcheatomenu(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x2E:
        func_80101FDC(arg0, 1);
        func_808007B8_chcheatomenu(arg0);
        break;
    case 0x20:
        func_8080052C_chcheatomenu(arg0, func_80101080(), ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800150_chcheatomenu(Actor *arg0, void *arg1) {
    if (arg0->unk70_10 == 4) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

extern s16 D_808008E4_chcheatomenu[3];
extern s16 D_808008EC_chcheatomenu[3];
extern s16 D_808008F4_chcheatomenu[3];
void func_800D3F58(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800194_chcheatomenu.s")
#else
// NONMATCHING: frame 8 bytes smaller and the loop counters swap s0/s1 (ours: i in s0, n in s1);
// the guard compiles as bnez+bnez+b instead of bnez+beqzl, putting n++ in the branch delay slot;
// and IDO folds (i-1)*3+4 into i*3+1 (same value) so the addiu after subu is 1/2 not 4/5
void func_80800194_chcheatomenu(Actor *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 n;

    i = 1;
    n = 0;
    while (i != 0xD) {
        if (func_800D3E14(i) == 0 && func_800D3DD0(i) == 0) {
            i++;
        } else {
            if (n == arg2) {
                break;
            }
            n++;
            i++;
        }
    }
    if (_gcnewoption_entrypoint_17(arg1, arg2) != 0) {
        s16 sp[3] = D_808008E4_chcheatomenu;
        _gcnewoption_entrypoint_13(arg1, arg2, (u32 *)sp);
        _gcnewoption_entrypoint_12(arg1, arg2, (s16)((i - 1) * 3 + 4));
        func_800D3F58(i, 1);
    } else if (_gcnewoption_entrypoint_18(arg1, arg2) != 0) {
        s16 sp[3] = D_808008EC_chcheatomenu;
        _gcnewoption_entrypoint_13(arg1, arg2, (u32 *)sp);
        _gcnewoption_entrypoint_12(arg1, arg2, (s16)((i - 1) * 3 + 5));
        func_800D3F58(i, 0);
    } else if (_gcnewoption_entrypoint_19(arg1, arg2) != 0) {
        s16 sp[3] = D_808008F4_chcheatomenu;
        _gcnewoption_entrypoint_13(arg1, arg2, (u32 *)sp);
        _gcnewoption_entrypoint_12(arg1, arg2, (s16)(i * 3 + 3));
    }
    if (arg3 != 0) {
        func_800D3FD4(1);
    }
}
#endif

void func_80800364_chcheatomenu(Actor *arg0, OptionState *arg1) {
    s32 var_s2;
    s32 i;

    var_s2 = ml_min_i(5, func_80800800_chcheatomenu());
    _gcnewoption_entrypoint_14(arg1, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_40(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_32(arg1, 0x37);
    for (i = 0; i < var_s2; i++) {
        _gcnewoption_entrypoint_31(arg1, i, 0x37);
    }
}

void func_80800428_chcheatomenu(Actor *arg0, OptionState *arg1) {
    s32 var_s0;
    s32 i;

    var_s0 = 0;
    for (i = 1; i < 0xD; i++) {
        _gcnewoption_entrypoint_31(arg1, var_s0, func_800D3FC0(i));
        if (func_800D3E14(i) != 0) {
            if (cheat_isActive(i) != 0) {
                _gcnewoption_entrypoint_21(arg1, var_s0);
            } else {
                _gcnewoption_entrypoint_22(arg1, var_s0);
            }
            func_80800194_chcheatomenu(arg0, arg1, var_s0, 0);
            var_s0++;
        } else if (func_800D3DD0(i) != 0) {
            _gcnewoption_entrypoint_23(arg1, var_s0);
            func_80800194_chcheatomenu(arg0, arg1, var_s0, 0);
            var_s0++;
        }
    }
}

void func_8080052C_chcheatomenu(Actor *arg0, void *arg1, s32 arg2, s32 arg3) {
    switch (arg3) {
        case 1:
            func_80800194_chcheatomenu(arg0, arg1, arg2, 1);
            break;
        case 0:
            func_80800428_chcheatomenu(arg0, (OptionState*)arg1);
            break;
        case 2:
            func_80101FDC(arg0, 5);
            break;
    }
}

void func_8080058C_chcheatomenu(Actor *arg0) {
    s32 ret;

    if (activePlayer_includedInTransformMask(0xFFFEFFFF) == 0) {
        return;
    }
    if (flag_getValue(0xD3) == 0) {
        ret = _subaddiedialog_entrypoint_2(arg0->position, 0xC8, 0x32, 0);
    } else {
        ret = _subaddiedialog_entrypoint_5(arg0->position, 0xC8, 0x32, 0);
    }
    if (ret == 0) {
        return;
    }
    flag_setValueTrue(0xD3);
    if (func_80800800_chcheatomenu() == 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1149, 0xF, arg0->position, 0x37);
        func_80101FDC(arg0, 2);
        func_80800720_chcheatomenu(arg0);
    } else {
        func_80101FDC(arg0, 3);
    }
}

void _gcnewoption_entrypoint_15(void);
void func_80101FDC(Actor*, u32);
void func_80090708(s32);

void func_80800668_chcheatomenu(Actor *arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    OptionState *temp_s0;

    sp2C = func_80800800_chcheatomenu();
    _gcnewoption_entrypoint_4(arg0, 0, &_gcnewoption_entrypoint_15, (u32)&_gcnewoption_entrypoint_35, 0x1848);
    temp_s0 = actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(temp_s0, ml_min_i(5, sp2C));
    _gcnewoption_entrypoint_9(temp_s0, (u32)sp2C);
    _gcnewoption_entrypoint_10(temp_s0, 1);
    func_80800364_chcheatomenu(arg0, temp_s0);
    _gcnewoption_entrypoint_11(temp_s0);
    func_80101FDC(arg0, 4);
    func_80090708(2);
}

extern f32 D_80800880_chcheatomenu[];
extern f32 D_80800890_chcheatomenu[];
void _gcdialogcamera_entrypoint_8(void);

void func_80800720_chcheatomenu(Actor *arg0) {
    if (!arg0->unk6C_0) {
        _capod_entrypoint_2(arg0->unk0, 0x19, 0);
        _capod_entrypoint_8(1);
        _capod_entrypoint_9(0, D_80800880_chcheatomenu);
        _capod_entrypoint_10(0, D_80800890_chcheatomenu);
        _capod_entrypoint_11(0, arg0->rotation);
        _gcdialogcamera_entrypoint_8();
        _capod_entrypoint_7(3, 0);
        arg0->unk6C_0 = 1;
    }
}

void func_808007B8_chcheatomenu(Actor *arg0) {
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eatomenu/func_80800800_chcheatomenu.s")
#else
// NONMATCHING: branch-likely (bnezl) vs plain branch on func_800D3DD0's result
s32 func_80800800_chcheatomenu(void) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    for (var_s0 = 1; var_s0 < 0xD; var_s0++) {
        if (func_800D3DD0(var_s0) != 0) {
            var_s1++;
        } else if (func_800D3E14(var_s0) != 0) {
            var_s1++;
        }
    }
    return var_s1;
}
#endif
