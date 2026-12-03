#include "ch/usefeather.h"

extern ActorData D_80800364_chusefeather;
extern ActorData D_808003AC_chusefeather;

void ml_translateAngleDist(f32 *, f32, f32);
f32 rand_f(void);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, s32);
void func_800BA75C(s32, f32 *);
void func_800BABA0(s32, f32);
f32 time_getDelta(void);
void actor_mark_delete(Actor *);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void _subaddiefade_entrypoint_1(Actor *, s32);
extern s32 D_80800340_chusefeather[];

void func_80800000_chusefeather(Actor *arg0) {
    s32 i;
    s32 h;
    f32 pos[3];
    f32 r;

    ml_translateAngleDist(arg0->position, arg0->rotation[1], ((f32 *)arg0->actorData)[3]);
    if (-100.0f < ((f32 *)arg0->actorData)[1]) {
        ((f32 *)arg0->actorData)[1] -= 3.5f;
    }
    if (-16000.0f < arg0->position[1]) {
        arg0->position[1] += ((f32 *)arg0->actorData)[1];
    }
    if (0.5f < arg0->unk58) {
        for (i = 0; i < 3; i++) {
            r = rand_f();
            pos[i] = arg0->position[i] + (r + r) * 25.0f - ((i == 1) ? 0 : 25);
        }
        h = func_800BABB8(0, pos, NULL, 1.0f, D_80800340_chusefeather);
        func_800BA3FC(h, (arg0->unk6C_9 == 0x26A) ? 0x9E4 : 0x9E2);
        func_800BA75C(h, pos);
        func_800BABA0(h, 0.25f);
    }
    arg0->unk58 -= time_getDelta();
    if (arg0->unk58 < 0) {
        actor_mark_delete(arg0);
        return;
    }
    h = ml_map_f(arg0->unk58, 0.0f, 0.3f, 0.0f, 255.0f);
    _subaddiefade_entrypoint_1(arg0, h);
    if (h == 0) {
        actor_mark_delete(arg0);
    }
}

void character_getCoords(s32, f32[3]);
f32 func_800F5F24(u32);
Actor *func_80108474(u32, f32 *, s32);
void func_80102FDC(Actor *, f32);
s32 func_800D3948();
void _chbaddiesetup_entrypoint_2(s32 *, Unk80132ED0 *, s32);
extern s32 _chusefeather_entrypoint_0;

void chusefeather_entrypoint_0(s32 arg0, s32 arg1) {
    Actor *actor;
    f32 pos[3];

    character_getCoords(arg0, pos);
    actor = func_80108474(arg1, pos, (s32)(func_800F5F24(arg0) + ((0.5f < rand_f()) ? 30 : -30)));
    func_80102FDC(actor, 0.45f);
    ((f32 *)actor->actorData)[3] = 22.0f;
    ((f32 *)actor->actorData)[1] = 48.0f;
    actor->unk58 = 1.2f;
}

void chusefeather_entrypoint_1(s32 arg0, s32 arg1) {
    if (!func_800D3948()) {
        _chbaddiesetup_entrypoint_2(&_chusefeather_entrypoint_0, (Unk80132ED0 *)arg0, (arg1 == 0) ? 0x26A : 0x26B);
    }
}

ActorData* chusefeather_entrypoint_2()
{
    return &D_80800364_chusefeather;
}

ActorData* chusefeather_entrypoint_3()
{
    return &D_808003AC_chusefeather;
}
