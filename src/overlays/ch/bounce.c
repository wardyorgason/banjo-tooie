#include "common.h"

typedef struct {
    u8 pad[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
} chbounce_local;

extern chbounce_local D_8012716C;

extern void* actor_getAdditionalMem(Actor*, u32);
extern void ml_vec3f_copy(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_0.s")
#else
// NONMATCHING: original folds +0x1C into the addiu (base = D_8012716C+0x1C, stores at 0/4/8) and
// materialises 0.0f twice; ours keeps the base at D_8012716C (addiu 0, stores at 0x1C/0x20/0x24) and CSEs 0.0f
void chbounce_entrypoint_0(void) {
    D_8012716C.unk1C = 0.0f;
    D_8012716C.unk20 = 1.0f;
    D_8012716C.unk24 = 0.0f;
}
#endif

void chbounce_entrypoint_1(void) {
}

void chbounce_entrypoint_2(f32 arg0) {
    D_8012716C.unk1C = arg0;
}

void chbounce_entrypoint_3(f32 arg0) {
    D_8012716C.unk24 = arg0;
}

extern void ml_vec3i_to_vec3f(f32 dst[3], s32 src[3]);
extern void chbounce_entrypoint_6(s32, f32*);

void chbounce_entrypoint_4(s32 arg0, s32* arg1) {
    f32 sp1C[3];

    ml_vec3i_to_vec3f(sp1C, arg1);
    chbounce_entrypoint_6(arg0, sp1C);
}

extern f32 rand_f(void);
extern u32 _gclevel_entrypoint_3(u32);
extern s32 cheat_isActive(u32);
extern s32 func_800EA068(s32);
extern s32 func_800DA9E4(s32, s32);

s32 func_80800078_chbounce(void) {
    f32 f;
    u32 a;
    u32 b;

    f = rand_f();
    a = _gclevel_entrypoint_3(0x10);
    b = _gclevel_entrypoint_3(0x12);
    if (cheat_isActive(9)) {
        return 0x229;
    }
    if (func_800EA068(0x8000)) {
        return 0x229;
    }
    if (a == 0 && b == 0) {
        return 0x229;
    }
    if (a != 0) {
        if (func_800DA9E4(0x31, 1) == 0) {
            return 0x197;
        }
        if (f < 0.04998779297f) {
            return 0x197;
        }
    }
    if (b != 0) {
        if (func_800DA9E4(0x30, 1) == 0) {
            return 0x196;
        }
        if (f < 0.04998779297f) {
            return 0x196;
        }
    }
    return 0x229;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_80800190_chbounce.s")
#else
// NONMATCHING: registers/stack slots differ, operand order of the commutative add.s,
// the -1.0f load comes from .rodata instead of the D_808014A8 reloc, and one load-delay nop
typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s32 unk1C;
    f32 unk20;
} chbounce_def;

typedef struct {
    u8 pad0[4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 pad27;
    s16 unk28;
    s16 unk2A;
    f32 unk2C;
    u8 pad30[2];
    u16 unk32;
} chbounce_mem2;

extern chbounce_def D_80800FE0_chbounce[];
extern f32 D_808014A8_chbounce;
extern Actor* func_80106790(Unk80132ED0*);
extern Actor* func_80108474(u32, f32*, s32);
extern void* func_80105494(Actor*);
extern void func_80100074(Actor*, s32, s32);
extern f32 rand_fBounded(f32, f32);
extern void ml_vec3f_getVecFromYaw(f32*, f32, f32);
extern void ml_vec3f_assign_value(f32*, f32, f32, f32);
extern void func_800EF934(f32*, f32*, f32);

Actor* func_80800190_chbounce(s32 arg0, f32* arg1, s32 arg2) {
    chbounce_def* def;
    chbounce_mem2* mem;
    Actor* actor;
    f32* v;
    f32 f;
    f32 x;
    f32 y;
    s32 i;
    u32 sel;
    u8 mask;
    void* p;

    def = &D_80800FE0_chbounce[arg0];
    sel = (arg2 != 0) ? *(u32*)arg2 : 0;
    actor = 0;
    mask = arg0 & 0x7F;
    i = 0;
    if (def->unk4 > 0) {
        do {
            D_8012716C.unk1C += 360.0f / (f32)def->unk4;
            while (D_8012716C.unk1C >= 360.0f) {
                D_8012716C.unk1C -= 360.0f;
            }
            if (i == 0 && sel != 0) {
                actor = func_80106790((Unk80132ED0*)sel);
            } else if (def->unk2 == 0x229) {
                actor = func_80108474(func_80800078_chbounce(), arg1, 0);
            } else {
                actor = func_80108474(def->unk2, arg1, 0);
            }
            if (actor != 0) {
                func_80100074(actor, 2, 0x34);
                mem = (chbounce_mem2*)actor_getAdditionalMem(actor, 2);
                v = actor->position;
                *(u8*)((u8*)actor + 0x7B) |= 8;
                mem->unk24 = (u8)(mask | (mem->unk24 & 0xFF80));
                mem->unk26 = (u8)((mem->unk26 & 0xFF1F) | 0x20);
                mem->unk25 = (u8)((mem->unk25 & 0xFF80) | 1);
                mem->unk28 = def->unk6;
                mem->unk2C = def->unk8;
                mem->unk2A = def->unkC;
                ml_vec3f_copy((f32*)mem, v);
                ml_vec3f_copy(v, (f32*)mem);
                v = (f32*)((u8*)mem + 0xC);
                if (D_8012716C.unk20 != 1.0f) {
                    f = rand_fBounded(0.0f, (f32)def->unk14);
                    ml_vec3f_assign_value(v, (f32)def->unkE * D_8012716C.unk20, f + (f32)def->unk12,
                        (f32)def->unk16 * D_8012716C.unk20);
                    D_8012716C.unk20 = 1.0f;
                } else {
                    x = rand_fBounded(0.0f, (f32)def->unk10);
                    y = rand_fBounded(0.0f, (f32)def->unk14);
                    f = rand_fBounded(0.0f, (f32)def->unk18);
                    ml_vec3f_assign_value(v, x + (f32)def->unkE, y + (f32)def->unk12, f + (f32)def->unk16);
                }
                if (def->unk0 & 0x400) {
                    f = rand_fBounded(0.0f, (f32)def->unk10);
                    ml_vec3f_getVecFromYaw(v, D_8012716C.unk24, f + (f32)def->unkE);
                    f = rand_fBounded(0.0f, (f32)def->unk14);
                    mem->unk10 = f + (f32)def->unk12;
                } else {
                    f = D_808014A8_chbounce * -1.0f;
                    mem->unk1C = f;
                    D_808014A8_chbounce = f;
                    if (def->unk0 & 0x20) {
                        f = def->unk20;
                    } else {
                        f = rand_fBounded(0.0f, 360.0f);
                    }
                    mem->unk18 = f;
                    *(f32*)((u8*)actor + 0x48) = f;
                    func_800EF934(v, v, f + D_8012716C.unk1C);
                }
                mem->unk20 = 0.0f;
                mem->unk24 = (u8)(mem->unk24 & 0xFF7F);
                mem->unk25 = (u8)(mem->unk25 | 0x80);
                mem->unk32 = def->unk0;
                if (def->unk0 & 0x200) {
                    p = func_80105494(actor);
                    if (p != 0) {
                        *(f32*)((u8*)p + 0x1C) = mem->unk4;
                    }
                }
            }
            i++;
        } while (i < def->unk4);
    }
    return actor;
}
#endif

extern Actor* func_80800190_chbounce(s32, f32*, s32);
extern f32 D_80801000_chbounce[][9];

void chbounce_entrypoint_5(s32 arg0, s32 arg1) {
    D_80801000_chbounce[arg0][0] = *(f32*)(arg1 + 0x48);
    func_80800190_chbounce(arg0, (f32*)(arg1 + 4), arg1);
}

void chbounce_entrypoint_6(s32 arg0, f32* arg1) {
    func_80800190_chbounce(arg0, arg1, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_7.s")
#else
// NONMATCHING: only instruction scheduling of the li/sh pairs and .rodata vs the R_80800FB8/FBC/FC0 labels
typedef struct {
    u8 pad[0x28];
    s16 unk28;
    s16 unk2A;
    f32 unk2C;
} chbounce_prop;

extern s16 D_80800FE2_chbounce[][18];

Actor* chbounce_entrypoint_7(s32 arg0, f32* arg1, s32 arg2) {
    Actor* actor;
    chbounce_prop* p;

    D_80800FE2_chbounce[arg0][0] = arg2;
    actor = func_80800190_chbounce(arg0, arg1, 0);
    p = (chbounce_prop*)actor_getAdditionalMem(actor, 2);
    switch (arg2) {
        case 0x1C9:
        case 0x1CA:
        case 0x1CB:
        case 0x1CC:
        case 0x1F4:
            p->unk28 = 0x404;
            p->unk2A = 0x4E20;
            p->unk2C = 1.8f;
            break;
        case 0x136:
        case 0x3C6:
            p->unk28 = 0x404;
            p->unk2A = 0x4E20;
            p->unk2C = 1.8f;
            break;
        case 0x513:
            p->unk28 = 0x3E9;
            p->unk2A = 0x3E80;
            p->unk2C = 1.0f;
            break;
        case 0x517:
            p->unk28 = 0x53D;
            p->unk2A = 0x3E80;
            p->unk2C = 1.6f;
            break;
        case 0x21F:
            break;
    }
    return actor;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/func_808007B8_chbounce.s")
#else
// NONMATCHING: frame is 64 not 72 (all spill slots 8 lower), registers differ, and the
// 0.6666666865f constant comes from .rodata instead of the R_80800FC4_chbounce label
extern s32 func_800CC338(f32*, s32, s32);
extern f32 func_800EC708(Unk80132ED0*);
extern s32 func_800BF0E0(f32*, f32*, f32, f32*, s32, s32);
extern s32 func_800BEF00(f32*, f32*, f32*, s32);
extern s32 func_800C6B78(f32*, f32*, f32, f32*, s32, s32);
extern s32 func_800C6A7C(f32*, f32*, f32*, s32);
extern u32 func_8010A698(Actor*);
extern u32 func_8010A654(Actor*, s32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_normalizeMagnitude(f32*);
extern void ml_vec3f_add(f32*, f32*);

s32 func_808007B8_chbounce(Actor* arg0, f32* arg1, f32* arg2, f32* arg3, s32 arg4) {
    f32 dist;
    s32 ret;
    s32 idx;
    s32 tmp;

    if (((ActorData*)actor_getAdditionalMem(arg0, 2))->unk32 & 0x80) {
        if (arg0->unk70_25 != 0) {
            idx = func_800CC338(arg2, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
            if (idx == -1) {
                ml_getdiff_vec3f(arg3, arg2, arg1);
                ml_vec3f_normalizeMagnitude(arg3);
                ml_vec3f_copy(arg2, arg1);
                return 1;
            }
            *(u16*)((u8*)arg0 + 0x72) = (u16)((((idx + 1) << 4) & 0x3F0)
                | (*(u16*)((u8*)arg0 + 0x72) & 0xFC0F));
        }
    }
    dist = func_800EC708(arg0->unk0) * 0.6666666865f;
    arg1[1] += dist;
    arg2[1] += dist;
    if (arg4 != 0) {
        ret = func_800BF0E0(arg1, arg2, dist, arg3, 3, arg0->unk14);
        if (ret == 0) {
            ret = func_800BEF00(arg1, arg2, arg3, arg0->unk14);
            if (ret != 0) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    } else {
        tmp = func_8010A698(arg0);
        func_8010A654(arg0, 0);
        ret = func_800C6B78(arg1, arg2, dist, arg3, 3, arg0->unk14);
        func_8010A654(arg0, tmp);
        if (ret == 0) {
            ret = func_800C6A7C(arg1, arg2, arg3, arg0->unk14);
            if (ret != 0) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    }
    arg1[1] -= dist;
    arg2[1] -= dist;
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bounce/chbounce_entrypoint_8.s")
#else
// NONMATCHING: frame 112 vs 120 (spill slots shifted), mode dispatch branch layout, .rodata vs R_80800FC8/FCC/FD0/FD4/FD8 labels
extern s32 D_808014AC_chbounce;
extern void func_80104580(Actor*);
extern f32 time_getDelta(void);
extern void ml_getScaledVec3f(f32*, f32*, f32);
extern void ml_vec3f_add(f32*, f32*);
extern void ml_vec3f_apply_scale(f32*, f32);
extern f32 ml_vec3f_dot_product(f32*, f32*);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void ml_vec3f_assign_value(f32*, f32, f32, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800C4B64(f32);
extern void func_800C4B70(s32);
extern void func_800C4B7C(s32);
extern void func_8010D930(s32, s32, f32*, s32*);
extern f32 ml_vec3f_magnitude(f32*);
extern void ml_vec3f_set_length(f32*, f32);
extern void func_8010A63C(Actor*);
extern void* func_80105494(Actor*);
extern f32 mlAbsF(f32);
extern f32 func_800BECCC(void);
extern s32 event_sendToActor(Actor*, s32, s32);
extern void actor_mark_delete(Actor*);
extern s32 func_808007B8_chbounce(Actor*, f32*, f32*, f32*, s32);
extern void func_80800F74_chbounce(Actor*);

void chbounce_entrypoint_8(Actor* arg0) {
    chbounce_def* def;
    chbounce_mem2* mem;
    f32 dt;
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32* v;
    f32 mag;
    f32 f;
    void* p;

    func_80104580(arg0);
    dt = time_getDelta();
    mem = (chbounce_mem2*)actor_getAdditionalMem(arg0, 2);
    def = &D_80800FE0_chbounce[mem->unk24 & 0x7F];
    if (((u32) * (u16*)((u8*)mem + 0x26) >> 13) == 1) {
        mem->unk20 = mem->unk20 + dt;
        ml_vec3f_copy(sp60, (f32*)mem);
        v = (f32*)((u8*)mem + 0xC);
        ml_getScaledVec3f(sp54, v, dt);
        ml_vec3f_add((f32*)mem, sp54);
        if (1.2f < mem->unk20) {
            mem->unk24 |= 0x80;
        }
        if (!((def->unk0 & 0x40) && mem->unk20 < 1.2f)
            && (func_808007B8_chbounce(arg0, sp60, (f32*)mem, sp48, def->unk0 & 8) != 0
                || ((def->unk0 & 0x200) && mem->unk10 < (f32)(-(def->unk14 / 2 + def->unk12))))) {
            if (def->unk0 & 0x204) {
                ml_vec3f_assign_value(sp48, 0.0f, 1.0f, 0.0f);
            }
            ml_vec3f_apply_scale(v, -1.0f);
            f = ml_vec3f_dot_product(v, sp48);
            ml_vec3f_apply_scale(sp48, f + f);
            ml_getdiff_vec3f(v, sp48, v);
            *(s16*)((u8*)mem + 0x30) = *(s16*)((u8*)mem + 0x30) + 1;
            if (mem->unk28 != 0) {
                if (mem->unk32 & 0x2000) {
                    f = ml_map_f((f32)*(s16*)((u8*)mem + 0x30), 1.0f, 4.0f, 1.0f, 0.65f);
                } else {
                    f = 1.0f;
                }
                func_800C4B64(mem->unk2C * f);
                func_800C4B70((s32)((f32)mem->unk2A * f));
                func_800C4B7C(mem->unk28);
                func_8010D930(3, *(u32*)((u8*)arg0 + 0x70) & 1, (f32*)mem, &D_808014AC_chbounce);
            }
            ml_vec3f_apply_scale(v, *(f32*)((u8*)def + 0x1C));
            mag = ml_vec3f_magnitude(v);
            if (800.0f < mag) {
                ml_vec3f_set_length(v, 800.0f);
                mag = 800.0f;
            }
            if ((mag < 200.0f && 10.0f < sp48[1]) || mag < 10.0f) {
                mem->unk26 = (u8)((mem->unk26 & 0xFF1F) | 0x40);
                mem->unk24 |= 0x80;
                if (def->unk0 & 0x10) {
                    func_8010A63C(arg0);
                }
            }
            if (def->unk0 & 0x200) {
                p = func_80105494(arg0);
                if (p != 0) {
                    mem->unk4 = *(f32*)((u8*)p + 0x1C);
                }
            }
        } else {
            if (def->unk0 & 0x100) {
                mem->unk10 = mem->unk10 - 4000.0f * dt;
            } else if (def->unk0 & 0x800) {
                mem->unk10 = mem->unk10 - 750.0f * dt;
            } else {
                mem->unk10 = mem->unk10 - 1500.0f * dt;
            }
        }
        ml_vec3f_copy(arg0->position, (f32*)mem);
    } else if (((u32) * (u16*)((u8*)mem + 0x26) >> 13) == 2) {
        if (def->unk0 & 2) {
            mem->unk18 = mem->unk18 + mem->unk1C * dt;
            while (mem->unk18 >= 360.0f) {
                mem->unk18 -= 360.0f;
            }
            while (mem->unk18 < 0.0f) {
                mem->unk18 += 360.0f;
            }
            *(f32*)((u8*)arg0 + 0x48) = mem->unk18;
        }
        if (mlAbsF(mem->unk1C) < 0.1f || !(def->unk0 & 2)) {
            func_80800F74_chbounce(arg0);
        }
    }
    if (arg0->position[1] < func_800BECCC() - 1000.0f) {
        if (event_sendToActor(arg0, 0x4D, 0) > 0) {
            func_80800F74_chbounce(arg0);
        } else {
            actor_mark_delete(arg0);
        }
    }
}
#endif

void* chbounce_entrypoint_9(Actor* arg0) {
    return (u8*)actor_getAdditionalMem(arg0, 2) + 0xC;
}

typedef struct {
    u8 pad[0x24];
    u32 unk24;
} chbounce_mem;

s32 chbounce_entrypoint_10(Actor* arg0) {
    return ((chbounce_mem*)actor_getAdditionalMem(arg0, 2))->unk24 >> 31 == 0;
}

extern void func_80100074(Actor*, s32, s32);

void func_80800F74_chbounce(Actor* arg0) {
    *(u8*)((u8*)arg0 + 0x7B) &= 0xFFF7;
    func_80100074(arg0, 2, 0);
}
