#include "common.h"

extern s32 timer_reachedZero(f32 *);
extern void func_80101FDC(Actor *, u32);
extern void func_808000FC_chhotfloorsmoke(Actor *);
extern s32 map_getCurrent(void);

extern ActorData D_808002D0_chhotfloorsmoke;
ActorData* chhotfloorsmoke_entrypoint_0()
{
    return &D_808002D0_chhotfloorsmoke;
}

void func_8080000C_chhotfloorsmoke(Actor *arg0)
{
    s32 map;

    arg0->unk64_20 = 1;
    map = map_getCurrent();
    if (map != 0xD1) {
        if (map != 0x12B) {
            arg0->unk6C_0 = 0;
        } else {
            arg0->unk64_20 = 0;
            arg0->unk6C_0 = 2;
        }
    } else {
        arg0->unk6C_0 = 1;
    }
}

void func_80800090_chhotfloorsmoke(Actor *arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        func_808000FC_chhotfloorsmoke(arg0);
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

void func_808001E8_chhotfloorsmoke(Actor *, f32 *);

extern s32 flag_getValue(GameFlag);
extern f32 rand_fBounded(f32, f32);
extern void func_800CD08C(s32, f32 *);

void func_808000FC_chhotfloorsmoke(Actor *arg0)
{
    f32 sp34;
    f32 sp28[3];

    switch (arg0->unk6C_0) {
    case 1:
        if (flag_getValue(0x66F)) {
            sp34 = rand_fBounded(1.0f, 1.5f);
        } else {
            goto end;
        }
        break;
    case 2:
        sp34 = rand_fBounded(1.0f, 1.5f);
        break;
    default:
        sp34 = rand_fBounded(2.0f, 3.0f);
        break;
    }
    func_800CD08C(arg0->unk70_25 - 1, sp28);
    sp28[1] = arg0->position[1];
    func_808001E8_chhotfloorsmoke(arg0, sp28);
    func_80101FDC(arg0, 2);
    arg0->unk58 = sp34;
end:
    ;
}

extern s32 func_800E3E8C(s32, f32);
extern void ml_vec3f_copy(f32 *, f32 *);
extern void func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
extern s32 D_80800318_chhotfloorsmoke;
extern s32 D_80800350_chhotfloorsmoke;
extern s32 D_80800388_chhotfloorsmoke;

void func_808001E8_chhotfloorsmoke(Actor *arg0, f32 *arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    s32 *tbl;

    if (func_800E3E8C((s32)arg1, 500.0f)) {
        ml_vec3f_copy(sp34, arg1);
        sp34[1] -= 400.0f;
        ml_vec3f_copy(sp28, arg1);
        sp28[1] -= 20.0f;
        tbl = (arg0->unk6C_0 == 2) ? &D_80800350_chhotfloorsmoke : &D_80800318_chhotfloorsmoke;
        func_800BABB8(0, sp28, sp34, 1.0f, tbl);
    }
    if (arg0->unk64_20) {
        if (!flag_getValue(0x66F)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg1, &D_80800388_chhotfloorsmoke);
        }
    }
}

