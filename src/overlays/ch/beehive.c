#include "common.h"

typedef struct {
    u8 pad0[0x78];
    u32 pad78_3 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} BeehiveActor;

typedef struct {
    u8 pad0[4];
    s16 unk4[3];
} BeehiveUnkArg;

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 _subaddiesect_entrypoint_0(Actor*, s32, u32);
s32 _subaddiesect_entrypoint_1(Actor*);
void _subaddiesect_entrypoint_2(Actor*, s32, s32);
void _subaddieaudioquick_entrypoint_0(s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _chexploder_entrypoint_3(void*, void*, u32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 func_8010114C(Unk80132ED0*, s32, s32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 func_80101E4C(Actor*, f32*);
u8 func_800C2E04(void);
void func_800C301C(s32 id, s32);
void func_800C3058(s32 id, s32);
void func_800C31DC(s32 id, f32);
void func_800C330C(s32 id, s32);
void func_800C3584(s32, f32, f32);
void func_800C35E8(s32, s32);
void func_800C3BDC(s32 id);
void func_800C3CE8(s32 id);
f32 func_80101F24(Actor *);
s32 func_801015D0(Actor*);
void func_800DF744(s32, s32);

void func_80800180_chbeehive(Actor *arg0);

extern s32 D_808002F0_chbeehive[];
extern s32 D_80800300_chbeehive[];
extern s32 D_80800320_chbeehive[];
extern f32 D_80800364_chbeehive[];

void func_80800000_chbeehive(Actor *arg0) {
    s32 temp_v0;

    ml_vec3f_copy((f32 *)&arg0->actorData[4], arg0->position);
    arg0->unk50 = arg0->rotation[1];
    temp_v0 = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[0] = temp_v0;
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    if (temp_v0 != -1) {
        _subaddiesect_entrypoint_2(arg0, temp_v0, 0);
    }
}

void func_80800078_chbeehive(Actor *arg0) {
    s32 sect;

    if (!((BeehiveActor *)arg0)->unk78_2) {
        sect = arg0->actorData[0];
        if ((sect == -1) || (_subaddiesect_entrypoint_0(arg0, sect, 0xB) != 0)) {
            func_80800180_chbeehive(arg0);
        }
    }
}

void func_808000CC_chbeehive(Actor *arg0, BeehiveUnkArg **arg1) {
    f32 sp2C[3];

    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002F0_chbeehive);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800300_chbeehive);
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80800320_chbeehive);
    if (arg0->unk3C != NULL) {
        func_8010114C(arg0->unk3C, 0x53, 0);
    }
    ml_vec3s_to_vec3f(sp2C, (*arg1)->unk4);
    sp2C[1] = arg0->position[1];
    _chexploder_entrypoint_3(arg0, sp2C, 0x2C);
}

void func_80800180_chbeehive(Actor *arg0) {
    if (!func_80101E4C(arg0, D_80800364_chbeehive)) {
        return;
    }
    {
        if (arg0->unk5F == 0) {
            arg0->unk5F = func_800C2E04();
            func_800C301C(arg0->unk5F, 0x447);
            func_800C3058(arg0->unk5F, 0x2EE0);
            func_800C35E8(arg0->unk5F, (s32)arg0->position);
            func_800C3584(arg0->unk5F, 300.0f, 1500.0f);
        }
        if (arg0->unk5F != 0) {
            func_800C3CE8(arg0->unk5F);
            func_800C31DC(arg0->unk5F, func_80101F24(arg0) + 0.5f);
            func_800C330C(arg0->unk5F, 3);
            _subaddieaudioquick_entrypoint_0(arg0->unk5F, arg0->unk70_0);
            func_800C3BDC(arg0->unk5F);
        }
    }
}

s32 func_80800268_chbeehive(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40:
            func_808000CC_chbeehive(arg0, (BeehiveUnkArg **)arg2);
            break;
        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, 1);
            break;
        case 0x90:
            break;
        default:
            return 0;
    }
    return 1;
}

extern ActorData D_80800374_chbeehive;
ActorData* chbeehive_entrypoint_0()
{
    return &D_80800374_chbeehive;
}
