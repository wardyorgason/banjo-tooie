#include "core2/1EDAEA0.h"


void* func_800DE448(f32*, f32*, f32, f32*, s32);
f32* func_801018D8(Actor*);
f32* func_801027F4(Actor*);
s32 func_801015D0(Actor*);
f32 *func_80101918(f32);

void func_800DF470(s32);
s32 func_800D2F20(void);

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
} Local80101970;

typedef struct {
    u8 pad0[0x78];
    u32 pad78_14 : 18;
    u32 unk78_12 : 2;
    u32 unk78_9 : 3;
    u32 pad78_0 : 9;
    u32 pad7C_13 : 19;
    u32 unk7C_12 : 1;
    u32 pad7C_0 : 12;
} Local80101A50;

extern s32 D_80135A90;
extern s16 D_80135A94;
extern f32 D_801243E0[];
extern void (*D_801243E8[])(Actor *);

s32 *func_801015B0(void) {
    return &D_80135A90;
}

void func_801015BC(void) {
    D_80135A94 = 0;
}

void func_801015C8(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDAEA0/func_801015D0.s")

s32 func_801017D0(Actor* arg0)
{
    s32 temp_v0[2];

    temp_v0[0] = func_801039E4(arg0->unk0);
    return event_sendToActor(arg0, EVENT_1F_ACTOR_ONSCREEN, temp_v0[0]);
}

// the real actor_draw?
void func_80101808(Actor* arg0, s32 (*arg1)(Actor*)) {
    s32 pad[2];
    f32* sp2C;
    f32* sp28;

    func_800DF47C(arg1, arg0);
    sp28 = func_801027F4(arg0);
    sp2C = func_801018D8(arg0);
    func_800DE448(arg0->position, sp28, arg0->scale, sp2C, func_8010347C(arg0->unk0));
}

void func_80101870(Actor* arg0, void* arg1) {
    func_80101970(arg0);
    func_80101808(arg0, func_801015D0);
}

void func_801018A4(Actor *arg0, void *arg1) {
    func_80101970(arg0);
    func_80101808(arg0, func_801017D0);
}

f32 *func_801018D8(Actor *arg0) {
    f32 *ret;

    if (arg0->unk94_16) {
        ret = func_80101918(arg0->scale);
    } else {
        ret = NULL;
    }
    return ret;
}

f32 *func_80101918(f32 arg0) {
    D_801243E0[1] = -4.0f / arg0;
    return D_801243E0;
}

void func_80101934(Actor *arg0) {
    if (arg0->unk74_0) {
        D_801243E8[arg0->unk74_0](arg0);
    }
}

void func_80101970(Actor *arg0) {
    ActorData *data;
    f32 f;

    func_800DF470(arg0->unk70_20);
    data = actor_getActorData(arg0);
    f = data->unk1A;
    if (f != 0.0f) {
        func_800DF428(f);
    } else if (!(((Local80101970 *)arg0->unk0)->unk10 & 1)) {
        func_800DF428(func_800EA068(0x200) ? 29999.0f : (f32)func_800D2F20());
    }
    if (arg0->unk94_30) {
        func_800DF440(0);
    }
}

void func_80101A50(Local80101A50 *arg0) {
    if (!arg0->unk7C_12) {
        switch (arg0->unk78_12) {
            case 0:
                if (rand_f() < 0.03f) {
                    arg0->unk78_12 = 1;
                }
                break;
            case 1:
                if (arg0->unk78_9 == 3) {
                    arg0->unk78_12 = 2;
                } else {
                    arg0->unk78_9++;
                }
                break;
            case 2:
                arg0->unk78_9--;
                if (arg0->unk78_9 == 0) {
                    arg0->unk78_12 = 0;
                }
                break;
        }
    }
    func_800DF744(1, arg0->unk78_9 + 1);
    func_800DF744(2, arg0->unk78_9 + 1);
}

void func_80101BA0(s32 arg0) {
    func_800DF744(1, 4);
    func_800DF744(2, 4);
}
