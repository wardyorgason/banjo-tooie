#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x78 - 0x34];
    u32 pad78_26 : 26;
    u32 unk78_5 : 1;
    u32 pad78_0 : 5;
    u8 unk79;
} ChHoneyLocal;

f32 time_getDelta(void);
s32 activePlayer_getCurrentHealth();
s32 activePlayer_getMaxHealth();
void func_8008FC70(s32);
s32 rand_iBounded(s32, s32);
void func_80800870_chhoney(Actor *, s32);
s32 func_8001211C(void);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 flag_getValue(GameFlag);
s32 actor_setCollision(Actor *, s32);
f32 func_80800000_chhoney(Actor *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800000_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_808000C4_chhoney.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800244_chhoney.s")
#else
// NONMATCHING: instruction scheduling around the first call differs (same ops)
void func_80800244_chhoney(Actor *arg0)
{
    arg0->unk54s = func_8001211C();
    _subaddieDll_entrypoint_4(arg0, !((ChHoneyLocal *)arg0)->unk78_5);
    ((ChHoneyLocal *)arg0)->unk28 = 20.0f;
    arg0->scale = 0.5f;
    switch (arg0->unk0->unk24_22)
    {
    case 0x55:
        arg0->unk79_4 = 0;
        break;
    case 0x22C:
        arg0->unk79_4 = 2;
        ((ChHoneyLocal *)arg0)->unk2C = func_80800000_chhoney(arg0);
        break;
    case 0x22B:
        arg0->unk79_4 = 1;
        ((ChHoneyLocal *)arg0)->unk2C = func_80800000_chhoney(arg0);
        break;
    }
    actor_setCollision(arg0, flag_getValue(0x64C));
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800328_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_8080046C_chhoney.s")

extern s32 D_80127194;
void func_8010DCB4(s32);

void func_80800634_chhoney(Actor *arg0)
{
    D_80127194 -= 1;
    if (arg0->unk64_19 != 0)
    {
        func_8010DCB4(arg0->unk64_20 ? 2 : 3);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800688_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800754_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800870_chhoney.s")

void func_808008F8_chhoney(Actor *arg0, s32 arg1)
{
    f32 delta;
    s32 max;
    s32 cur;
    s32 r;

    delta = time_getDelta();
    arg0->unk58 -= delta;
    ((ChHoneyLocal *)arg0)->unk30 -= delta;
    if (arg0->unk58 <= 0.0f)
    {
        max = activePlayer_getMaxHealth() + 1;
        cur = activePlayer_getCurrentHealth();
        r = rand_iBounded(1, max);
        if (r == cur)
        {
            do
            {
                r = rand_iBounded(1, max);
            } while (r == cur);
        }
        func_8008FC70(r);
        func_80800870_chhoney(arg0, r);
        arg0->unk58 = ((ChHoneyLocal *)arg0)->unk2C;
    }
}

void func_808009BC_chhoney(Actor *arg0)
{
    f32 delta;
    s32 health;

    delta = time_getDelta();
    arg0->unk58 -= delta;
    ((ChHoneyLocal *)arg0)->unk30 -= delta;
    if (arg0->unk58 <= 0.0f)
    {
        health = activePlayer_getCurrentHealth() + 1;
        if (health > activePlayer_getMaxHealth())
        {
            health = 1;
        }
        func_8008FC70(health);
        func_80800870_chhoney(arg0, health);
        arg0->unk58 = ((ChHoneyLocal *)arg0)->unk2C;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800A5C_chhoney.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800EB0_chhoney.s")

extern ActorData D_80801048_chhoney;
ActorData* chhoney_entrypoint_0()
{
    return &D_80801048_chhoney;
}
extern ActorData D_80801090_chhoney;
ActorData* chhoney_entrypoint_1()
{
    return &D_80801090_chhoney;
}
extern ActorData D_808010D8_chhoney;
ActorData* chhoney_entrypoint_2()
{
    return &D_808010D8_chhoney;
}
