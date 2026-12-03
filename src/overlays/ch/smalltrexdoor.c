#include "common.h"

s32 character_getTransform(s32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
void func_80101FDC(Actor*, u32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
f32 func_80103EAC(Actor*);
void _chdoormake_entrypoint_2(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);

void func_80800000_chsmalltrexdoor(Actor *arg0)
{
    f32 pos[3];
    f32 out[3];

    if (character_getTransform(character_getActiveIndex()) == 0x12)
    {
        character_getCoords(character_getActiveIndex(), pos);
        if (ml_vec3f_distance(pos, arg0->position) < 500.0f)
        {
            arg0->unk64_20 = 1;
            func_80101FDC(arg0, 4);
        }
    }
    ml_vec3f_copy(pos, arg0->position);
    pos[1] += 100.0f;
    arg0->position[1] -= 100.0f;
    func_800BEF00(pos, arg0->position, out, 0);
    arg0->position[1] += func_80103EAC(arg0);
    _chdoormake_entrypoint_2(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 200.0f, 10, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_6(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 5);
}

typedef struct {
    u8 pad0[0x1C];
    f32 timer;
} ChSmallTRexDoorLocal;

s32 timer_reachedZero_dupe(f32 *);
f32 func_800F1DF4(f32[3], f32[3]);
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
