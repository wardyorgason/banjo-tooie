#include "core2/1EE1510.h"

extern CallbackTable D_80124580;

CallbackTable* func_80107C20(void) {
    return &D_80124580;
}

Actor* func_80107C2C(s32 coords[3], s32 arg1, ActorData* actorData, s32 arg3, Prop* prop)
{
    Actor* actor;
    s32 sp38;
    s32 i;

    actor = actorList_pushback(&sp38);
    actor->pointerToSyscallEntry = arg3;
    actor->unk70_10 = actorData->unk6;
    actor->position[0] = coords[0];
    actor->position[1] = coords[1];
    actor->position[2] = coords[2];
    actor->rotation[1] = arg1;
    actor->unk64_16 = 1;
    actor->scale = 1.0f;
    actor->unk54 = arg1;
    actor->unk6C_9 = actorData->unk2;
    ((f32*)actor->actorData)[7] = 0/*.0f*/;
    actor->unk74_0 = 0;
    actor->unk7A_14 = 1;
    actor->unk64_18 = 1;
    actor->unk7C = actorData->unk18;
    if (actorData->unk1C != 0.0f)
    {
        actor->unk74_20 = 1;
    }
    else
    {
        actor->unk74_20 = 0;
    }
    actor->unk94_16 = actor->unk74_20;
    func_80100074(actor, 0U, actorData->unk30);
    func_80100074(actor, 1U, actorData->unk32);
    if (actorData->Model == 0xFFFF)
    {
        actor->unk0 = func_800EBED4(coords, 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    else
    {
        actor->unk0 = func_800EBED4(coords, func_800D738C(actorData->Model) == 7 ? 0 : 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    actor->unk0->unk18_16 = 1;
    if (actorData->unk2C_func != NULL)
    {
        actor->unk0->unk8 = actorData->unk2C_func;
    }
    else
    {
        actor->unk0->unk8 = func_80107C20;
    }
    func_800EC340(actor->unk0, sp38);
    func_800EC360(actor->unk0, actorData->Model);
    func_800EC368(actor->unk0, actorData->unk22);
    actor->unk74_16 = 1;
    actor->unk74_19 = ((u16*)actor)[0x74 / 2];
    if (func_80102FA0(actorData, 1) != 0) {
        _subaddieDll_entrypoint_1(actor);
    }
    if (func_80102FA0(actorData, 0x800000) != 0) {
        actor->unk70_21 = 1;
    }
    if (func_80102FA0(actorData, 8) != 0) {
        actor->unk70_24 = 1;
    }
    if (func_80102FA0(actorData, 0x100) != 0) {
        actor->unk74_0 = 1;
    }
    if (func_80102FA0(actorData, 0x200000) != 0) {
        actor->unk64_25 = 1;
    }
    if (func_80102FA0(actorData, 0x04000000) != 0) {
        actor->unk70_22 = 1;
    }
    if (func_80102FA0(actorData, 4) == 0) {
        actor->unk74_17 = 1;
    }
    if (func_80102FA0(actorData, 0x100000) == 0) {
        actor->unk70_20 = 1;
    }
    if (func_80102FA0(actorData, 0x08000000) != 0) {
        actor->unk70_18 = 1;
    }
    if (func_80102FA0(actorData, 0x80000002) != 0) {
        actor->unk0->unk28_9 = 0;
    }
    if (func_80102FA0(actorData, 0x80000004) != 0) {
        actor->unk64_31 = 1;
    }
    if (func_80102FA0(actorData, 0x80000008) != 0) {
        actor->unk64_30 = 1;
    }
    if (func_80102FA0(actorData, 0x80000400) != 0) {
        actor->unk70_17 = 1;
    }
    if (func_80102FA0(actorData, 0x80001000) != 0) {
        actor->unk70_16 = 1;
    }
    if (func_80102FA0(actorData, 0x80002000) != 0) {
        actor->unk74_5 = 1;
    }
    if (func_80102FA0(actorData, 0x80004000) != 0) {
        actor->unk7C_13 = 1;
    }
    if (func_80102FA0(actorData, 0x80000100) != 0) {
        actor->unk74_26 = 1;
    }
    if (func_80102FA0(actorData, 0x80100000) != 0) {
        actor->unk74_23 = 1;
    }
    if (func_80102FA0(actorData, 0x80000001) != 0) {
        actor->unk64_24 = 1;
    }
    if (func_80102FA0(actorData, 0x80000010) != 0) {
        actor->unk7A_1 = 1;
    }
    if (func_80102FA0(actorData, 0x80400000) != 0) {
        actor->unk94_31 = 1;
    }
    if (func_80102FA0(actorData, 0x80800000) != 0) {
        actor->unk94_30 = 1;
    }
    if (func_80102FA0(actorData, 0x80000040) != 0) {
        actor->unk70_2 = 1;
    }
    if (func_80102FA0(actorData, 0x80040000) != 0) {
        actor->unk79_3 = 1;
    }
    if (func_80102FA0(actorData, 0x80200000) != 0) {
        actor->unk94_17 = 1;
    }
    if (func_80102FA0(actorData, 0x84000000) != 0) {
        actor->unk94_14 = 1;
    }
    if (func_80102FA0(actorData, 0x80000080) != 0) {
        actor->unk70_19 = 1;
    }
    if (func_80102FA0(actorData, 0x82000000) != 0) {
        actor->unk94_16 = 0;
    }
    func_8010A800(actor, 0);
    if (func_80102FA0(actorData, 0x800) != 0) {
        func_8010A800(actor, 1);
        func_8010A63C(actor);
    }
    if (func_80102FA0(actorData, 0x20000) != 0)
    {
        func_8010A800(actor, 2);
    }
    else if (func_80102FA0(actorData, 0x400000) != 0)
    {
        func_8010A800(actor, 3);
    }
    else if (func_80102FA0(actorData, 0x80008000) != 0)
    {
        func_8010A800(actor, 4);
    }
    if (func_80102FA0(actorData, 0x80000800) != 0)
    {
        actor->unk7C_14 = 0;
    }
    else
    {
        actor->unk7C_14 = 1;
    }
    if (func_80102FA0(actorData, 0x80000200) != 0)
    {
        actor->unk64_16 = 0;
    }
    else
    {
        actor->unk64_16 = 1;
    }
    if (prop != NULL)
    {
        actor->unk6C_21 = prop->unk10_5;
        actor->unk70_0 = (s32)prop->unk12_1;
    }
    func_80108658(actor, actorData->unk24w, actorData->unk3Cw, prop);
    actor->unk14 = 0x4A0021;
    for (i = 0; i < 3; i++)
    {
        actor->unk5C[i] = 0x63;
    }
    func_800F31FC(&actor->unk98, 0xFF, 0xFF, 0xFF, 0xFF);
    actor->unk74_28 = actorData->eventHandler != 0 ? 1 : 0;
    actor->unk74_27 = 1;
    func_80102424(actor, actor->unk70_10);
    func_80103930(actor);
    func_8010A3E8(actor, 1.0f);
    func_80106E88(actor);
    func_80104F2C(actor, func_80102FA0(actorData, 0x40000000), func_80102FA0(actorData, 0x10));
    if (func_800BEC1C() != 0)
    {
        _subaddiezone_entrypoint_0(actor);
    }

    return actor;
}

Actor* func_80108454(PropId arg0, s32* arg1, s32 arg2)
{
	return func_80108C90(arg0, arg1, (u32)arg2, NULL);
}

Actor* func_80108474(u32 arg0, f32* arg1, s32 arg2) {
    s32 sp1C[3];

    ml_vec3f_to_vec3i(sp1C, arg1);
    return func_80108C90(arg0, sp1C, arg2, NULL);
}

Actor* func_801084B0(s32 arg0, Actor** arg1) {
    Actor* ret;
    Unk80132ED0* sp28;
    s32 sp1C[3];

    sp28 = (*arg1)->unk0;
    ml_vec3f_to_vec3i(sp1C, (*arg1)->position);
    ret = func_80108C90(arg0, sp1C, (s32)(*arg1)->rotation[1], NULL);
    *arg1 = func_80106790(sp28);
    return ret;
}

Actor* func_80108528(s32 arg0, f32 arg1[3], s32 arg2, Actor** arg3) {
    Unk80132ED0* sp1C;
    Actor* ret;

    sp1C = (*arg3)->unk0;
    ret = func_80108474(arg0, arg1, arg2);
    *arg3 = func_80106790(sp1C);
    return ret;
}

Actor* func_80108DC0(s32, s32*, s32, s32, s32, s32);

Actor* func_8010856C(s32 arg0, f32* arg1, f32* arg2) {
    Actor* ret;
    s32 sp20[3];

    ml_vec3f_to_vec3i(sp20, arg1);
    ret = func_80108DC0(arg0, sp20, (s32)arg2[1], 0, 0, 0);
    ret->rotation[0] = arg2[0];
    return ret;
}

Actor* func_801085CC(s32 arg0, s16* arg1, u32 arg2) {
    s32 sp24[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        sp24[i] = arg1[i];
    }
    return func_80108C90(arg0, sp24, arg2, NULL);
}

s32 func_80108618(Actor* arg0, s32 arg1) {
    if (flag_getValue(arg1)) {
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108658.s")
#else
// NONMATCHING: register allocation and load scheduling of the four flag bytes; one extra `move v0,t6` and the final `lbu 0x7B` reloaded once more than the original; original has a dead duplicated prop block reached by a fall-through `b`
void func_8010381C(Actor*);

void func_80108658(Actor* arg0, s32 arg1, s32 arg2, Prop* arg3)
{
    u8* p;
    u32 bit;
    u32 f;

    p = (u8*)arg0;
    *(u8*)(p + 0x96) &= 0xFF7F;
    bit = ((u32)*(u16*)(p + 0x96)) >> 15;
    *(u8*)(p + 0x77) = (*(u8*)(p + 0x77) & 0xFFBF) | ((bit << 6) & 0x40);
    *(u8*)(p + 0x7B) = (*(u8*)(p + 0x7B) & 0xFF3F) | ((bit << 6) & 0xC0);
    *(u8*)(p + 0x74) = (*(u8*)(p + 0x74) & 0xFFFD) | ((bit << 1) & 2);
    if ((arg1 << 3) < 0) {
        *(u8*)(p + 0x7B) = (*(u8*)(p + 0x7B) & 0xFF3F)
            | (((((u32)*(u8*)(p + 0x7B) >> 6) + 1) << 6) & 0xC0);
        if ((*(s32*)(p + 0x70) << 10) >= 0 && (*(u8*)(p + 0x70) & 1) == 0) {
            *(u8*)(p + 0x71) |= 0x20;
        }
    }
    if ((arg1 << 2) < 0) {
        *(u8*)(p + 0x7B) = (*(u8*)(p + 0x7B) & 0xFF3F)
            | (((((u32)*(u8*)(p + 0x7B) >> 6) + 2) << 6) & 0xC0);
        if ((*(s32*)(p + 0x70) << 10) >= 0 && (*(u8*)(p + 0x70) & 1) == 0) {
            *(u8*)(p + 0x71) |= 0x20;
        }
    }
    if (arg1 & 0x2000) {
        if ((u32)*(u8*)(p + 0x7B) >> 6 == 0) {
            *(u8*)(p + 0x7B) = (*(u8*)(p + 0x7B) & 0xFF3F) | 0x40;
        }
        *(u8*)(p + 0x77) |= 0x40;
    }
    if ((arg2 & 0x80010000) == 0x80010000) {
        *(u8*)(p + 0x74) |= 2;
    }
    if ((arg2 & 0x80080000) == 0x80080000) {
        *(u8*)(p + 0x96) |= 0x80;
    }
    if (arg3 != NULL) {
        if ((arg1 & 0x30002000) == 0) {
            f = (*(u8*)(p + 0x7B) & 0xFF3F)
                | (((u32)(*(s32*)((u8*)arg3 + 0x10) << 28) >> 30 << 6) & 0xC0);
            *(u8*)(p + 0x7B) = f;
            *(u8*)(p + 0x77) = (*(u8*)(p + 0x77) & 0xFFBF)
                | (((u32)(*(s32*)((u8*)arg3 + 0x10) << 27) >> 31 << 6) & 0x40);
            if (((f & 0xFF) >> 6) != 0 || (*(s32*)(p + 0x74) << 25) < 0) {
                if ((*(s32*)(p + 0x70) << 10) >= 0 && (*(u8*)(p + 0x70) & 1) == 0) {
                    *(u8*)(p + 0x71) |= 0x20;
                }
            }
        }
    }
    if ((u32)*(u8*)(p + 0x7B) >> 6 != 0) {
        if ((*(s32*)(p + 0x70) << 28) < 0) {
            func_8010381C(arg0);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_801088A8.s")
#else
// NONMATCHING: register allocation and load scheduling of the three flag bytes; one extra `move v0,t8` before the second shift
void func_801088A8(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 bit;

    *(u8*)((u8*)arg0 + 0x96) &= 0xFF7F;
    bit = ((u32)*(u16*)((u8*)arg0 + 0x96)) >> 15;
    *(u8*)((u8*)arg0 + 0x77) = (*(u8*)((u8*)arg0 + 0x77) & 0xFFBF) | ((bit << 6) & 0x40);
    *(u8*)((u8*)arg0 + 0x7B) = (*(u8*)((u8*)arg0 + 0x7B) & 0xFF3F) | ((bit << 6) & 0xC0);
    *(u8*)((u8*)arg0 + 0x74) = (*(u8*)((u8*)arg0 + 0x74) & 0xFFFD) | ((bit << 1) & 2);
    if (func_800BF8E4() != 0) {
        func_80108658(arg0, arg1, arg2, (Prop*)arg3);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108944.s")
#else
// NONMATCHING: the two locals' spill slots are swapped (arg2 36(sp) vs 48(sp), the array 44(sp) vs 36(sp)); t-register numbers
void func_80108944(Actor* arg0, Actor* arg1) {
    s32 sp24[3];
    u32 flags;
    s32 arg2;

    arg2 = 0;
    flags = 0;
    switch (((u32)*(u8*)((u8*)arg1 + 0x7B)) >> 6) {
    case 1:
        flags = 0x10000000;
        break;
    case 2:
        flags = 0x20000000;
        break;
    case 3:
        flags = 0x30000000;
        break;
    }
    if ((s32)(*(u32*)((u8*)arg1 + 0x74) << 25) < 0) {
        flags |= 0x2000;
    }
    if ((s32)(*(u32*)((u8*)arg1 + 0x78) << 30) < 0) {
        *(u8*)((u8*)arg0 + 0x7B) |= 2;
        _subaddiefade_entrypoint_9(arg1, sp24);
        _subaddiefade_entrypoint_11(arg0, sp24);
    }
    if ((s16)*(u16*)((u8*)arg1 + 0x96) < 0) {
        arg2 = 0x80080000;
    }
    func_80108658(arg0, (s32)flags, arg2, NULL);
}
#endif

typedef struct {
    f32 v[3];
    f32 rot;
} Vec3fStruct1EE1510;

void func_80108A8C(s32, Vec3fStruct1EE1510, s32);

void func_80108A30(s32 arg0, s32* arg1, f32 arg2, s32 arg3) {
    _chbaddiesetup_entrypoint_6((s32*)func_80108A8C, arg0, arg1[0], arg1[1], arg1[2], *(u32*)&arg2, (Unk80132ED0*)arg3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108A8C.s")
#else
// NONMATCHING: frame 24 vs 48 and incoming struct words homed at 28/32/36 vs 52/56/60; rot reloaded from the stack arg instead of spilled; nop in the call delay slot
void func_80108A8C(s32 arg0, Vec3fStruct1EE1510 arg1, s32 arg2) {
    Actor* actor;

    actor = func_80108474(arg0, arg1.v, (s32)arg1.rot);
    if (actor != 0) {
        actor->rotation[1] = arg1.rot;
        actor->unk74_7 = arg2;
    }
}
#endif

void _chbaddiesetup_entrypoint_3(void*, Unk80132ED0*, s32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108B04.s")
#else
// NONMATCHING: argument spilled to 24(sp) and reloaded before the field load; sw ra scheduling; temp numbering
void func_80108B04(Actor *arg0, u32 arg1) {
    Unk80132ED0 *p;

    p = arg0->unk0;
    _chbaddiesetup_entrypoint_3((void *)func_80108B44, p, (s32)arg1, ((u32)*(u16 *)((u8 *)p + 0x12)) >> 1);
}
#endif

void func_80108B44(Unk80132ED0* arg0, s32 arg1, s32 arg2) {
    if (arg2 == arg0->unk12_1) {
        if (func_801069A4(arg0)) {
            func_8010114C(arg0, 0x3D, arg1);
        }
    }
}

void func_80108B8C(Unk80132ED0* arg0, s32 arg1, s32 arg2) {
    if (arg2 == arg0->unk12_1) {
        if (func_801069A4(arg0)) {
            func_8010114C(arg0, 0x59, arg1);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108BD4.s")
#else
// NONMATCHING: argument spilled to 24(sp) and reloaded before the field load; sw ra scheduling; temp numbering
void func_80108BD4(Actor *arg0, u32 arg1) {
    Unk80132ED0 *p;

    p = arg0->unk0;
    _chbaddiesetup_entrypoint_3((void *)func_80108B8C, p, (s32)arg1, ((u32)*(u16 *)((u8 *)p + 0x12)) >> 1);
}
#endif

typedef struct {
    u8 pad0[0x20];
    u16 unk20;
} LocalActorData1EE1510;

void func_80108C14(void) {
    s32 sp2C;
    Actor* actor;
    LocalActorData1EE1510* data;

    for (actor = actorList_getLast(&sp2C); actor != NULL; actor = actorList_getNext(&sp2C)) {
        data = (LocalActorData1EE1510*)actor_getActorData(actor);
        if (data->unk20 != 0) {
            if (flag_getValue(data->unk20)) {
                actor_mark_delete(actor);
                func_800819B4(actor->pointerToSyscallEntry);
            }
        }
    }
}

Actor* func_80108C90(PropId prop, s32* coords, u32 arg2, Prop* arg3)
{
	ActorData* (*temp_v0_2)(void);
	ActorData* actorData;
	temp_v0_2 = (ActorData * (*)(void))_gemarkersDll_entrypoint_0(prop);
	if (temp_v0_2 == NULL)
	{
		return NULL;
	}
	actorData = temp_v0_2();
	return actorData->unk38_func(coords, arg2, actorData, temp_v0_2, arg3);
}

typedef struct {
    s16 pos[2];
    u32 unk4;
    u8 pad8[8];
    u32 unk10;
} LocalProp1EE1510;

s16* _gccubesearch_entrypoint_17(s32, s16**);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108CF4.s")
#else
// NONMATCHING: frame 48 vs 40 and flag slot 36(sp) vs 32(sp); loop value re-materialised once instead of twice; register choices and delay-slot filling
Prop* func_80108CF4(PropId arg0) {
    s32 sp20;
    LocalProp1EE1510* p;
    LocalProp1EE1510* q;
    Prop* ret;

    p = (LocalProp1EE1510*)_gccubesearch_entrypoint_17(arg0, NULL);
    sp20 = 1;
    ret = NULL;
    if (p != NULL) {
        if ((p->unk10 << 11) >> 21 != 0) {
            sp20 = 0;
            q = (LocalProp1EE1510*)((p->unk10 << 11) >> 21);
            do {
                p = (LocalProp1EE1510*)_gccubesearch_entrypoint_17((s32)q, NULL);
                if (p == NULL) {
                    break;
                }
                if ((p->unk4 & 1) != 1) {
                    break;
                }
                q = (LocalProp1EE1510*)((p->unk10 << 11) >> 21);
            } while (q != 0);
        }
    }
    if (sp20 == 1 || p == NULL) {
        ret = NULL;
    } else {
        ret = (Prop*)p;
        if ((p->unk4 & 1) == 1) {
            ret = NULL;
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE1510/func_80108DC0.s")
#else
// NONMATCHING: local stack slots only (sp38 at 68 vs 56, sp2C at 56 vs 44, the spilled arg1 at 48 vs 72); t/f-register numbers
void _gspropctrl_entrypoint_9(Prop*, s32*);
s32 _glsplinefind_entrypoint_4(s32*, s32*);
s32 _glsplinefind_entrypoint_2(s32*);
f32 func_800C82CC(void*, f32*);

Actor* func_80108DC0(s32 arg0, s32* arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp38[3];
    f32 sp2C[3];
    Actor* actor;
    s32 idx;
    Prop* prop;
    void* spline;
    s16 bits;

    actor = func_80108C90(arg0, arg1, (u32)arg2, (Prop*)arg5);
    if (actor != NULL) {
        prop = func_80108CF4(arg3);
        if (prop != NULL) {
            _gspropctrl_entrypoint_9(prop, sp38);
            idx = _glsplinefind_entrypoint_4(arg1, sp38);
        } else {
            idx = _glsplinefind_entrypoint_2(arg1);
        }
        if (idx >= 0) {
            spline = func_8010556C(actor);
            bits = *(s16*)((u8*)spline + 2);
            *(s16*)((u8*)spline + 2) = (bits & 0xF801) | ((idx << 1) & 0x7FE);
            sp2C[0] = (f32)arg1[0];
            sp2C[1] = (f32)arg1[1];
            sp2C[2] = (f32)arg1[2];
            *(f32*)((u8*)spline + 0xC) = func_800C82CC(func_800D7520(idx), sp2C);
            *(u8*)((u8*)actor + 0x77) |= 0x10;
        }
    }
    return actor;
}
#endif
