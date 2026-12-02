#include "common.h"

void func_80800000_chmumbopadstatue(s32 arg0) 
{
}
extern s32 D_808000A0_chmumbopadstatue[];
extern s32 D_8080010C_chmumbopadstatue[];

void _chexploder_entrypoint_3(void *, void *, u32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800C4AF0(f32 *, void *);

s32 func_80800008_chmumbopadstatue(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        _chexploder_entrypoint_3(this, this->position, 0xC);
        func_800BABB8(0, this->position, this->position, this->scale, D_808000A0_chmumbopadstatue);
        func_800C4AF0(this->position, D_8080010C_chmumbopadstatue);
        return 1;
    }
    return 0;
}

extern ActorData D_80800120_chmumbopadstatue;
ActorData* chmumbopadstatue_entrypoint_0()
{
    return &D_80800120_chmumbopadstatue;
}
