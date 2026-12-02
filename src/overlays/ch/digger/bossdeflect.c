#include "common.h"

extern ActorData D_80800040_chdiggerbossdeflect;
ActorData* chdiggerbossdeflect_entrypoint_0()
{
    return &D_80800040_chdiggerbossdeflect;
}
void func_8080000C_chdiggerbossdeflect(Actor* arg0)
{
    *(s16 *)((u8 *)arg0 + 0x62) = 500;
    *(s16 *)((u8 *)arg0 + 0x6A) = 500;
    *(s16 *)((u8 *)arg0 + 0x68) = 500;
}

void func_80800020_chdiggerbossdeflect(s32 arg0) 
{
}
s32 func_80800028_chdiggerbossdeflect(Actor* arg0, s32 arg1, s32 arg2)
{
    return 0;
}
