#include "ch/mole_training.h"
void _sumole_entrypoint_19(Actor*, s32);
s32 _sumole_entrypoint_17(Actor*, s32, s32, s32);
void func_80800270_chmole_training(Actor*);
void func_808003D4_chmole_training(Actor*);
void func_80800A48_chmole_training(Actor*);
void func_80800BA8_chmole_training(Actor*);
void func_80800C28_chmole_training(Actor*);
void func_80800C3C_chmole_training(Actor*);
extern s16 D_80800E32_chmole_training[];
extern s16 D_80800F08_chmole_training[];
extern s16 D_80800F10_chmole_training[];
extern s16 D_80800F18_chmole_training[];
extern s16 D_80800F20_chmole_training[];
extern s16 D_80800F24_chmole_training[];
extern s16 D_80800F28_chmole_training[];
extern s16 D_80800F2C_chmole_training[];
void func_808004D0_chmole_training(Actor*, OptionState*);
extern s8 D_80800E34_chmole_training[];
s32 _sumole_entrypoint_6(Actor*, s32, f32);
s32 _sumole_entrypoint_1(Actor*, s32, u32, s32);
void func_80800988_chmole_training(Actor*, u32, s32);

void func_80800000_chmole_training(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0U) != NULL)
    {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 0U);
    }
}

void func_80800034_chmole_training(Actor *arg0, GraphicsBuffers *arg1)
{
    if ((arg0->unk70_10 == 5) || (arg0->unk70_10 == 7) || (arg0->unk70_10 == 6)) {
        _gcnewoption_entrypoint_1(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800088_chmole_training.s")
#else
// NONMATCHING: temp register numbers and jump table rodata label differ
void func_80800088_chmole_training(Actor *arg0)
{
    if (arg0->unk3C != NULL)
    {
        switch (arg0->unk70_10)
        {
            case 1:
                func_80800270_chmole_training(arg0);
                break;
            case 2:
                func_808003D4_chmole_training(arg0);
                break;
            case 3:
                arg0->unk70_10 = 4;
                break;
            case 4:
                func_80800A48_chmole_training(arg0);
                break;
            case 5:
                _gcnewoption_entrypoint_0(actor_getAdditionalMem(arg0, 0));
                break;
            case 7:
                _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
                if ((D_80800E34_chmole_training[(s32)arg0->unk54 * 8] != -1) && (ability_getValue(D_80800E34_chmole_training[(s32)arg0->unk54 * 8]) == 0))
                {
                    func_80101FDC(arg0, 8);
                }
                else
                {
                    func_80101FDC(arg0, 0xA);
                }
                break;
            case 6:
                _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
                func_80101FDC(arg0, 0xB);
                break;
            case 10:
                if (_sumole_entrypoint_17(arg0, D_80800E32_chmole_training[(s32)arg0->unk54 * 4], -1, 0) != 0)
                {
                    _sumole_entrypoint_19(arg0, 0);
                    func_80101FDC(arg0, 0xC);
                }
                break;
            case 9:
                func_80800BA8_chmole_training(arg0);
                break;
            case 11:
                func_80800C28_chmole_training(arg0);
                break;
            case 12:
                func_80800C3C_chmole_training(arg0);
                break;
            case 13:
                _sumole_entrypoint_19(arg0, 0);
                arg0->unk70_10 = 0xC;
                break;
            case 8:
                break;
        }
    }
}
#endif

void func_80800270_chmole_training(Actor *arg0)
{
    switch ((u32)arg0->unk54)
    {
        case 6:
            if (flag_getValue(0x53) == 0)
            {
                if (_sumole_entrypoint_6(arg0, -1, 350.0f) != 0)
                {
                    func_80101FDC(arg0, 2);
                }
            }
            else if (activePlayer_getTransformationBit() & 0x701)
            {
                if (_sumole_entrypoint_1(arg0, -1, 0, 0) != 0)
                {
                    func_80101FDC(arg0, 2);
                }
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            if (activePlayer_getTransformationBit() & 0x701)
            {
                if (_sumole_entrypoint_1(arg0, -1, 0, 0) != 0)
                {
                    func_80101FDC(arg0, 2);
                }
            }
            break;
    }
}

void func_808003D4_chmole_training(Actor *arg0)
{
    switch ((u32)arg0->unk54)
    {
        case 6:
            if (flag_getValue(0x53) == 0)
            {
                flag_setValue(0x53, 1);
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
            _sumole_entrypoint_19(arg0, 3);
            arg0->unk70_10 = 3;
            break;
    }
}

void func_808004D0_chmole_training(Actor *arg0, OptionState *arg1)
{
    switch ((u32)arg0->unk54)
    {
        case 1:
            _gcnewoption_entrypoint_12(arg1, 0, 0xA);
            _gcnewoption_entrypoint_12(arg1, 1, 0x15);
            _gcnewoption_entrypoint_12(arg1, 2, 0x16);
            break;
        case 2:
            _gcnewoption_entrypoint_12(arg1, 0, 0xB);
            _gcnewoption_entrypoint_12(arg1, 1, 0xC);
            _gcnewoption_entrypoint_12(arg1, 2, 0x1A);
            break;
        case 4:
            _gcnewoption_entrypoint_12(arg1, 0, 0x17);
            _gcnewoption_entrypoint_12(arg1, 1, 0x18);
            _gcnewoption_entrypoint_12(arg1, 2, 0x19);
            break;
        case 0:
            _gcnewoption_entrypoint_12(arg1, 0, 0x14);
            _gcnewoption_entrypoint_12(arg1, 1, 0xD);
            break;
        case 3:
            _gcnewoption_entrypoint_12(arg1, 0, 0xE);
            _gcnewoption_entrypoint_12(arg1, 1, 0xF);
            break;
        case 7:
            _gcnewoption_entrypoint_12(arg1, 0, 0x10);
            _gcnewoption_entrypoint_12(arg1, 1, 0x11);
            break;
        case 5:
            _gcnewoption_entrypoint_12(arg1, 0, 0x12);
            _gcnewoption_entrypoint_12(arg1, 1, 0x13);
            break;
        case 6:
            break;
    }
}

void chmole_training_entrypoint_0(Unk80132ED0 *arg0, OptionState *arg1, s32 arg2, s32 arg3)
{
    Actor *actor;

    actor = func_80106790(arg0);
    switch (arg3)
    {
        case 3:
            switch ((u32)actor->unk54)
            {
                case 1:
                    actor->unk54 = D_80800F08_chmole_training[arg2];
                    break;
                case 2:
                    actor->unk54 = D_80800F10_chmole_training[arg2];
                    break;
                case 4:
                    actor->unk54 = D_80800F18_chmole_training[arg2];
                    break;
                case 0:
                    actor->unk54 = D_80800F20_chmole_training[arg2];
                    break;
                case 3:
                    actor->unk54 = D_80800F24_chmole_training[arg2];
                    break;
                case 7:
                    actor->unk54 = D_80800F28_chmole_training[arg2];
                    break;
                case 5:
                    actor->unk54 = D_80800F2C_chmole_training[arg2];
                    break;
                case 6:
                    break;
            }
            func_80101FDC(actor, 7);
            break;
        case 0:
            func_808004D0_chmole_training(actor, arg1);
            break;
        case 2:
            func_80101FDC(actor, 6);
            break;
    }
}

void func_808008E4_chmole_training(Actor *arg0, OptionState *arg1, s32 arg2)
{
    s32 i;

    _gcnewoption_entrypoint_32(arg1, (s16)(flag_getValue(0x578) ? 0xF : 0x9E));
    for (i = 0; i < arg2; i++) {
        _gcnewoption_entrypoint_31(arg1, i, (i & 1) ? 0xD : 0xC);
    }
}

extern u32 _chmole_training_entrypoint_0;

void func_80800988_chmole_training(Actor *arg0, u32 arg1, s32 arg2)
{
    OptionState *opt;

    _gcnewoption_entrypoint_4(arg0, 0, &_chmole_training_entrypoint_0, 0, 0x184A);
    opt = actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(opt, arg1);
    _gcnewoption_entrypoint_9(opt, arg2);
    _gcnewoption_entrypoint_10(opt, 0);
    func_808008E4_chmole_training(arg0, opt, arg2);
    _gcnewoption_entrypoint_14(opt, 0, 1, 3, 4.0f);
    _gcnewoption_entrypoint_11(opt);
    func_80101FDC(arg0, 5);
}

void func_80800A48_chmole_training(Actor *arg0)
{
    switch ((u32)arg0->unk54)
    {
        case 1:
            func_80800988_chmole_training(arg0, 3, 3);
            break;
        case 2:
            func_80800988_chmole_training(arg0, 3, 3);
            break;
        case 4:
            func_80800988_chmole_training(arg0, 3, 3);
            break;
        case 0:
            func_80800988_chmole_training(arg0, 2, 2);
            break;
        case 3:
            func_80800988_chmole_training(arg0, 2, 2);
            break;
        case 7:
            func_80800988_chmole_training(arg0, 2, 2);
            break;
        case 5:
            func_80800988_chmole_training(arg0, 2, 2);
            break;
        case 6:
            func_80101FDC(arg0, 4);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            func_80101FDC(arg0, 4);
            break;
        case 8:
        case 9:
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mole/_training/func_80800BA8_chmole_training.s")
#else
// NONMATCHING: register numbers and jump table rodata label differ
void func_80800BA8_chmole_training(Actor *arg0)
{
    switch ((s32)arg0->unk54)
    {
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
            arg0->unk70_10 = 4;
            arg0->unk54 = (f32)(s32)arg0->rotation[1];
            break;
        default:
            arg0->unk70_10 = 0xB;
            break;
    }
}
#endif

void func_80800C28_chmole_training(Actor *arg0)
{
    arg0->unk70_10 = 0xD;
}

void func_80800C3C_chmole_training(Actor *arg0)
{
    arg0->unk54 = (s32)arg0->rotation[1];
    arg0->unk70_10 = 1;
}

void func_80800C70_chmole_training(Actor *arg0)
{
    arg0->unk54 = (s32)arg0->rotation[1];
    _sumole_entrypoint_0(arg0, 1);
}

extern ActorData D_80800F30_chmole_training;
ActorData* chmole_training_entrypoint_1()
{
    return &D_80800F30_chmole_training;
}
