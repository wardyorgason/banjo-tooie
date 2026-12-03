#include "common.h"

extern void _capod_entrypoint_22(void);
extern void _capod_entrypoint_21(s32, s32, s32, s32);
extern s32 func_800EA090(void);
extern s32 flag_getValue(GameFlag);
extern s32 event_sendToActor(Actor *, ActorEventId, s32);
extern u32 character_getActiveIndex(void);
extern void func_800F8294(s32, f32 *);
extern void func_80800370_chdiggerbossdoor(Actor *);

extern ActorData D_80800430_chdiggerbossdoor;
ActorData* chdiggerbossdoor_entrypoint_0()
{
    return &D_80800430_chdiggerbossdoor;
}
void func_8080000C_chdiggerbossdoor(Actor *arg0)
{
    *(f32 *)&arg0->actorData[4] = 0.0f;
    if (func_800EA090() == 6) {
        *(f32 *)&arg0->actorData[4] = -500.0f;
        if (flag_getValue(0x43)) {
            func_80800370_chdiggerbossdoor(arg0);
            event_sendToActor(arg0, 7, 0);
            func_800F8294(character_getActiveIndex(), arg0->position);
            _capod_entrypoint_21((s32)arg0->unk0, 0, 0x55, 0x2010);
            arg0->unk6C_0 = 1;
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_808000B0_chdiggerbossdoor.s")

void func_808002A8_chdiggerbossdoor(Actor *arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_22();
        arg0->unk6C_0 = 0;
    }
}

void func_80800370_chdiggerbossdoor(Actor *arg0);

extern Actor *func_80106790(Unk80132ED0 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_808002E8_chdiggerbossdoor.s")
#else
// NONMATCHING: only instruction ordering / branch-likely (bnel vs bne) differs
extern void func_80101FDC(Actor *, u32);
s32 func_808002E8_chdiggerbossdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 7:
            if (arg0->unk70_10 == 1) {
                func_80101FDC(arg0, 2);
                arg0->unk58 = 6.0f;
                return 1;
            }
            return 1;
        case 0x95:
            func_80800370_chdiggerbossdoor(arg0);
            return 1;
    }
    return 0;
}
#endif

extern s32 _chdiggerbossdoor_entrypoint_1;
extern s32 func_800BEA88(s32);
extern void _glid_entrypoint_0(s32, s32, void *, Unk80132ED0 *);

void func_80800370_chdiggerbossdoor(Actor *arg0)
{
    s32 temp_v0 = func_800BEA88(0);

    if (temp_v0 != 0) {
        _glid_entrypoint_0(temp_v0, 1, &_chdiggerbossdoor_entrypoint_1, arg0->unk0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/chdiggerbossdoor_entrypoint_1.s")
#else
// NONMATCHING: arg2 pointer bumped after the store instead of before (delay-slot fill)
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC];
} Unk808003B4;

extern Actor *func_80106790(Unk80132ED0 *);

void chdiggerbossdoor_entrypoint_1(Actor *arg0, Unk808003B4 *arg1, Unk808003B4 *arg2, s32 arg3, Unk80132ED0 *arg4)
{
    Unk808003B4 *end;
    s16 v;

    v = (s16)(s32)*(f32 *)&func_80106790(arg4)->actorData[4];
    end = arg1 + arg3;
    while (arg1 < end) {
        arg2->unk2 = arg1->unk2 + v;
        arg1++;
        arg2++;
    }
}
#endif
