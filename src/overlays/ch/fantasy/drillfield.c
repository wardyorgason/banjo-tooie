#include "common.h"
#include "collectableTypes.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} DrillFieldSlot;

extern DrillFieldSlot B_80800A10_chfantasydrillfield[8];
extern DrillFieldSlot B_80800A18_chfantasydrillfield[8];
extern s32 D_808008B0_chfantasydrillfield[];
extern f32 D_808008D0_chfantasydrillfield[];
extern f32 D_80800950_chfantasydrillfield[];
extern f32 D_80800988_chfantasydrillfield[];

extern s32 flag_getValue(GameFlag);
extern void flag_setValue(GameFlag, s32);
extern void flag_setValueTrue(GameFlag);
extern void flag_setValueFalse(GameFlag);
extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
extern s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
extern void ml_vec3f_assign_value(f32[], f32, f32, f32);
extern void func_80103014(Actor*);
extern void func_80103110(Actor*, u32);
extern void func_80108B04(Actor*, u32);
extern s32 _subaddieDll_entrypoint_6(Actor*, s32);
extern void func_80800000_chfantasydrillfield(Actor*);
extern void func_808000C4_chfantasydrillfield(Actor*);
extern s32 rand_iBounded(s32, s32);
extern s32 rand_i(void);
extern void rand_setSeed(s32);
extern s32 func_80800360_chfantasydrillfield(void);
extern s32 func_808003C8_chfantasydrillfield(s32);
extern void func_8080048C_chfantasydrillfield(Actor*);
extern void func_808004E8_chfantasydrillfield(Actor*);
extern s32 func_8080054C_chfantasydrillfield(Actor*, s32, s32);
extern s32 _subaddieDll_entrypoint_5(Actor*, s32);
extern void ml_vec3f_copy(f32[], f32[]);
extern s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
extern Unk80132ED0* func_800D10D4(s32, s32, f32*, s32, s32);
extern Actor* func_80106790(Unk80132ED0*);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern void func_800FFA88(Unk80132ED0*);
extern void func_800C4140(u32, f32*, u32);
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern void _chskeletonexplode_entrypoint_7(Actor*, f32*);
extern s32 actor_disableCollision(Actor*);
extern void func_8010A624(Actor*);
extern s32 collectable_isCollected(s32, CollectableId);
extern f32 func_80103EAC(Actor*);
extern s32 _subaddiefind_entrypoint_5(s32, Actor**, s32, f32*, f32, f32 (*)(f32*, f32*));
extern f32 ml_vec3f_distance_sq(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_80800000_chfantasydrillfield.s")
#else
// NONMATCHING: frame 8 bytes too big (array at sp+0x30 vs sp+0x28) and temp register picks differ
void func_80800000_chfantasydrillfield(Actor* arg0)
{
    Actor* sp28[8];
    Actor** p;
    s32 i;
    s32 count;

    i = _subaddiefind_entrypoint_4(0x40A, sp28, 8) - 1;
    count = 0;
    if (i >= 0) {
        p = &sp28[i];
        do {
            if ((u32)arg0->unk6C_21 > (u32)(*p)->unk6C_21) {
                count++;
            }
            p--;
        } while (p >= sp28);
    }
    ml_vec3f_assign_value(arg0->position, D_808008D0_chfantasydrillfield[count * 4],
        D_808008D0_chfantasydrillfield[count * 4 + 1], D_808008D0_chfantasydrillfield[count * 4 + 2]);
    arg0->rotation[0] = D_808008D0_chfantasydrillfield[count * 4 + 3];
    func_80103014(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_808000C4_chfantasydrillfield.s")
#else
// NONMATCHING: seed kept in a register instead of sp+0x60, temp register picks and scheduling differ
void func_808000C4_chfantasydrillfield(Actor* arg0)
{
    Actor* sp70[8];
    Actor** p;
    Actor** end;
    DrillFieldSlot* q;
    s32 n;
    s32 i;
    s32 j;
    s32 t;
    s32 u;
    s32 cnt;
    s32 seed;
    s32 m;

    n = _gccubesearch_entrypoint_9(0x40A, (Prop**)sp70, 8);
    if (n > 0) {
        end = &sp70[n];
        p = sp70;
        q = B_80800A10_chfantasydrillfield;
        do {
            q->unk0 = *(u32*)((u8*)*p + 0x10) >> 21;
            q->unk4 = -1;
            p++;
            q++;
        } while (p < end);
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                t = B_80800A10_chfantasydrillfield[i].unk0;
                u = B_80800A10_chfantasydrillfield[j].unk0;
                if (t < u) {
                    B_80800A10_chfantasydrillfield[j].unk0 = t;
                    B_80800A10_chfantasydrillfield[i].unk0 = u;
                }
            }
        }
    }
    m = 0;
    if (flag_getValue(0x1DC) != 0) {
        cnt = 0;
        for (i = 0; i < 4; i++) {
            cnt = (cnt << 1) | flag_getValue(i + 0x1DD);
        }
    } else {
        cnt = rand_iBounded(0, 0x10);
        for (i = 0; i < 4; i++) {
            flag_setValue(i + 0x1DD, (cnt >> (3 - i)) & 1);
        }
        flag_setValueTrue(0x1DC);
    }
    seed = rand_i();
    rand_setSeed(cnt);
    if (func_80800360_chfantasydrillfield() == 0) {
        do {
            i = rand_iBounded(0, 8);
            if (B_80800A10_chfantasydrillfield[i].unk4 == -1) {
                B_80800A10_chfantasydrillfield[i].unk4 = m;
                m++;
            }
        } while (func_80800360_chfantasydrillfield() == 0);
    }
    rand_setSeed(seed);
}
#endif

s32 func_80800360_chfantasydrillfield(void)
{
    s32 i;
    s32 res;

    res = 1;
    for (i = 0; i < 8; i++) {
        res &= (B_80800A10_chfantasydrillfield[i].unk4 != -1);
    }
    return res;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_808003C8_chfantasydrillfield.s")
#else
// NONMATCHING: A10 base kept in a2 instead of fresh lui/addiu after the search loop; frame 40 vs 32; a1 vs a2 for ret
s32 func_808003C8_chfantasydrillfield(s32 arg0)
{
    DrillFieldSlot* p;
    s32 i;
    s32 ret;
    s32 res;

    ret = 0;
    p = B_80800A10_chfantasydrillfield;
    do {
        if (p->unk0 == arg0) {
            ret = p->unk4;
            p->unk0 = 0;
            break;
        }
        p++;
    } while (p < &B_80800A18_chfantasydrillfield[7]);
    res = ((u32)B_80800A10_chfantasydrillfield[0].unk0 < 1) & 1;
    for (i = 0; i < 8; i++) {
        res &= ((u32)B_80800A18_chfantasydrillfield[i].unk0 < 1);
    }
    if (res != 0) {
        flag_setValueFalse(0xA0F);
    }
    return ret;
}
#endif

void func_8080048C_chfantasydrillfield(Actor* arg0)
{
    s32 v;

    func_80800000_chfantasydrillfield(arg0);
    v = flag_getValue(0xA0F);
    if (v == 0) {
        flag_setValueTrue(0xA0F);
        func_808000C4_chfantasydrillfield(arg0);
    }
    arg0->actorData[7] = func_808003C8_chfantasydrillfield(arg0->unk6C_21);
}

void func_808004E8_chfantasydrillfield(Actor* arg0)
{
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        if (_subaddieDll_entrypoint_6(arg0, 0xB) != 0) {
            func_80108B04(arg0, 1);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_8080054C_chfantasydrillfield.s")
#else
// NONMATCHING: arg0 kept in s0 instead of reloaded from 88(sp), frame 96 vs 88, local array slots (84/72/60 vs
// 64/76/52), i spilled to 56(sp), i==0 block chosen as fall-through (bnez where original has beqz); calls identical
s32 func_8080054C_chfantasydrillfield(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp40[3];
    f32 sp4C[3];
    f32 sp34[3];
    s32 i;
    Actor* a;

    switch (arg1) {
    case 0x40:
        if (_subaddieDll_entrypoint_5(arg0, arg2) != 0) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        }
        return 1;
    case 0x3D:
        ml_vec3f_copy(sp40, arg0->position);
        ml_vec3f_copy(sp4C, arg0->position);
        sp4C[1] += 200.0f;
        sp40[1] -= 200.0f;
        func_800BEF00(sp4C, sp40, sp34, 0);
        i = D_808008B0_chfantasydrillfield[arg0->actorData[7]];
        if (i == 0) {
            func_800FFA88(arg0->unk0);
        } else if (i == 0x1F7) {
            func_80106790(func_800D10D4(0x16, 2, sp40, 3, 0));
        } else {
            a = func_80108528(i, sp40, 0, (Actor**)&arg1);
            if (a->unk6C_9 == 0x3DB) {
                a->rotation[1] = 20.0f;
            } else if (a->unk6C_9 == 0x40D) {
                *(u16*)((u8*)a + 0x76) = (arg0->actorData[7] << 7) | (*(u16*)((u8*)a + 0x76) & 0x7F);
            }
        }
        if (arg2 != 0) {
            flag_setValueTrue(arg0->actorData[7] + 0x335);
            _chskeletonexplode_entrypoint_7(arg0, arg0->position);
            actor_disableCollision(arg0);
            func_8010A624(arg0);
            func_800FFA88(arg0->unk0);
        }
        return 1;
    case 0xF:
        func_800C4140(0x59919413, arg0->position, 0x4B000FA);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, (s32*)D_80800950_chfantasydrillfield);
        func_800BBCB8(arg0->position, arg0->position, 1.0f, 3, (s32*)D_80800988_chfantasydrillfield);
        return 1;
    case 0x95:
        if (flag_getValue(arg0->actorData[7] + 0x335) != 0) {
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
            actor_disableCollision(arg0);
            func_8010A624(arg0);
            i = D_808008B0_chfantasydrillfield[arg0->actorData[7]];
            if (i == 0) {
                func_800FFA88(arg0->unk0);
            } else if (i == 0x1F7) {
                if (collectable_isCollected(0x16, 2) != 0) {
                    func_800FFA88(arg0->unk0);
                } else {
                    func_80108B04(arg0, 0);
                }
            } else {
                sp34[0] = func_80103EAC(arg0);
                if (_subaddiefind_entrypoint_5(i, (Actor**)&sp34[1], 1, arg0->position,
                        sp34[0], ml_vec3f_distance_sq) == 0) {
                    func_80108B04(arg0, 0);
                }
            }
        }
        flag_setValueFalse(0xA0F);
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_808009C4_chfantasydrillfield;
ActorData* chfantasydrillfield_entrypoint_0()
{
    return &D_808009C4_chfantasydrillfield;
}
