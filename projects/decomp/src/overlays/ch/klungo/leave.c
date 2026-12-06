#include "common.h"

extern ActorData D_80800130_chklungoleave;
ActorData* chklungoleave_entrypoint_0()
{
    return &D_80800130_chklungoleave;
}
void func_80105A9C(Actor *, f32);
void func_80105BAC(Actor *);
void func_80105230(s32, void *);
void func_808000F0_chklungoleave(s32 arg0);
s32 _glcutDll_entrypoint_19(u32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void actor_mark_delete(Actor *);
extern s32 D_80800178_chklungoleave;

void func_8080000C_chklungoleave(Actor *arg0)
{
    func_80105A9C(arg0, 300.0f);
    func_80105BAC(arg0);
}

void func_80800038_chklungoleave(s32 arg0)
{
    func_80105834();
    func_808000F0_chklungoleave(arg0);
}
s32 func_80800060_chklungoleave(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        if (_glcutDll_entrypoint_19(0x5B)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x162E, 0x44, arg0->position, 0xAB);
            _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x2911);
        } else {
            actor_mark_delete(arg0);
        }
    } else {
        return 0;
    }
    return 1;
}

void func_808000F0_chklungoleave(s32 arg0)
{
    func_80105230(arg0, &D_80800178_chklungoleave);
}
