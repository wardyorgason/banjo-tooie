#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x64 - 0x34];
    u16 pad64_15 : 15;
    u16 unk64_0 : 1;
    u8 pad66[0x74 - 0x66];
    u16 pad74_11 : 11;
    u16 pad74_4 : 4;
    u16 unk74_0 : 1;
    u8 pad76[0x78 - 0x76];
    u32 pad78_26 : 26;
    u32 unk78_5 : 1;
    u32 pad78_4 : 1;
    u32 unk78_3 : 1;
    u32 pad78_0 : 3;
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
f32 func_80800000_chhoney(void);

void _sudialog_entrypoint_0(s32, s32);
s32 func_800F4B4C(s32);
void func_800C9E20(f32, u32 *, u32, u32);
void activePlayer_incrementCurrentHealth();
void func_800FC660(s32);
s32 func_800DA9E4(GameFlag, s32);
void _fxsparkle_entrypoint_1(f32 *, u32);
s32 actor_disableCollision(Actor *);
void func_808000C4_chhoney(Actor *, s32);

s32 _subaddiefind_entrypoint_6(void *, Actor **, s32);
void func_800FFA88(Unk80132ED0 *);
extern u8 D_80801020_chhoney[];
s32 rand_percentChance(f32);
f32 rand_fBounded(f32, f32);
void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
s32 _subaddieskeleton_entrypoint_0(Actor *, s32, f32 *);
void _fxtwinkle_entrypoint_0(f32 *);
void func_8010DD20(Actor *, s32, s32);
void func_800DF744(s32, s32);
void func_80109EEC(Actor *, s32);
void func_80800328_chhoney(Actor *, Actor *);
void func_80800688_chhoney(Actor *);
extern s32 D_80127194;

extern u8 D_8012762C;

f32 func_80800000_chhoney(void)
{
    switch (D_8012762C) {
    case 19:
        return 1.0f;
    case 16:
        return 0.79998779296875f;
    case 15:
        return 0.5999908447265625f;
    case 18:
        return 0.399993896484375f;
    case 20:
        return 0.29998779296875f;
    case 21:
        return 0.1999969482421875f;
    case 22:
        return 0.0999908447265625f;
    case 23:
        return 0.0749969482421875f;
    case 24:
        return 0.04998779296875f;
    case 25:
        return 0.04998779296875f;
    case 26:
        return 0.79998779296875f;
    case 17:
    default:
        return 0.0f;
    }
}

s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void func_80101FDC(Actor *, u32);
void func_80090708(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_800FA9F4(s32, s32);

void func_808000C4_chhoney(Actor *arg0, s32 arg1)
{
    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 3) {
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
    }
    func_80101FDC(arg0, arg1);
    switch (arg0->unk70_10) {
    case 7:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCE6, 0xC, arg0->position, 0);
        break;
    case 8:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0xCE7, 0xC, arg0->position, 0);
        break;
    case 3:
        func_80090708(2);
        func_800CE8D8(6, 10.0f, 10);
        func_800CE88C(6, 1);
        func_800FA9F4(0, 1);
        arg0->unk58 = *(f32 *)((u8 *)arg0 + 0x2C);
        break;
    case 2:
        func_80090708(2);
        func_800CE8D8(6, 10.0f, 10);
        func_800CE88C(6, 1);
        func_800FA9F4(0, 1);
        arg0->unk58 = *(f32 *)((u8 *)arg0 + 0x2C);
        break;
    case 5:
    case 6:
        arg0->unk58 = 0.0f;
        break;
    case 4:
        func_800FA9F4(0, 0);
        arg0->unk6C_0 = activePlayer_getCurrentHealth();
        func_8008FC70(0);
        arg0->unk58 = 0.2f;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800244_chhoney.s")
#else
// NONMATCHING: instruction scheduling around the first call differs (same ops)
void func_80800244_chhoney(Actor *arg0)
{
    arg0->unk54s = func_8001211C();
    ((ChHoneyLocal *)arg0)->unk28 = 20.0f;
    _subaddieDll_entrypoint_4(arg0, !((ChHoneyLocal *)arg0)->unk78_5);
    arg0->scale = 0.5f;
    switch (arg0->unk0->unk24_22)
    {
    case 0x55:
        arg0->unk79_4 = 0;
        break;
    case 0x22C:
        arg0->unk79_4 = 2;
        ((ChHoneyLocal *)arg0)->unk2C = func_80800000_chhoney();
        break;
    case 0x22B:
        arg0->unk79_4 = 1;
        ((ChHoneyLocal *)arg0)->unk2C = func_80800000_chhoney();
        break;
    }
    actor_setCollision(arg0, flag_getValue(0x64C));
}
#endif

void func_80800328_chhoney(Actor *arg0, Actor *arg1)
{
    if (func_800F4B4C((u32)((ActorData *)arg1)->unk1A >> 5) != 0)
    {
        switch (arg0->unk79_4)
        {
        case 0:
            func_800C9E20(0.75f, (u32 *)_sudialog_entrypoint_0, 0x2F, 0);
            activePlayer_incrementCurrentHealth();
            func_800FC660(8);
            actor_mark_delete(arg0);
            break;
        case 2:
            func_800FC660(0x81);
            if (func_800DA9E4(0x40E, 1) == 0)
            {
                func_808000C4_chhoney(arg0, 8);
            }
            else
            {
                func_808000C4_chhoney(arg0, 3);
            }
            break;
        case 1:
            func_800FC660(0x80);
            if (func_800DA9E4(0x40D, 1) == 0)
            {
                func_808000C4_chhoney(arg0, 7);
            }
            else
            {
                func_808000C4_chhoney(arg0, 2);
            }
            break;
        }
        _fxsparkle_entrypoint_1(arg0->position, 1);
        actor_disableCollision(arg0);
        *(u8 *)((u8 *)arg0 + 0x65) = *(u8 *)((u8 *)arg0 + 0x65) & 0xFFFE;
        *(u8 *)((u8 *)arg0 + 0x75) = *(u8 *)((u8 *)arg0 + 0x75) & 0xFFEF;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_8080046C_chhoney.s")
#else
// NONMATCHING: instruction scheduling and one spill slot (same calls and constants)
s32 func_8080046C_chhoney(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 a1;

    switch (arg1)
    {
    case 0x3E:
        *(u8 *)((u8 *)arg0 + 0x79) = *(u8 *)((u8 *)arg0 + 0x79) & 0xFFFC;
        func_80800328_chhoney(arg0, (Actor *)arg2);
        return 1;
    case 0x2E:
        switch ((s16)arg2)
        {
        case 0xCE6:
            func_808000C4_chhoney(arg0, 2);
            return 1;
        case 0xCE7:
            func_808000C4_chhoney(arg0, 3);
            return 1;
        }
        return 1;
    case 0x1F:
        if (((ChHoneyLocal *)arg0)->unk78_3)
        {
            a1 = 2;
        }
        else
        {
            a1 = 3;
        }
        func_8010DD20(arg0, a1, arg2);
        if (arg0->unk0->unk24_22 == 0x55)
        {
            return 1;
        }
        func_800DF744(3, (*(u8 *)((u8 *)arg0 + 0x79) >> 4) & 0xF);
        return 1;
    case 0x95:
        {
            u8 f = *(u8 *)((u8 *)arg0 + 0x65) & 0xF7;

            f = (f & 0xEF) | ((1 - ((ChHoneyLocal *)arg0)->unk78_3) << 4);
            *(u8 *)((u8 *)arg0 + 0x65) = f;
        }
        func_80109EEC(arg0, 0x44);
        if (arg0->unk0->unk24_22 == 0x55 || arg0->unk0->unk24_22 == 0x22B || arg0->unk0->unk24_22 == 0x22C)
        {
            if (((ChHoneyLocal *)arg0)->unk78_5)
            {
                return 1;
            }
            if (++D_80127194 >= 0xB)
            {
                func_80800688_chhoney(arg0);
                return 1;
            }
        }
        return 1;
    }
    return 0;
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800688_chhoney.s")
#else
// NONMATCHING: frame 8 bytes large and $s0/$s1 swapped (same ops)
void func_80800688_chhoney(Actor *arg0)
{
    Actor *sp48[0xE];
    Actor *found;
    Unk80132ED0 *target;
    Actor **p;
    Actor **end;
    s32 best;
    s32 n;

    target = 0;
    best = func_8001211C();
    n = _subaddiefind_entrypoint_6(&D_80801020_chhoney, sp48, 0xE);
    found = 0;
    if (n > 0)
    {
        p = sp48;
        end = &sp48[n];
        do
        {
            if (*p != arg0)
            {
                if (best >= ((*p)->unk54s))
                {
                    if (((ChHoneyLocal *)(*p))->unk64_0 != 0)
                    {
                        target = (*p)->unk0;
                        best = (*p)->unk54s;
                        found = *p;
                    }
                }
            }
            p++;
        } while (p < end);
    }
    if (target == 0)
    {
        target = sp48[0]->unk0;
        found = sp48[0];
    }
    _fxsparkle_entrypoint_1(found->position, 0);
    func_800FFA88(target);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800754_chhoney.s")
#else
// NONMATCHING: float constant relocation (.rodata vs R_80800FE8_chhoney) and one temp register
void func_80800754_chhoney(Actor *arg0)
{
    f32 sp60[4];
    s32 i;

    switch (arg0->unk0->unk24_22)
    {
    case 0x55:
        break;
    case 0x22B:
    case 0x22C:
        if ((s32)(*(u32 *)((u8 *)arg0 + 0x7C) << 19) < 0)
        {
            for (i = 0; i < 4; i++)
            {
                if (rand_percentChance(0.03f))
                {
                    _subaddieskeleton_entrypoint_0(arg0, 1, sp60);
                    ml_translateAngleDist_3D(sp60, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 50.0f);
                    _fxtwinkle_entrypoint_0(sp60);
                }
            }
        }
        break;
    }
}
#endif

f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800C4B64(f32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
extern s32 D_80801028_chhoney;

void func_80800870_chhoney(Actor *arg0, s32 arg1)
{
    if (((ChHoneyLocal *)arg0)->unk30 <= 0.0f)
    {
        func_800C4B64(ml_map_f(arg1, 1.0f, 10.0f, 0.8f, 1.5f));
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80801028_chhoney);
        ((ChHoneyLocal *)arg0)->unk30 = 0.1f;
    }
}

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

void func_8010DC50(s32);
s32 func_8010CAC0(f32 *, s32);
void func_8008FBE0(s32);
s32 func_80090080(void);
s32 func_80016B30(s32, s32);
s32 func_800CEAD0(s32);
void func_800C3FC0(s32, f32, s32);
s32 func_80800EB0_chhoney(Actor *);
void func_80800754_chhoney(Actor *);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, s32, s32 *);
s32 actor_enableCollision(Actor *);
void func_80090708(s32);
extern s32 D_80801038_chhoney;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/honey/func_80800A5C_chhoney.s")
#else
// NONMATCHING: load/operand order of first compare and addiu/sw scheduling near health; jtbl and float labels
void func_80800A5C_chhoney(Actor *arg0)
{
    f32 delta;
    s32 maxHealth;
    s32 health;

    func_80800EB0_chhoney(arg0);
    if (((ChHoneyLocal *)arg0)->unk78_3 != arg0->unk64_20) {
        if (((ChHoneyLocal *)arg0)->unk78_3) {
            if (arg0->unk64_19) {
                func_8010DCB4(3);
            }
            func_8010DC50(2);
        } else {
            if (arg0->unk64_19) {
                func_8010DCB4(2);
            }
            func_8010DC50(3);
        }
        arg0->unk64_20 = ((ChHoneyLocal *)arg0)->unk78_3;
        arg0->unk64_19 = 1;
    }
    delta = time_getDelta();
    maxHealth = activePlayer_getMaxHealth();
    switch (arg0->unk70_10) {
    case 1:
        if (maxHealth == 0) {
            actor_disableCollision(arg0);
        } else {
            actor_enableCollision(arg0);
        }
        if (arg0->unk0->unk24_22 == 0x22B || arg0->unk0->unk24_22 == 0x22C) {
            if (func_8010CAC0(arg0->position, 500) && maxHealth != 0) {
                func_8008FBE0(1);
            }
        }
        func_80800754_chhoney(arg0);
        break;
    case 7:
        func_8008FBE0(1);
        break;
    case 2:
        func_8008FBE0(1);
        func_808008F8_chhoney(arg0, 1);
        if (func_80090080() && func_80016B30(0, 1)) {
            func_800CE88C(6, 0);
            func_808000C4_chhoney(arg0, 5);
        } else if (func_800CEAD0(6)) {
            func_808000C4_chhoney(arg0, 5);
        }
        break;
    case 8:
        func_8008FBE0(1);
        break;
    case 3:
        func_8008FBE0(1);
        func_808009BC_chhoney(arg0);
        if (func_80090080() && func_80016B30(0, 1)) {
            func_800CE88C(6, 0);
            func_808000C4_chhoney(arg0, 5);
        } else if (func_800CEAD0(6)) {
            func_808000C4_chhoney(arg0, 5);
        }
        break;
    case 5:
        func_8008FBE0(1);
        func_800FA9F4(0, 1);
        arg0->unk58 += delta * 4.0f;
        if (arg0->unk58 > 0.2f) {
            *(f32 *)((u8 *)arg0 + 0x24) += 1.0f;
            if (*(f32 *)((u8 *)arg0 + 0x24) > 10.0f) {
                func_808000C4_chhoney(arg0, 4);
            } else {
                func_808000C4_chhoney(arg0, 6);
            }
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801038_chhoney);
        break;
    case 6:
        func_8008FBE0(1);
        func_800FA9F4(0, 2);
        arg0->unk58 += delta * 4.0f;
        if (arg0->unk58 > 0.2f) {
            func_808000C4_chhoney(arg0, 5);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801038_chhoney);
        break;
    case 4:
        func_8008FBE0(1);
        arg0->unk58 -= time_getDelta();
        if (arg0->unk58 <= 0.0f) {
            health = activePlayer_getCurrentHealth() + 1;
            arg0->unk58 = 0.2f;
            func_800C3FC0(0x66C, ml_map_f(health, 1.0f, 10.0f, 0.8f, 1.5f), 0x3E80);
            func_8008FC70(health);
            if (health == arg0->unk6C_0) {
                func_80090708(0);
                actor_mark_delete(arg0);
            }
        }
        break;
    }
}
#endif

s32 func_800EA068(s32);
s32 timer_reachedZero(f32 *);
void _subaddiefade_entrypoint_3(Actor *);

s32 func_80800EB0_chhoney(Actor *arg0)
{
    if (((ChHoneyLocal *)arg0)->unk78_5 || arg0->unk64_17) {
        return 0;
    }
    if (func_800EA068(2)) {
        return 0;
    }
    if (timer_reachedZero(&((ChHoneyLocal *)arg0)->unk28) && arg0->unk64_16) {
        _subaddiefade_entrypoint_3(arg0);
        return 1;
    }
    return 0;
}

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
