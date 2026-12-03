#include "common.h"

extern ActorData D_80800930_chbouncycastle;
ActorData* chbouncycastle_entrypoint_0()
{
    return &D_80800930_chbouncycastle;
}
extern ActorData D_80800978_chbouncycastle;
ActorData* chbouncycastle_entrypoint_1()
{
    return &D_80800978_chbouncycastle;
}
extern ActorData D_808009C0_chbouncycastle;
ActorData* chbouncycastle_entrypoint_2()
{
    return &D_808009C0_chbouncycastle;
}
extern ActorData D_80800A08_chbouncycastle;
ActorData* chbouncycastle_entrypoint_3()
{
    return &D_80800A08_chbouncycastle;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/chbouncycastle_entrypoint_4.s")

void _glidmake_entrypoint_4(s32);
s32 _glidmake_entrypoint_5(s32, s32);
s32 func_801065A4(Actor*);
void func_8010647C(Actor*, s32);

void func_80800148_chbouncycastle(Actor* arg0) {
    s32 tmp;

    tmp = func_801065A4(arg0);
    if (tmp != 0) {
        _glidmake_entrypoint_4(tmp);
    }
    func_8010647C(arg0, _glidmake_entrypoint_5(arg0->unk0->unk14, 0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800198_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800254_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800308_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_8080045C_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_8080051C_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800670_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_808006C4_chbouncycastle.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800774_chbouncycastle.s")

void func_80800828_chbouncycastle(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bouncycastle/func_80800830_chbouncycastle.s")
