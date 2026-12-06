#include "ch/masterjiggy.h"

extern s16 D_80801620_chmasterjiggy[][2];
extern ActorData D_8080164C_chmasterjiggy;
extern ActorData D_808016F8_chmasterjiggy;
extern s32 B_808017F0_chmasterjiggy;
extern s32 _chmasterjiggy_entrypoint_2;
s32 _sujiggy_entrypoint_13(void);
s32 _sujiggy_entrypoint_14(void);
s32 _sujiggy_entrypoint_17(void);
s32 _sujiggy_entrypoint_21(void);
s32 _sujiggy_entrypoint_0(void);
void func_80800744_chmasterjiggy(Actor*, s32, s32);
void func_80800704_chmasterjiggy(Actor*, s32, s32);
s32 func_808001D0_chmasterjiggy(Actor*, s32);
void func_80800220_chmasterjiggy(Actor*, s32);
void func_80800E58_chmasterjiggy(Actor*, s32);
void _subaddieaudioloop_entrypoint_1(Actor*, s32);

ActorData* chmasterjiggy_entrypoint_0()
{
    return &D_8080164C_chmasterjiggy;
}
void func_8080000C_chmasterjiggy(Actor* arg0)
{
    Prop* temp_v0;

    temp_v0 = _gccubesearch_entrypoint_0(3, arg0);
    if (temp_v0 != NULL) {
        _gspropctrl_entrypoint_11(temp_v0, (f32*)&arg0->actorData);
    } else {
        ml_vec3f_assign_value((f32*)&arg0->actorData, 1650.0f, 200.0f, 0.0f);
    }
    temp_v0 = _gccubesearch_entrypoint_0(4, arg0);
    if (temp_v0 != NULL) {
        _gspropctrl_entrypoint_11(temp_v0, (f32*)&arg0->actorData[4]);
    } else {
        ml_vec3f_assign_value((f32*)&arg0->actorData[4], 0.0f, 150.0f, 0.0f);
    }
    if ((_glcutDll_entrypoint_20() != 0) || (func_800A9C98() != 0)) {
        func_80800220_chmasterjiggy(arg0, 9);
    } else if (_sujiggy_entrypoint_13() != 0) {
        switch (_sujiggy_entrypoint_14()) {
        case 0:
            func_808001D0_chmasterjiggy(arg0, 3);
            break;
        case 1:
            func_80800220_chmasterjiggy(arg0, 5);
            break;
        case 2:
            func_808001D0_chmasterjiggy(arg0, 9);
            break;
        case 3:
            func_80800220_chmasterjiggy(arg0, 1);
            break;
        }
    } else if (flag_getValue(FLAG_35B_FTT_CS_JIGGYWIGGY) == 0) {
        func_80800220_chmasterjiggy(arg0, 2);
    } else if (_sujiggy_entrypoint_17() == 0) {
        func_80800220_chmasterjiggy(arg0, 8);
    }
    func_800FE734(0);
}

void func_808001A8_chmasterjiggy(s32 arg0) 
{
}
void func_808001B0_chmasterjiggy(s32 arg0)
{
    _sujiggy_entrypoint_8();
}

s32 func_808001D0_chmasterjiggy(Actor* arg0, s32 arg1)
{
   return _subaddiedialog_entrypoint_11(arg0->unk0, D_80801620_chmasterjiggy[arg1][0], D_80801620_chmasterjiggy[arg1][1], arg0->position, 0x97U);
}

void func_80800220_chmasterjiggy(Actor* arg0, s32 arg1)
{
    f32 sp24[3];

    func_80102424(arg0, arg1);
    switch (arg1)
    {
    case 2:
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F938(1);
        func_8008F990((s32)&arg0->actorData[4], 500.0f);
        _capod_entrypoint_13(arg0->unk0, NULL, 0x11U, 0x60U);
        return;
    case 3:
        func_800C0658();
        func_8008F8B0();
        func_8008F904(func_8010D5DC, (s32)arg0->unk0);
        func_8008F9F8((f32*)arg0->actorData, 300.0f);
        func_8008F938(0);
        func_80090658(1);
        return;
    case 4:
        func_800DBEFC(func_800BEC10(), 4, sp24);
        func_80090734(4, sp24);
        arg0->unk58 = 1.0f;
        return;
    case 5:
        func_80108A30(0x4B1, &B_808017F0_chmasterjiggy, 0.0f, 0x32);
        ((f32*)&arg0->actorData)[7] = 1.0f;
        return;
    case 9:
        func_80101EE4(arg0, 0.8f);
    default:
        return;
    }
}

int func_80800374_chmasterjiggy(Actor* arg0)
{
    f32 sp1C[3];

    activePlayer_getCoords(sp1C);
    return sp1C[0] >= 1576.0f && activePlayer_getTransformation() == TRANSFORM_1_BK;
}

int func_808003D4_chmasterjiggy(s32 arg0)
{
    return func_80090080() && func_80016B30(0U, 1U) == 1;
}

void func_80800414_chmasterjiggy(Actor* arg0)
{
    if (func_80800374_chmasterjiggy(arg0) != 0)
    {
        if ((flag_getValue(FLAG_533_UNK) == 0) && (func_808001D0_chmasterjiggy(arg0, 3) != 0))
        {
            flag_setValueTrue(FLAG_533_UNK);
        }
        if (func_808003D4_chmasterjiggy(arg0) != 0)
        {
            func_80800220_chmasterjiggy(arg0, 3);
        }
    }
}

void func_8080047C_chmasterjiggy(s32 arg0)
{
    if ((func_800C0638() == 0) && (flag_getValue(FLAG5_D4E_UNK) == 0) && (_glcutDll_entrypoint_20() == 0))
    {
        func_800D2498(0x10EU, func_800D035C(1), 0U);
        func_800D2498(0x106U, _sujiggy_entrypoint_2(_sujiggy_entrypoint_0()), 0U);
    }
}

void func_808004FC_chmasterjiggy(Actor* actor)
{

    func_8008FB10(actor->position, 200.0f, 0.0f, 100.0f);
    switch (actor->unk70_10)
    {
    case 1:
        if (_subaddiedialog_entrypoint_6(actor->position, (s32)actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            if (_sujiggy_entrypoint_21() != 0)
            {
                func_808001D0_chmasterjiggy(actor, 8);
            }
            else
            {
                func_808001D0_chmasterjiggy(actor, 1);
            }
        }
        else
        {
            func_80800414_chmasterjiggy((s32)actor);
        }
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 2:
    case 3:
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 4:
        if ((func_800C0638() == 0) && (timer_reachedZero(&actor->unk58) != 0))
        {
            func_808001B0_chmasterjiggy((s32)actor);
        }
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 5:
        if (timer_reachedZero_dupe((f32*)&actor->actorData[7]) != 0)
        {
            func_80800220_chmasterjiggy(actor, 6);
            return;
        }
    default:
        return;
    case 6:
        if (func_80101DDC(actor) != 0)
        {
            func_80800220_chmasterjiggy(actor, 7);
            return;
        }
        break;
    case 8:
        if ((func_80800374_chmasterjiggy((s32)actor) != 0) && (func_808003D4_chmasterjiggy((s32)actor) != 0))
        {
            func_808001D0_chmasterjiggy(actor, 5);
        }
        else if (_subaddiedialog_entrypoint_6(actor->position, actor->rotation[1], 0x190U, 0x3CU, 6) != 0)
        {
            func_808001D0_chmasterjiggy(actor, 2);
        }
        func_8080047C_chmasterjiggy((s32)actor);
        return;
    case 9:
    case 10:
        if (func_80101DDC(actor) != 0)
        {
            func_80800220_chmasterjiggy(actor, actor->unk70_10 + 1);
        }
        break;
    }
}

void func_80800704_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    _capod_entrypoint_14();
    _capod_entrypoint_13(arg0->unk0, 0, arg2, 0x2030);
}

void func_80800744_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x14F6:
            _capod_entrypoint_14();
            flag_setValueTrue(FLAG_35B_FTT_CS_JIGGYWIGGY);
            func_80800220_chmasterjiggy(arg0, 1);
            return;
        case 0x14FC:
        case 0x155B:
        case 0x155C:
        case 0x155D:
        case 0x155E:
            func_80800220_chmasterjiggy(arg0, 1);
            return;
        case 0x1511:
            func_80800220_chmasterjiggy(arg0, 8);
            return;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_808007F0_chmasterjiggy.s")
#else
// NONMATCHING: case 0x30: original keeps a dead compare of arg2 with 0x14F7/0x14F8 (no effect); beql delay slot; a1/a2 load order for func_80800744; jump table in .rodata
s32 func_808007F0_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 x;

    switch (arg1) {
    case 0x2E:
        func_80800744_chmasterjiggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x2F:
        func_80800704_chmasterjiggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0xB:
        return 3;
    case 0x32:
        if (arg0->unk70_10 == 3) {
            func_80800220_chmasterjiggy(arg0, 4);
        } else {
            func_808001D0_chmasterjiggy(arg0, 0);
        }
        return 1;
    case 0x31:
        func_80800220_chmasterjiggy(arg0, 8);
        if (_sujiggy_entrypoint_21()) {
            func_808001D0_chmasterjiggy(arg0, 7);
            return 1;
        }
        func_808001D0_chmasterjiggy(arg0, _sujiggy_entrypoint_17() ? 4 : 5);
        return 1;
    case 0x30:
        x = ((s16*)&arg2)[0];
        if (x == 0x14F7 || x == 0x14F8) {
            x = 0;
        }
        return _sujiggy_entrypoint_0() + 1;
    case 0x95:
        return 1;
    default:
        return 0;
    }
}
#endif


ActorData* chmasterjiggy_entrypoint_1()
{
    return &D_808016F8_chmasterjiggy;
}

void func_8080095C_chmasterjiggy(Actor* actor)
{
    actor->scale = 1.0f;
}

extern u32 D_80801740_chmasterjiggy[];
extern s32 D_80801750_chmasterjiggy[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_8080096C_chmasterjiggy.s")
#else
// NONMATCHING: pos spill slot sp+0x28 vs sp+0x2C; 5000.0f from .rodata instead of R_ label
void func_8080096C_chmasterjiggy(Actor* arg0)
{
    f32* pos;
    s32 flag;

    pos = arg0->position;
    flag = arg0->unk64_20 != 0;
    if (flag) {
        flag = 0;
        if (0.0f < ((f32*)&arg0->actorData)[0]) {
            flag = 1;
        }
    }
    _subaddieaudioloop_entrypoint_4(arg0, pos, flag, D_80801740_chmasterjiggy);
    _subaddieaudioloop_entrypoint_1(arg0, (s32)ml_mapNormal_f(((f32*)&arg0->actorData)[0], 5000.0f, 13000.0f));
    *(u8*)((u8*)arg0 + 0x24) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x24), pos, ((f32*)&arg0->actorData)[0] > 0.0f, D_80801750_chmasterjiggy, 0);
}
#endif

extern s32 D_808016B0_chmasterjiggy[];
extern s32 D_80801760_chmasterjiggy[];
extern s32 D_80801770_chmasterjiggy[];
extern s32 D_808016E8_chmasterjiggy[];
void _sujiggy_entrypoint_15(s32, s32);
void func_808010E4_chmasterjiggy(Actor*);
void func_80801448_chmasterjiggy(Actor*);
void func_80801488_chmasterjiggy(Actor*);
void func_8080096C_chmasterjiggy(Actor*);

void func_80800A40_chmasterjiggy(Actor* arg0)
{
    f32 dt;
    s32 flag;

    dt = time_getDelta();
    flag = 0;
    if (((f32*)&arg0->actorData)[2] < 1.0f) {
        ((f32*)&arg0->actorData)[2] += dt * ((f32*)&arg0->actorData)[4];
        if (((f32*)&arg0->actorData)[2] >= 1.0f) {
            ((f32*)&arg0->actorData)[2] = 1.0f;
            flag = 1;
        }
    }
    func_808010E4_chmasterjiggy(arg0);
    func_80801448_chmasterjiggy(arg0);
    func_80801488_chmasterjiggy(arg0);
    func_8080096C_chmasterjiggy(arg0);
    switch (arg0->unk70_10) {
    case 2:
        if (timer_reachedZero_dupe((f32*)&arg0->actorData[7])) {
            func_80800E58_chmasterjiggy(arg0, 3);
        }
        break;
    case 3:
        ((f32*)&arg0->actorData)[0] = func_800F3780(((f32*)&arg0->actorData)[2], D_808016B0_chmasterjiggy, 7);
        if (flag) {
            func_80800E58_chmasterjiggy(arg0, 4);
        }
        break;
    case 4:
        ((f32*)&arg0->actorData)[0] = func_800F3780(((f32*)&arg0->actorData)[2], D_80801760_chmasterjiggy, 2);
        func_80018820(0, 0.75f, 0.5f);
        if (flag) {
            func_808001D0_chmasterjiggy(arg0, 6);
        }
        break;
    case 5:
        ((f32*)&arg0->actorData)[1] = func_800F3780(((f32*)&arg0->actorData)[2], D_80801770_chmasterjiggy, 4);
        if (flag) {
            _capod_entrypoint_14();
            _sujiggy_entrypoint_15(_sujiggy_entrypoint_0() - 1, 1);
        }
        break;
    case 6:
        ((f32*)&arg0->actorData)[0] = ((f32*)&arg0->actorData)[1] = func_800F3780(((f32*)&arg0->actorData)[2], D_808016E8_chmasterjiggy, 2);
        break;
    }
}

extern s32 _sufade_entrypoint_0(s32, void*);
extern s32 D_80801790_chmasterjiggy;

void func_80800C08_chmasterjiggy(Actor* arg0, s32 arg1)
{
    Vec3f sp3C;
    f32 sp38;
    f32 sp2C[3];
    f32 temp_f0;
    f32 temp_f2;

    func_800E3A58(&sp3C);
    arg0->rotation[1] = sp3C.f[1];
    arg0->alpha = ((f32*)&arg0->actorData)[0] * 255.0f;
    if (arg0->unk64_20) {
        func_80101870(arg0, (void*)arg1);
    }
    temp_f0 = *(f32*)((u8*)arg0 + 0x1C);
    if (temp_f0 > 0.0f) {
        _sufade_entrypoint_0((s32)(temp_f0 * 255.0f), &D_80801790_chmasterjiggy);
    }
    if ((((f32*)&arg0->actorData)[0] > 0.0f) && arg0->unk64_20) {
        func_800E3980(sp2C);
        if (func_800F1E6C(arg0->position, sp2C, &sp38) != 0) {
            temp_f2 = mlAbsF(func_800F1DCC(sp38, sp3C.f[1])) / 25.0f;
            if (temp_f2 < 1.0f) {
                _sufade_entrypoint_0((s32)(((f32*)&arg0->actorData)[0] * ((1.0f - temp_f2) * 100.0f)), &D_80801790_chmasterjiggy);
            }
        }
    }
}

void func_80800DDC_chmasterjiggy(Actor* arg0)
{
    if (arg0->actorData[5] != 0) {
        func_800B5450(arg0->actorData[5]);
        arg0->actorData[5] = 0;
    }
    if (arg0->actorData[6] != 0) {
        func_800E1720(arg0->actorData[6] - 1);
        arg0->actorData[6] = 0;
    }
    if (*(u8*)((u8*)arg0 + 0x24) != 0) {
        *(u8*)((u8*)arg0 + 0x24) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x24));
    }
    arg0->unk54 = 0.0f;
}

extern f32 D_80801690_chmasterjiggy[];
void func_800189A8(s32, s32[], s32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_80800E58_chmasterjiggy.s")
#else
// NONMATCHING: temp register numbers (t2/t3 vs t3/t4 ...) in the 0x65 byte ops; jump table in .rodata
void func_80800E58_chmasterjiggy(Actor* arg0, s32 arg1)
{
    f32 f;

    func_80101FDC(arg0, arg1);
    ((f32*)&arg0->actorData)[2] = 0.0f;
    if (arg1 > 0) {
        f = D_80801690_chmasterjiggy[arg1];
        if (f > 0.0f) {
            ((f32*)&arg0->actorData)[4] = 1.0f / f;
        } else {
            ((f32*)&arg0->actorData)[4] = 0.0f;
        }
    }
    switch (arg1) {
    case 2:
        _capod_entrypoint_13(arg0->unk0, NULL, 9, 0x6030);
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
        ((f32*)&arg0->actorData)[7] = 7.5f;
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
        func_800189A8(0, D_808016B0_chmasterjiggy, 7, f, 2.0f);
        arg0->unk54 = 0.0f;
        break;
    case 4:
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        func_800FC660(0x1C);
        break;
    case 5:
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        break;
    case 6:
        _capod_entrypoint_13(arg0->unk0, NULL, 0x17, 0x2030);
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        func_800189A8(0, D_808016E8_chmasterjiggy, 2, f, 2.0f);
        func_800FCAE0(0x1C, 0, 0x1BC);
        break;
    case 7:
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
        event_sendToActorsOfType(0x1E1, 0x31, 0);
        actor_mark_delete(arg0);
        _subaddieaudioloop_entrypoint_2(arg0);
        func_800FC74C(0x1C);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_80801030_chmasterjiggy.s")
#else
// NONMATCHING: original has default as separate block (b; move v0,zero) plus a dead li v0,1; here default is filled into bne delay slot
s32 func_80801030_chmasterjiggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x95:
        if (arg0->unk70_10 == 1) {
            func_80800E58_chmasterjiggy(arg0, 2);
        } else {
            func_80800E58_chmasterjiggy(arg0, 6);
        }
        return 1;
    case 0x2E:
        func_80800E58_chmasterjiggy(arg0, 5);
        return 1;
    case 0xB:
        if (arg2 == 0x17) {
            _capod_entrypoint_14();
            func_80800E58_chmasterjiggy(arg0, 7);
            return 4;
        }
        return 3;
    default:
        return 0;
    }
}
#endif

extern f32 D_808017E0_chmasterjiggy[3];
extern s32 D_8080179C_chmasterjiggy[];
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_808010E4_chmasterjiggy.s")
#else
// NONMATCHING: register choice ($v1 vs $a0), one instruction hoisted before a branch, one extra move
void func_808010E4_chmasterjiggy(Actor* arg0)
{
    f32 sp2C[3];

    if (((f32*)&arg0->actorData)[0] > 0.0f) {
        if (arg0->unk64_20) {
            if (arg0->actorData[5] == 0) {
                ml_vec3f_sum(sp2C, arg0->position, D_808017E0_chmasterjiggy);
                arg0->actorData[5] = func_800B53A4(0x32);
                func_800B5534(arg0->actorData[5]);
                arg0->actorData[5] = func_800BABB8(arg0->actorData[5], arg0->position, sp2C, 1.0f, D_8080179C_chmasterjiggy);
            }
            func_800BA22C(arg0->actorData[5], 4);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/chmasterjiggy_entrypoint_2.s")
#else
// NONMATCHING: float-register allocation, one add.s operand order and loop-tail scheduling only
void chmasterjiggy_entrypoint_2(s32 arg0, u8* arg1, u8* arg2, s32 arg3, Unk80132ED0* arg4)
{
    Actor* actor;
    u8* end;

    actor = func_80106790(arg4);
    end = arg1 + arg3 * 16;
    while (arg1 < end) {
        arg2[0xC] = arg1[0xC] + (255 - arg1[0xC]) * ((f32*)&actor->actorData)[0];
        arg2[0xD] = arg1[0xC] + (255 - arg1[0xD]) * ((f32*)&actor->actorData)[0];
        arg2[0xE] = arg1[0xC] + (255 - arg1[0xE]) * ((f32*)&actor->actorData)[0];
        arg1 += 16;
        arg2 += 16;
    }
}
#endif

void func_80801448_chmasterjiggy(Actor* arg0)
{
    _glid_entrypoint_0(func_800BEA88(0), 1, &_chmasterjiggy_entrypoint_2, arg0->unk0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/masterjiggy/func_80801488_chmasterjiggy.s")
#else
// NONMATCHING: register choice ($a2/$v0 vs $v1) and one instruction hoist only
void func_80801488_chmasterjiggy(Actor* arg0)
{
    f32 temp_f0;
    s32 temp_v1;

    temp_f0 = ((f32*)&arg0->actorData)[0];
    if (0.0f < temp_f0) {
        temp_v1 = arg0->actorData[6];
        if (temp_v1 == 0) {
            arg0->actorData[6] = func_800E15CC(0, 0.0f, 1.0f) + 1;
            temp_f0 = ((f32*)&arg0->actorData)[0];
            temp_v1 = arg0->actorData[6];
        }
        func_800E13F0(temp_v1 - 1, temp_f0 * 10.0f);
    } else if (arg0->actorData[6] != 0) {
        func_800E1720(arg0->actorData[6] - 1);
        arg0->actorData[6] = 0;
    }
}
#endif
