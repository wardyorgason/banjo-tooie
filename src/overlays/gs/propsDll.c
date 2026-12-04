#include "gs/propsDll.h"

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0xA];
    u8 unk12;
} GsPropList;

typedef struct {
    u8 pad0[0xB];
    u8 unkB_7 : 1;
    u8 unkB_6 : 1;
    u8 unkB_5 : 1;
    u8 unkB_4 : 1;
    u8 unkB_3 : 1;
    u8 unkB_2 : 1;
    u8 unkB_1 : 1;
    u8 unkB_0 : 1;
} GsPropHandle;

typedef struct {
    u8 pad0[8];
    u32 unk8_31 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} GsPropFlags8;

typedef struct {
    s16 pos[2];
    u32 unk4_2 : 25;
    u32 unk4_1 : 6;
    u32 unk4_0 : 1;
} GsPropType;

typedef struct {
    u8 pad0[0x76];
    u16 unk76;
} GsActorLocal;

s32 func_80108DC0(s32, s32 *, s32, s32, s32, s32);
void func_80102FDC(Actor *, f32);
f32 _gspropmarker_entrypoint_3(s32 *);

s16 *func_800BDBC4(s32 *);
GsPropList *func_800E9A24(s16 *);
GsPropHandle *func_800E98C0(s16 *);
Prop *func_800E9BF4(s16 *, s32);
void *func_800BE5C4(s16 *);
void func_80800524_gspropsDll(s16 *);

void gspropsDll_entrypoint_0(s16 *arg0, s32 *arg1, s32 *arg2) {
    Prop *p;
    Prop *end;

    if (arg0 != NULL && arg0[1] != 0) {
        p = func_800E9D68(arg0);
        end = (Prop *)func_800E9D90(arg0);
        for (; p < end; p++) {
            if (p->unk6_1 == 6) {
                arg1[*arg2] = (s32)p;
                (*arg2)++;
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propsDll/gspropsDll_entrypoint_1.s")
#else
// NONMATCHING: position vector at sp+0x58 vs sp+0x60, t-registers shifted by one
void gspropsDll_entrypoint_1(Prop **arg0, s32 arg1) {
    s32 i;
    s32 j;
    Prop *tmp;
    Prop *p;
    Prop *actor;
    s32 pos[3];

    for (i = 0; i < arg1; i++) {
        for (j = 0; j < i; j++) {
            if ((u32)arg0[i]->PropID < (u32)arg0[j]->PropID) {
                tmp = arg0[j];
                arg0[j] = arg0[i];
                arg0[i] = tmp;
            }
        }
    }
    for (i = 0; i < arg1; i++) {
        p = arg0[i];
        pos[0] = p->position[0];
        pos[1] = p->position[1];
        pos[2] = p->position[2];
        actor = (Prop *)func_80108DC0(p->PropID, pos, p->FlagOrRotation,
                                      (*(u32 *)((u8 *)p + 0x10)) >> 21,
                                      (*(u32 *)((u8 *)p + 0x10) << 11) >> 21, (s32)p);
        if (actor != NULL) {
            ((GsActorLocal *)actor)->unk76 = (((u32)p->unk6_7) << 7) |
                                             (((GsActorLocal *)actor)->unk76 & 0x7F);
            *(u8 *)((u8 *)actor + 0x7B) |= 0x20;
            func_80102FDC((Actor *)actor, _gspropmarker_entrypoint_3((s32 *)p));
        }
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propsDll/gspropsDll_entrypoint_2.s")

s32 func_808004E0_gspropsDll(Prop *arg0) {
    switch (((GsPropType *)arg0)->unk4_1) {
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        return 0;
    }
    return 1;
}

void func_80800524_gspropsDll(s16 *arg0) {
    s32 i;
    s32 j;
    s32 count;
    s32 n;
    Prop tmp;

    n = arg0[1];
    count = 0;
    for (i = 0; i < n; i++) {
        if (func_808004E0_gspropsDll(func_800E9BF4(arg0, i)) != 0) {
            j = i;
            count++;
            if (i > 0) {
                while (func_808004E0_gspropsDll(func_800E9BF4(arg0, j)) != 0 &&
                       func_808004E0_gspropsDll(func_800E9BF4(arg0, j - 1)) == 0) {
                    aligned4_memcpy(&tmp, func_800E9BF4(arg0, j), 0x14);
                    aligned4_memcpy(func_800E9BF4(arg0, j), func_800E9BF4(arg0, j - 1), 0x14);
                    aligned4_memcpy(func_800E9BF4(arg0, j - 1), &tmp, 0x14);
                    j--;
                    if (j <= 0) {
                        break;
                    }
                }
            }
        }
    }
    *(u8 *)func_800BE5C4(arg0) = count;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propsDll/gspropsDll_entrypoint_3.s")
#else
// NONMATCHING: temporary registers one lower (t8/t9 for t9/t0) in the unk12 bit-0 set
void gspropsDll_entrypoint_3(s16 *arg0) {
    s16 *p;
    s32 v[3];
    GsPropList *l;

    ml_vec3s_to_vec3i(v, arg0);
    p = func_800BDBC4(v);
    l = func_800E9A24(p);
    aligned4_memcpy(l, arg0, 0x14);
    if ((l->unk4 & 1) == 0) {
        l->unk12 |= 1;
    }
    func_80800524_gspropsDll(p);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propsDll/gspropsDll_entrypoint_4.s")
#else
// NONMATCHING: pointer spill at 0x2C vs 0x1C (array slot 0x20 matches)
void gspropsDll_entrypoint_4(s16 *arg0) {
    GsPropHandle *p;
    s32 v[3];

    ml_vec3s_to_vec3i(v, arg0 + 2);
    p = func_800E98C0(func_800BDBC4(v));
    aligned4_memcpy(p, arg0, 0xC);
    p->unkB_4 = 1;
    if (((GsPropFlags8 *)p)->unk8_1) {
        p->unkB_5 = 0;
    }
}
#endif
