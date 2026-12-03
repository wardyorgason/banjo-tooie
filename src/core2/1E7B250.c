#include "core2/1E7B250.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"

/* PlayerState+0x108 is padding in the shared header. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    union {
        struct {
            f32 unk4;
            f32 unk8;
            f32 unkC;
        };
        f32 vec[3];
    };
} Unk80108;

#define UNK108(self) (*(Unk80108**)((u8*)(self) + 0x108))
#define UNK108V(self) (UNK108(self))

extern s16 D_80119260[];
extern void ml_vec3i_assign_value(s32*, s32, s32, s32);
extern s32 func_800965C8(PlayerState*);
extern void func_800A1968(PlayerState*, s32*);

s32 func_800A1960() 
{
    return 0x10;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1968.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1F0C.s")
#else
// NONMATCHING: argument home-slot reload missing; prologue order (ra save) differs
void func_800A1F0C(PlayerState* arg0, s32* arg1)
{
    Unk80108* p = UNK108(arg0);

    ml_vec3i_assign_value(arg1, (s32)(p->unk4 + 0.5f), (s32)(p->unk8 + 0.5f), (s32)(p->unkC + 0.5f));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7B250/func_800A1F78.s")
#else
// NONMATCHING: loop test at top vs bottom; register allocation and store order differ
void func_800A1F78(PlayerState* arg0)
{
    Unk80108* p;
    s16* v1;
    s16 a0;

    map_getCurrent();
    p = UNK108(arg0);
    p->unk4 = 255.0f;
    p->unk8 = 255.0f;
    p->unkC = 255.0f;
    p->unk0 = 1;
    v1 = D_80119260;
    a0 = v1[0];
    if (a0 != 0)
    {
        do
        {
            if ((s32)p == a0)
            {
                UNK108(arg0)->unk0 = 2;
                break;
            }
            v1++;
            a0 = v1[0];
        } while (a0 != 0);
    }
    UNK108(arg0)->unk1 = UNK108(arg0)->unk0;
}
#endif

void func_800A2018(PlayerState* self, s32 arg1)
{
    Unk80108* p;
    u8 v1;

    if (arg1 == -1)
    {
        p = UNK108(self);
        p->unk0 = p->unk1;
    }
    else
    {
        p = UNK108(self);
        v1 = p->unk0;
        if (arg1 != v1)
        {
            p->unk1 = v1;
            UNK108(self)->unk0 = arg1;
        }
    }
}

void func_800A2058(PlayerState* self)
{
}

void func_800A2060(PlayerState* self)
{
    s32 i;
    f32 sp38[3];

    switch (UNK108(self)->unk0)
    {
    case 0:
        ml_vec3f_assign_value(sp38, 255.0f, 255.0f, 255.0f);
        break;
    case 3:
        ml_vec3f_copy(sp38, &UNK108(self)->unk4);
        break;
    default:
        if (func_800965C8(self) != 0)
        {
            func_800A1968(self, (s32*)sp38);
        }
        else
        {
            ml_vec3f_copy(sp38, &UNK108(self)->unk4);
        }
        break;
    }

    for (i = 0; i < 3; i++)
    {
        if (UNK108V(self)->vec[i] < sp38[i])
        {
            UNK108V(self)->vec[i] = UNK108V(self)->vec[i] + 40.0f;
            if (sp38[i] < UNK108V(self)->vec[i])
            {
                UNK108V(self)->vec[i] = sp38[i];
            }
        }
        else if (sp38[i] < UNK108V(self)->vec[i])
        {
            UNK108V(self)->vec[i] = UNK108V(self)->vec[i] - 40.0f;
            if (UNK108V(self)->vec[i] < sp38[i])
            {
                UNK108V(self)->vec[i] = sp38[i];
            }
        }
    }
}

