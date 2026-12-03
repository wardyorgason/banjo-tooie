#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/smalltrexdoor/func_80800000_chsmalltrexdoor.s")

typedef struct {
    u8 pad0[0x1C];
    f32 timer;
} ChSmallTRexDoorLocal;

s32 timer_reachedZero_dupe(f32 *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 func_800F1DF4(f32[3], f32[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
f32 func_800F2094(f32, f32);
s32 event_sendToActor(Actor *, s32, s32);
void _chdoor_entrypoint_0(Actor *);
s32 _chdoor_entrypoint_1(Actor *, s32, s32);
s32 func_800F52B8(s32, s32);

void func_80800150_chsmalltrexdoor(Actor *arg0)
{
    f32 pos[3];
    f32 yaw;

    if (arg0->unk70_10 == 4 && timer_reachedZero_dupe(&((ChSmallTRexDoorLocal *)&arg0->actorData)->timer))
    {
        character_getCoords(character_getActiveIndex(), pos);
        yaw = func_800F1DF4(arg0->position, pos);
        if (ml_vec3f_distance(pos, arg0->position) < 400.0f)
        {
            if (func_800F2094(arg0->rotation[1] - 90.0f, yaw) > 30.0f)
            {
                event_sendToActor(arg0, 8, 0);
            }
        }
        else
        {
            event_sendToActor(arg0, 8, 0);
        }
    }
    _chdoor_entrypoint_0(arg0);
}

s32 func_80800244_chsmalltrexdoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case 0x1D:
        case 0x1E:
            if (func_800F52B8(character_getActiveIndex(), (s32)arg0->unk0) == 0x18)
            {
                ((ChSmallTRexDoorLocal *)&arg0->actorData)->timer = 4.0f;
                return _chdoor_entrypoint_1(arg0, 7, 0);
            }
            break;
    }
    return _chdoor_entrypoint_1(arg0, *(s32 *)&arg1, arg2);
}

extern ActorData D_808002E0_chsmalltrexdoor;
ActorData* chsmalltrexdoor_entrypoint_0()
{
    return &D_808002E0_chsmalltrexdoor;
}
