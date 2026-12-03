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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/bossdoor/func_808000B0_chdiggerbossdoor.s")
#else
// NONMATCHING: only the stack slot `pos` is spilled to differs (0x28 vs 0x2C)
extern s32 func_800F55FC(s32);
extern s32 func_80016B30(s32, s32);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern s32 func_800F4BB8(u32, u32, s32);
extern s32 timer_reachedZero(f32 *);
extern void ml_vec3f_copy(f32 *, f32 *);
extern u32 _gcgoto_entrypoint_1(u32, u32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
extern s32 D_80800478_chdiggerbossdoor;

void func_808000B0_chdiggerbossdoor(Actor *arg0)
{
    s32 var_s1;
    s32 charIdx;
    f32 sp34[3];
    f32 *pos;

    var_s1 = 0;
    charIdx = character_getActiveIndex();
    switch (arg0->unk70_10) {
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            if (flag_getValue(0x43)) {
                _capod_entrypoint_22();
                arg0->unk6C_0 = 0;
            }
            func_80101FDC(arg0, 3);
        } else {
            var_s1 = 1;
        }
        *(f32 *)&arg0->actorData[4] = func_800F12D4(arg0->unk58, 0.0f, 6.0f, 0.0f, -500.0f);
        pos = arg0->position;
        ml_vec3f_copy(sp34, arg0->position);
        sp34[1] += *(f32 *)&arg0->actorData[4];
        func_800F8294(charIdx, sp34);
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58)) {
            _gcgoto_entrypoint_1(0x15D, 5);
            func_80101FDC(arg0, 1);
        } else {
            var_s1 = 1;
        }
        *(f32 *)&arg0->actorData[4] = func_800F12D4(arg0->unk58, 0.0f, 6.0f, -500.0f, 0.0f);
        pos = arg0->position;
        break;
    case 3:
        if (func_800F55FC(charIdx) & 0x10000000) {
            if (func_80016B30(0, 1) == 1) {
                if (func_800F4BB8(charIdx, -1, 0)) {
                    _capod_entrypoint_21((s32)arg0->unk0, 0, 0x54, 0x10);
                    func_80101FDC(arg0, 4);
                    arg0->unk6C_0 = 1;
                    arg0->unk58 = 6.0f;
                }
            }
        }
        pos = arg0->position;
        break;
    default:
        pos = arg0->position;
        break;
    }
    _subaddieaudioloop_entrypoint_4(arg0, pos, var_s1, &D_80800478_chdiggerbossdoor);
    func_80800370_chdiggerbossdoor(arg0);
}
#endif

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
