#include "common.h"

s32 _gcnewoption_entrypoint_32();
s32 func_800903D0(f32 *);
s32 func_8080015C_chsilo(Actor *, s32);
void *actor_getAdditionalMem(Actor *, u32);
s32 func_800EB854();
void func_801018A4(Actor *, void *);
void _gcnewoption_entrypoint_1(void *, void *);

typedef struct {
    /* 0x0 */ u32 unk0;
    /* 0x4 */ u16 unk4;
    /* 0x6 */ s16 unk6;
} SiloEntry;

extern SiloEntry D_808012EC_chsilo[];
void rom_read_word(u32, void *);
void _gcnewoption_entrypoint_12(void *, s32, s16);
void _gcnewoption_entrypoint_31(void *, s32, s16);
void func_808002E8_chsilo(Actor *, s32);
s32 func_80800000_chsilo(s32);
void func_80800238_chsilo(Actor *, void *);
void func_8080087C_chsilo(Actor *);
void func_80800A40_chsilo(Actor *);
s32 func_80801080_chsilo(Actor *, s32, s32);
Prop *_gccubesearch_entrypoint_1(s32, f32 *);
void _gspropctrl_entrypoint_11(Prop *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
u32 func_8010A828(Actor *, u32);
s32 func_800DA9E4(s32, s32);
s32 func_8010CB0C(f32 *, s32, s32, s32);
s32 func_808004C0_chsilo(Actor *, s32);
extern s32 D_808012C0_chsilo[];
u32 _gcnewoption_entrypoint_35();
void _plcamera_entrypoint_3(s32, s32);
void _gcnewoption_entrypoint_4(Actor *, u32, void *, u32, s32);
void _gcnewoption_entrypoint_8(void *, u32);
void _gcnewoption_entrypoint_9(void *, u32);
void _gcnewoption_entrypoint_10(void *, u8);
void _gcnewoption_entrypoint_14(void *, u32, u32, u32, f32);
void _gcnewoption_entrypoint_40(void *, s32, s32, s32, f32, f32);
void _gcnewoption_entrypoint_42(void *, f32);
void _gcnewoption_entrypoint_11(void *);
void func_800907C0(f32 *);
extern s32 D_808012E0_chsilo[];
extern u32 D_808012D0_chsilo[];
s32 func_8008FB58(f32 *, f32, f32);
s32 func_80101DDC(Actor *);
s32 func_80101E14(Actor *, f32);
s32 func_8008FA2C(s32, s32);
void func_800A7AD4(s32, s32);
u32 _gcgoto_entrypoint_1(u32, u32);
void func_800904C8(s32);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
void _gcnewoption_entrypoint_0(void *);
typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s32 unk4;
} SiloEntryB;
extern SiloEntryB D_808012E8_chsilo[];
s32 activePlayer_includedInTransformMask(s32);
s32 func_8010CAC0(f32 *, u32);
f32 time_getDelta(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800000_chsilo.s")
#else
// NONMATCHING: temp_a2 kept in $s0 not $a3; s0 save/restore, all stack slots +4
s32 func_80800000_chsilo(s32 arg0)
{
    u32 sp2C;
    u32 temp_a2;
    u32 temp_t6;

    arg0 = D_808012EC_chsilo[arg0].unk0;
    temp_a2 = (arg0 & 0xFFFF) + 0xB0000000;
    temp_t6 = (arg0 & 0xFFFF0000) >> 0x10;
    if (temp_a2 & 2)
    {
        temp_a2 = (temp_a2 >> 2) << 2;
        rom_read_word(temp_a2, &sp2C);
        arg0 = (sp2C & 0xFFFF0000) >> 0x10;
    }
    else
    {
        rom_read_word(temp_a2, &sp2C);
        arg0 = sp2C & 0xFFFF;
    }

    if (temp_t6 != 0)
    {
        temp_t6 += 0xB0000000;
        if (temp_t6 & 2)
        {
            temp_t6 = (temp_t6 >> 2) << 2;
            rom_read_word(temp_t6, &sp2C);
            arg0 += (sp2C & 0xFFFF0000) >> 0x10;
        }
        else
        {
            rom_read_word(temp_t6, &sp2C);
            arg0 += sp2C & 0xFFFF;
        }
    }
    return arg0 + 0xA0;
}
#endif

void func_80800104_chsilo(Actor *arg0, s32 arg1, s32 arg2) {
    if (!arg0->unk74_30) {
        arg2 |= 6;
        _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x6F);
        arg0->unk74_30 = 1;
    }
}

s32 func_8080015C_chsilo(Actor *arg0, s32 arg1) {
    if (arg1 == arg0->unk6C_0) {
        return FALSE;
    }
    if (!flag_getValue(arg1 + 0x32C)) {
        return FALSE;
    }
    return TRUE;
}

s32 func_808001A8_chsilo(Actor *arg0) {
    s32 count;
    s32 i;

    count = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i) != 0) {
            count++;
        }
    }
    return count;
}

void func_80800210_chsilo(s32 arg0, void *arg1) {
    _gcnewoption_entrypoint_32(arg1, 0x6F);
}

void func_80800238_chsilo(Actor *arg0, void *arg1) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i)) {
            _gcnewoption_entrypoint_12(arg1, count, (s16)(i + 9));
            _gcnewoption_entrypoint_31(arg1, count, D_808012EC_chsilo[i - 1].unk6);
            count++;
        }
    }
}

void func_808002E8_chsilo(Actor *arg0, s32 arg1) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 1; i < 8; i++) {
        if (func_8080015C_chsilo(arg0, i)) {
            if (count == arg1) {
                arg0->unk58 = i;
                return;
            }
            count++;
        }
    }
}

void func_80800378_chsilo(Actor *arg0) {
    func_800903D0((f32 *)((u8 *)arg0 + 0x18));
}

void func_80800398_chsilo(Actor *arg0, s32 arg1) {
    if (arg1) {
        if (!arg0->unk74_29) {
            func_800F4CEC(character_getActiveIndex(), 0x33);
            arg0->unk74_29 = 1;
        }
    } else {
        if (arg0->unk74_29) {
            func_800F4CC0(character_getActiveIndex());
            arg0->unk74_29 = 0;
        }
    }
}

s32 func_80800420_chsilo(Actor *arg0, s32 arg1) {
    if (arg1) {
        if (!arg0->unk64_19) {
            if (func_800F7B9C(character_getActiveIndex(), 0x8B) != 2) {
                return FALSE;
            }
            arg0->unk64_19 = 1;
        }
    } else {
        if (arg0->unk64_19) {
            func_800F7B9C(character_getActiveIndex(), 0x90);
            arg0->unk64_19 = 0;
        }
    }
    return TRUE;
}

s32 func_808004C0_chsilo(Actor *arg0, s32 arg1) {
    s32 idx;
    s32 v;
    void *p;

    switch (arg0->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
        case 2:
            flag_setValueTrue(arg0->unk6C_0 + 0x32C);
            arg0->unk64_20 = 1;
            *(f32 *)((u8 *)arg0 + 0x24) = 5.0f;
            break;
        case 6:
            *(f32 *)((u8 *)arg0 + 0x24) = 0.5f;
            break;
        case 5:
            _gcnewoption_entrypoint_6(arg0, 0);
            func_80090708(0);
            func_8010A828(arg0, 2);
            break;
        case 8:
            func_80800420_chsilo(arg0, 0);
            break;
        case 11:
            _plcamera_entrypoint_3(character_getActiveIndex(), 1);
            break;
        case 3:
        case 4:
        case 7:
        case 9:
        case 10:
        default:
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;
        case 6:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;
        case 4:
            idx = character_getActiveIndex();
            func_800F82D4(idx, 1);
            _plcamera_entrypoint_3(idx, 0);
            func_80800398_chsilo(arg0, 1);
            activePlayer_getCoords((f32 *)((u8 *)arg0 + 0x28));
            break;
        case 5:
            v = func_808001A8_chsilo(arg0);
            _gcnewoption_entrypoint_4(arg0, 0, (void *)_gcnewoption_entrypoint_35, 0, 0x184F);
            p = actor_getAdditionalMem(arg0, 0);
            _gcnewoption_entrypoint_8(p, (v >= 6) ? 5 : v);
            _gcnewoption_entrypoint_9(p, v);
            _gcnewoption_entrypoint_10(p, 0);
            func_80800210_chsilo((s32)arg0, p);
            _gcnewoption_entrypoint_14(p, 0, 1, 3, 4.0f);
            _gcnewoption_entrypoint_40(p, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_entrypoint_42(p, 0.1f);
            _gcnewoption_entrypoint_11(p);
            func_8010A828(arg0, 0xA);
            break;
        case 10:
            func_80090708(2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;
        case 8:
            func_800C964C(0x10);
            func_80800420_chsilo(arg0, 1);
            func_80800398_chsilo(arg0, 1);
            ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x28), arg0->position);
            *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)arg0 + 0x2C) - 150.0f;
            func_800907C0((f32 *)((u8 *)arg0 + 0x28));
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012C0_chsilo);
            break;
        case 11:
            func_80800398_chsilo(arg0, 1);
            func_80800420_chsilo(arg0, 1);
            ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x28), arg0->position);
            *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)arg0 + 0x2C) - 150.0f;
            func_800907C0((f32 *)((u8 *)arg0 + 0x28));
            break;
        case 9:
            func_80800398_chsilo(arg0, 0);
            *(f32 *)((u8 *)arg0 + 0x2C) = arg0->position[1] - 25.0f;
            func_800907C0((f32 *)((u8 *)arg0 + 0x28));
            func_80800378_chsilo(arg0);
            break;
        case 3:
        case 7:
        default:
            break;
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_8080087C_chsilo.s")
#else
// NONMATCHING: two spilled pointers 4 bytes low (36/32 sp vs 40/36), register choices differ
void func_8080087C_chsilo(Actor *arg0) {
    Prop *prop;
    s32 val;

    prop = _gccubesearch_entrypoint_1(0x309, arg0->position);
    val = ((u32)*(u16 *)((u8 *)arg0 + 0x76) >> 7) - 0x32;
    *(u16 *)((u8 *)arg0 + 0x6E) = (*(u16 *)((u8 *)arg0 + 0x6E) & 0xFE00) | (val & 0x1FF);
    arg0->scale = 1.0f;
    if (prop == NULL) {
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), arg0->position);
        ml_translateAngleDist((f32 *)((u8 *)arg0 + 0x18), arg0->rotation[1] - 90.0f, 200.0f);
    } else {
        _gspropctrl_entrypoint_11(prop, (f32 *)((u8 *)arg0 + 0x18));
    }
    func_8010A828(arg0, 2);
    if (flag_getValue(arg0->unk6C_0 + 0x32C)) {
        arg0->unk64_20 = 1;
        if (func_800DA9E4(0x6BF, 0) != 0 && func_8010CB0C(arg0->position, (s32)(arg0->scale * 55.0f), (s32)(arg0->scale * 500.0f), (s32)(arg0->scale * -50.0f)) != 0) {
            func_808004C0_chsilo(arg0, 8);
        } else {
            func_808004C0_chsilo(arg0, 1);
        }
    } else {
        func_808004C0_chsilo(arg0, 1);
    }
}
#endif

void func_808009E8_chsilo(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 0) != NULL) {
        _gcnewoption_entrypoint_6(arg0, 0);
    }
    switch (arg0->unk70_10) {
        case 10:
            func_80800398_chsilo(arg0, 0);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800A40_chsilo.s")
#else
// NONMATCHING: arg0 kept in $s0 (frame 40) instead of spilled $a3 (frame 32); arg-setup scheduling
void func_80800A40_chsilo(Actor *arg0) {
    s32 flag;

    flag = activePlayer_includedInTransformMask(1);
    if (func_8010CAC0(arg0->position, 0x1F4) && flag && *(f32 *)((u8 *)arg0 + 0x24) <= 0.0f) {
        if (arg0->unk70_10 != 2 && arg0->unk70_10 != 3 && arg0->unk70_10 != 7) {
            if (func_800DA9E4(0x334, 1) == 0) {
                func_80800104_chsilo(arg0, 0xDA6, 8);
            }
            if (arg0->unk6C_0 != 0) {
                func_808004C0_chsilo(arg0, 2);
            }
        }
    } else if (*(f32 *)((u8 *)arg0 + 0x24) > 0.0f && flag) {
        *(f32 *)((u8 *)arg0 + 0x24) -= time_getDelta();
    } else if (arg0->unk70_10 != 1 && arg0->unk70_10 != 6) {
        func_808004C0_chsilo(arg0, 6);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80800B80_chsilo.s")
#else
// NONMATCHING: operand order of two commutative add.s; jump table / float const labels (.rodata)
void func_80800B80_chsilo(Actor *arg0) {
    f32 dt;

    dt = time_getDelta();
    if (arg0->unk6C_0 != 0) {
        switch (arg0->unk70_10) {
            case 1:
                func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
                func_80800A40_chsilo(arg0);
                break;
            case 2:
                func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
                if (func_80101DDC(arg0)) {
                    func_808004C0_chsilo(arg0, 3);
                }
                break;
            case 3:
                if (func_8010CB0C(arg0->position, (s32)(arg0->scale * 55.0f), (s32)(arg0->scale * 45.0f), (s32)(arg0->scale * -50.0f)) && func_8008FA2C(1, 0)) {
                    if (func_808001A8_chsilo(arg0) > 0) {
                        if (func_80800420_chsilo(arg0, 1)) {
                            func_808004C0_chsilo(arg0, 4);
                        }
                    } else {
                        func_80800104_chsilo(arg0, 0xDA8, 0);
                        func_80800378_chsilo(arg0);
                        func_808004C0_chsilo(arg0, 7);
                    }
                } else {
                    func_80800A40_chsilo(arg0);
                }
                break;
            case 4:
                *(f32 *)((u8 *)arg0 + 0x28) = *(f32 *)((u8 *)arg0 + 0x28) + (arg0->position[0] - *(f32 *)((u8 *)arg0 + 0x28)) * 0.2f;
                *(f32 *)((u8 *)arg0 + 0x30) = *(f32 *)((u8 *)arg0 + 0x30) + (arg0->position[2] - *(f32 *)((u8 *)arg0 + 0x30)) * 0.2f;
                if (*(f32 *)((u8 *)arg0 + 0x2C) < arg0->position[1] - 150.0f) {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E0_chsilo);
                    func_808004C0_chsilo(arg0, 5);
                } else {
                    *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)arg0 + 0x2C) - 300.0f * dt;
                    func_800907C0((f32 *)((u8 *)arg0 + 0x28));
                    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808012D0_chsilo);
                }
                break;
            case 5:
                _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0));
                break;
            case 11:
                if (arg0->position[1] < *(f32 *)((u8 *)arg0 + 0x2C)) {
                    func_80800398_chsilo(arg0, 0);
                    func_80800420_chsilo(arg0, 0);
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E0_chsilo);
                    func_80800378_chsilo(arg0);
                    func_808004C0_chsilo(arg0, 7);
                } else {
                    *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)arg0 + 0x2C) + 300.0f * dt;
                    func_800907C0((f32 *)((u8 *)arg0 + 0x28));
                    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808012D0_chsilo);
                }
                break;
            case 10:
                if (func_80101DDC(arg0)) {
                    flag_setValueTrue(0x6BF);
                    func_800A7AD4(1, 0x11);
                    _gcgoto_entrypoint_1(func_80800000_chsilo((s32)arg0->unk58 - 1), D_808012E8_chsilo[(s32)arg0->unk58].unk0);
                }
                break;
            case 6:
                func_8008FB58(arg0->position, arg0->scale * 30.0f, arg0->scale * 60.0f);
                func_80800A40_chsilo(arg0);
                if (func_80101DDC(arg0)) {
                    func_808004C0_chsilo(arg0, 1);
                }
                break;
            case 8:
                if (func_80101E14(arg0, 0.4f)) {
                    func_808004C0_chsilo(arg0, 9);
                }
                break;
            case 9:
                if (!func_8010CAC0(arg0->position, (s32)(arg0->scale * 150.0f))) {
                    func_808004C0_chsilo(arg0, 3);
                }
                break;
            case 7:
                if (!func_8010CB0C(arg0->position, (s32)(arg0->scale * 55.0f), (s32)(arg0->scale * 500.0f), (s32)(arg0->scale * -50.0f))) {
                    func_808004C0_chsilo(arg0, 3);
                }
                break;
            default:
                break;
        }
        if (activePlayer_includedInTransformMask(0x10000)) {
            if (func_8010CAC0(arg0->position, (s32)(arg0->scale * 60.0f))) {
                func_800904C8(0x1F);
            }
        }
    }
}
#endif

void func_801015D0(Actor *);
void func_800DF744(s32, s32);
s32 func_80101080(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/silo/func_80801080_chsilo.s")
#else
// NONMATCHING: branch tested the opposite way in the arg2 dispatch (beq vs bne, same bodies), beqz vs beqzl,
// return 0 vs default tail scheduling, missing unreachable tail after the 0x2E store; register allocation only
s32 func_80801080_chsilo(Actor *arg0, s32 arg1, s32 arg2) {
    s32 v;
    s32 sel;

    switch (arg1) {
        case 0x40:
            if (arg0->unk6C_0 != 0) {
                func_808004C0_chsilo(arg0, 2);
            }
            return 1;
        case 0x1F:
            func_801015D0(arg0);
            if (arg0->unk64_20) {
                func_800DF744(3, 2);
            } else {
                func_800DF744(3, 1);
            }
            return 1;
        case 0x95:
            func_8080087C_chsilo(arg0);
            return 1;
        case 0x20:
            v = func_80101080(arg0);
            sel = ((s16 *)&arg2)[1];
            switch (sel) {
                case 0:
                    func_80800238_chsilo(arg0, (void *)v);
                    break;
                case 2:
                    func_808004C0_chsilo(arg0, 0xB);
                    break;
                case 3:
                    func_808002E8_chsilo(arg0, ((s16 *)&arg2)[0]);
                    func_808004C0_chsilo(arg0, 0xA);
                    break;
            }
            return 1;
        case 0x2E:
            *(u8 *)((u8 *)arg0 + 0x74) &= 0xBF;
            return 1;
        default:
            return 0;
    }
}
#endif

void func_808011C8_chsilo(Actor *arg0, void *arg1) {
    void *p;

    if (func_800EB854() == 3) {
        p = actor_getAdditionalMem(arg0, 0);
        if (p != NULL) {
            _gcnewoption_entrypoint_1(p, arg1);
        }
    } else {
        func_801018A4(arg0, arg1);
    }
}

extern ActorData D_80801384_chsilo;
ActorData* chsilo_entrypoint_0()
{
    return &D_80801384_chsilo;
}
