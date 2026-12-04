#include "ba/shoes.h"
#include "ba/alarm.h"
#include "ba/flag.h"
#include "ba/statetimer.h"
#include "core2/1E75920.h"
#include "core2/1E77A20.h"
#include "core2/1E79FD0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1EA0AA0.h"
#include "ba/physics.h"
#include "core2/1E691A0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"

typedef struct {
    f32 unk0;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 pad11[3];
    f32 unk14;
} BaShoesFull;

#define SHOES(self) ((BaShoesFull *)(self)->shoes)

extern s32 D_80800AD0_bashoes[];
extern s32 D_80800B4C_bashoes[];
extern s32 D_80800B90_bashoes[];

s32 func_800F6B34(void);
void func_80800020_bashoes(PlayerState *self);
void bashoes_entrypoint_6(PlayerState *self, s32 arg1);


s32 bashoes_entrypoint_0() 
{
    return 0x18;
}

u8 bashoes_entrypoint_1(PlayerState* self)
{
    return self->shoes->unk4;
}

u8 bashoes_entrypoint_2(PlayerState *self)
{
    return SHOES(self)->unk10;
}

void func_80800020_bashoes(PlayerState *self)
{
    bastatetimer_set(self, 3, SHOES(self)->unk0);
    if (func_800EA068(0x800) != 0)
    {
        if (SHOES(self)->unk4 == 3)
        {
            func_800FC660(0x2B);
        }
        return;
    }
    switch (SHOES(self)->unk4)
    {
    case 3:
        func_800C77DC(3);
        break;
    case 4:
        func_800C77DC(6);
        break;
    case 5:
        func_800C77DC(5);
        break;
    }
}

void func_808000D4_bashoes(PlayerState *self, s32 arg1)
{
    _baalarm_free(self);
    func_800A0DB8(self, 1);
    if (arg1) {
        func_800C77DC(1);
        bastatetimer_set(self, 3, 0.0f);
    }
}

void func_80800128_bashoes(PlayerState *self, s32 arg1, s32 arg2, s32 arg3)
{
    _baalarm_new(self);
    baflag_clear(self, arg1);
    func_800A0DB8(self, arg2);
    if (arg3) {
        func_80800020_bashoes(self);
    }
}

void func_80800180_bashoes(PlayerState *self, s32 arg1)
{
    f32 prev;
    f32 cur;
    s32 id;

    prev = bastatetimer_getPrevious(self, 3);
    cur = bastatetimer_get(self, 3);
    if (SHOES(self)->unk5 == 0)
    {
        _baalarm_entrypoint_3(self, prev, cur);
        if (cur == 0.0f && prev != cur && baflag_isFalse(self, 0x14) != 0)
        {
            if (player_getTransformation(self) == 0xB)
            {
                id = 0x459D;
            }
            else
            {
                id = 0x3EB;
            }
            func_8009DE38(self, id, 1.0f);
        }
    }
    if (baflag_isTrue(self, arg1) != 0)
    {
        baflag_clear(self, arg1);
        func_80800020_bashoes(self);
        bastatetimer_set(self, 3, SHOES(self)->unk0);
    }
    if (bastatetimer_isDone(self, 3) != 0 && SHOES(self)->unk5 == 0)
    {
        bashoes_entrypoint_6(self, 2);
    }
}

void bashoes_entrypoint_3(PlayerState* self)
{
    bashoes_entrypoint_6(self,0);
}

void bashoes_entrypoint_4(PlayerState* self)
{
    s32 v;

    SHOES(self)->unk10 = 0;
    SHOES(self)->unk14 = 0.0f;
    SHOES(self)->unk5 = 0;
    SHOES(self)->unk8 = 0;
    SHOES(self)->unk4 = 0;
    if (func_8008DAA8(self) != 0)
    {
        if (func_8009EA4C() == 2)
        {
            v = func_8009EA70();
            if (v != 0)
            {
                bashoes_entrypoint_6(self, v);
                return;
            }
            bashoes_entrypoint_6(self, 1);
            return;
        }
    }
    bashoes_entrypoint_6(self, 1);
}

void bashoes_entrypoint_5(PlayerState *self, s32 arg1)
{
    SHOES(self)->unk5 = arg1;
}

void bashoes_entrypoint_6(PlayerState *self, s32 arg1)
{
    s32 prev;

    prev = SHOES(self)->unk4;
    switch (prev)
    {
    case 3:
        func_808000D4_bashoes(self, arg1);
        break;
    case 4:
        func_808000D4_bashoes(self, arg1);
        break;
    case 5:
        func_808000D4_bashoes(self, arg1);
        break;
    }
    SHOES(self)->unk4 = arg1;
    switch (arg1)
    {
    case 1:
        func_8009ADF0(self, 0xD, 0);
        break;
    case 2:
        func_8009ADF0(self, 0xD, 1);
        break;
    case 3:
        func_8009ADF0(self, 0xD, 1);
        func_80800128_bashoes(self, 0x10, 2, prev);
        break;
    case 4:
        func_8009ADF0(self, 0xD, 1);
        func_80800128_bashoes(self, 0x37, 3, prev);
        break;
    case 5:
        func_8009ADF0(self, 0xD, 1);
        func_80800128_bashoes(self, 0x38, 4, prev);
        break;
    }
    if (SHOES(self)->unk8 != 0)
    {
        ((void (*)(PlayerState *, s32, s32))SHOES(self)->unk8)(self, prev, arg1);
    }
}

void bashoes_entrypoint_7(PlayerState *self, s32 arg1)
{
    SHOES(self)->unk8 = arg1;
}

void bashoes_entrypoint_8(PlayerState *self, s32 arg1)
{
    SHOES(self)->unkC = arg1;
}

s32 bashoes_entrypoint_9(PlayerState *self)
{
    s32 ret;

    if (0.0f < SHOES(self)->unk14) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void bashoes_entrypoint_10(PlayerState *self, f32 arg1)
{
    SHOES(self)->unk14 = arg1;
}

void bashoes_entrypoint_11(PlayerState *self, s32 arg1)
{
    SHOES(self)->unk10 = arg1;
}

void bashoes_entrypoint_12(PlayerState *self, f32 arg1)
{
    SHOES(self)->unk0 = arg1;
}

void bashoes_entrypoint_13(PlayerState *self)
{
    if (SHOES(self)->unkC != 0)
    {
        ((void (*)(PlayerState *, s32))SHOES(self)->unkC)(self, SHOES(self)->unk4);
    }
    switch (SHOES(self)->unk4)
    {
    case 1:
        break;
    case 2:
        if (baflag_isTrue(self, 0x10))
        {
            bashoes_entrypoint_6(self, 3);
        }
        else if (baflag_isTrue(self, 0x37))
        {
            bashoes_entrypoint_6(self, 4);
        }
        else if (baflag_isTrue(self, 0x38))
        {
            bashoes_entrypoint_6(self, 5);
        }
        break;
    case 3:
        func_80800180_bashoes(self, 0x10);
        if (baflag_isTrue(self, 0x37))
        {
            bashoes_entrypoint_6(self, 4);
        }
        else if (baflag_isTrue(self, 0x38))
        {
            bashoes_entrypoint_6(self, 5);
        }
        break;
    case 4:
        timer_reachedZero(&SHOES(self)->unk14);
        func_80800180_bashoes(self, 0x37);
        if (baflag_isTrue(self, 0x10))
        {
            bashoes_entrypoint_6(self, 3);
        }
        else if (baflag_isTrue(self, 0x38))
        {
            bashoes_entrypoint_6(self, 5);
        }
        break;
    case 5:
        func_80800180_bashoes(self, 0x38);
        if (baflag_isTrue(self, 0x10))
        {
            bashoes_entrypoint_6(self, 3);
        }
        else if (baflag_isTrue(self, 0x37))
        {
            bashoes_entrypoint_6(self, 4);
        }
        break;
    }
}

void bashoes_entrypoint_14(PlayerState *self)
{
    s32 a;
    s32 b;

    a = func_8009E69C(self, 0x80);
    b = func_800F6B34();
    if (a == 0 && b == 0) {
        bashoes_entrypoint_6(self, 1);
    }
}

void bashoes_entrypoint_15(PlayerState *self)
{
    if (func_8009E6C4(self, 0x80) != 0)
    {
        return;
    }
    SHOES(self)->unk8 = 0;
    SHOES(self)->unkC = 0;
    if (bashoes_entrypoint_1(self) != 1)
    {
        return;
    }
    if (baflag_isTrue(self, 0x10) != 0)
    {
        bashoes_entrypoint_6(self, 3);
    }
    else if (baflag_isTrue(self, 0x37) != 0)
    {
        bashoes_entrypoint_6(self, 4);
    }
    else if (baflag_isTrue(self, 0x38) != 0)
    {
        bashoes_entrypoint_6(self, 5);
    }
    else
    {
        bashoes_entrypoint_6(self, 2);
    }
}

void bashoes_entrypoint_16(PlayerState *self)
{
    f32 pos[3];
    s32 id;

    id = func_800B53A4(6);
    player_getCoords(self, pos);
    func_800BABB8(id, pos, pos, 1.0f, D_80800AD0_bashoes);
}

void bashoes_entrypoint_17(PlayerState *self)
{
    f32 pos[3];
    s32 id;

    id = func_800B53A4(0x1E);
    player_getCoords(self, pos);
    func_800BABB8(id, pos, pos, 1.0f, D_80800B4C_bashoes);
}

void func_80092E08(PlayerState*, s32);

void bashoes_entrypoint_18(PlayerState *self)
{
    f32 pos[3];
    s32 id;

    id = func_800B53A4(0xA);
    func_80092E08(self, (s32)pos);
    pos[1] -= 30.0f;
    func_800BABB8(id, pos, pos, 1.0f, D_80800B90_bashoes);
}

void func_80092E2C(PlayerState*, s32);

void bashoes_entrypoint_19(PlayerState *self)
{
    f32 pos[3];
    s32 id;

    id = func_800B53A4(0xA);
    func_80092E2C(self, (s32)pos);
    pos[1] -= 30.0f;
    func_800BABB8(id, pos, pos, 1.0f, D_80800B90_bashoes);
}

extern s32 D_80800BD4_bashoes[];

void bashoes_entrypoint_20(PlayerState *self)
{
    f32 off[3];
    f32 pos[3];
    f32 ang;
    f32 len;

    player_getCoords(self, pos);
    len = ml_map_f(baphysics_get_horizontal_velocity(self), 0.0f, 1000.0f, 10.0f, 50.0f);
    ang = func_80090010();
    func_800EFCD8(off, ang, len);
    off[1] = 0.0f;
    pos[0] += off[0];
    pos[2] += off[2];
    pos[1] += off[1];
    pos[1] += 6.0f;
    func_800BBCB8(pos, NULL, 1.0f, 1, D_80800BD4_bashoes);
}
