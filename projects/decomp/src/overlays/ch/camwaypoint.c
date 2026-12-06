#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
} ChCamWaypointLocal;

#define LOCAL(actor) ((ChCamWaypointLocal *)&(actor)->actorData)

extern s32 func_8008FFE8(void);
extern s32 func_8010FAE4(s32);
extern s32 func_80110014(s32);
extern s32 func_801107F0(s32, f32 *);
extern s32 _ncbawaypoint_entrypoint_2(s32, f32 *, f32 *, f32);
extern void activePlayer_getCoords(f32 *);
extern s32 position_isWithinRangeOf(f32 *, f32, f32 *);

extern ActorData D_80800130_chcamwaypoint;
ActorData* chcamwaypoint_entrypoint_0()
{
    return &D_80800130_chcamwaypoint;
}
void func_8080000C_chcamwaypoint(Actor *arg0) {
    func_800EEBF0(LOCAL(arg0)->unk0, arg0->rotation, 1.0f);
    LOCAL(arg0)->unkC = ml_vec3f_dot_product(arg0->position, LOCAL(arg0)->unk0);
}

void func_8080005C_chcamwaypoint(Actor *arg0) {
    s32 sp34;
    s32 sp30;
    f32 sp2C;
    f32 sp20[3];

    sp30 = func_8008FFE8();
    if (func_8010FAE4(sp30) != 2) {
        return;
    }
    sp34 = func_80110014(sp30);
    sp2C = (s32)(arg0->unk74_7 * 10);
    activePlayer_getCoords(sp20);
    if (position_isWithinRangeOf(arg0->position, sp2C, sp20) == 0) {
        func_801107F0(sp34, sp20);
        if (position_isWithinRangeOf(arg0->position, sp2C, sp20) == 0) {
            return;
        }
    }
    _ncbawaypoint_entrypoint_2(sp34, arg0->position, LOCAL(arg0)->unk0, LOCAL(arg0)->unkC);
}
