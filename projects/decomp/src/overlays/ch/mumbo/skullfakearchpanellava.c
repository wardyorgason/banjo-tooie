#include "common.h"

s32 map_getCurrent(void);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void actor_mark_delete(Actor *);
void ml_vec3f_clear(f32 *);
void _chexploder_entrypoint_3(void *, void *, u32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800C4AF0(f32 *, void *);
extern s32 D_80800160_chmumboskullfakearchpanellava[];
extern s32 D_808001CC_chmumboskullfakearchpanellava;

s32 func_80800000_chmumboskullfakearchpanellava(void)
{
    if (map_getCurrent() == 0x134) {
        return 0x39C;
    }
    if (map_getCurrent() == 0xEF) {
        return 0x39D;
    }
    return 0;
}

void func_80800054_chmumboskullfakearchpanellava(Actor *arg0)
{
    if (flag_getValue(func_80800000_chmumboskullfakearchpanellava())) {
        actor_mark_delete(arg0);
    }
}

s32 func_8080008C_chmumboskullfakearchpanellava(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40) {
        _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800160_chmumboskullfakearchpanellava);
        func_800C4AF0(arg0->position, &D_808001CC_chmumboskullfakearchpanellava);
        flag_setValueTrue(func_80800000_chmumboskullfakearchpanellava());
    } else {
        return 0;
    }
    return 1;
}

extern ActorData D_808001E0_chmumboskullfakearchpanellava;
ActorData* chmumboskullfakearchpanellava_entrypoint_0()
{
    return &D_808001E0_chmumboskullfakearchpanellava;
}
void func_8080012C_chmumboskullfakearchpanellava(Actor *arg0)
{
    ml_vec3f_clear(arg0->position);
}

extern ActorData D_80800228_chmumboskullfakearchpanellava;
ActorData* chmumboskullfakearchpanellava_entrypoint_1()
{
    return &D_80800228_chmumboskullfakearchpanellava;
}
