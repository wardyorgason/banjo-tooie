#include "common.h"
#include "memory.h"
#include "core1/heap.h"

extern u8 D_8012B320[];
extern u8 D_8012B321;
extern s16 D_8011B530[];

typedef struct {
    s16 *unk0;
    s32 unk4;
} Struct_8012B360;

extern Struct_8012B360 D_8012B360;

s32 map_getCurrent(void);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2910.s")

void func_800D2970(void)
{
    D_8012B320[0x18] = 0;
    D_8012B320[0x4] = 0;
    D_8012B320[0x1] = 0;
    D_8012B320[0x0] = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D298C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2A44.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2C54.s")

void func_800D2CC4(void)
{
    D_8012B321 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2CD0.s")

void func_800D2E4C(void)
{
    if (D_8012B360.unk0 != NULL)
    {
        heap_free(D_8012B360.unk0);
        D_8012B360.unk0 = NULL;
    }
    D_8012B360.unk4 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAC200/func_800D2E90.s")

void func_800D2EE4(void)
{
    if (D_8012B360.unk0 != NULL)
    {
        D_8012B360.unk0 = defrag(D_8012B360.unk0);
    }
}
