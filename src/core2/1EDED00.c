#include "core2/1EDED00.h"
extern s32 D_80136ED8;
extern FreeList* D_80136EC0;
extern FreeList* D_80136ED0;

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10[0x4];
    f32 unk14;
    u8 unk18_7 : 1;
    u8 pad18_0 : 7;
    u8 pad19[0xE];
    u8 pad27_6 : 2;
    u8 unk27_5 : 1;
    u8 pad27_0 : 5;
} Unk80105494;

void* func_80105494(Actor* arg0);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
void* func_801063C0(Actor* arg0);
void func_801063EC(s16 arg0, s32 arg1);

void func_80105410(void) {
	D_80136EC0 = freelist_new(0x48, 8);
}

void func_80105438(void) {
    freelist_free(D_80136EC0);
}

void func_8010545C()
{
    if(D_80136EC0)
    {
       D_80136EC0 = freelist_defrag(D_80136EC0);
    }
}

void* func_80105494(Actor* arg0) {
    if (arg0->unk7C_0 == 0) {
        return NULL;
    }
    return freelist_at(D_80136EC0, arg0->unk7C_0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801054D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010556C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105634.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010568C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801056EC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010573C.s")

void func_80105834(Actor* arg0)
{
    func_801054D4(arg0);
}

void func_80105854(Actor* arg0) {
    func_801054D4(arg0);
    if (func_80105A5C(arg0)) {
        actor_mark_delete(arg0);
    }
}

void func_8010588C(Actor* arg0) {
    actor_disableCollision(arg0);
    arg0->unk0->unk28_10 = 1;
    func_801054D4(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801058C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105998.s")

s32 func_80105A5C(Actor* arg0) {
    return 1.0f == ((Unk80105494*)func_80105494(arg0))->unkC;
}

void func_80105A9C(Actor* arg0, f32 arg1) {
    ((Unk80105494*)func_80105494(arg0))->unk14 = arg1;
}

f32 func_80105AC4(Actor* arg0) {
    return ((Unk80105494*)func_80105494(arg0))->unk14;
}

f32 func_80105AE8(Actor* arg0) {
    return ((Unk80105494*)func_80105494(arg0))->unkC;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105B0C.s")

void func_80105BAC(Actor* arg0) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p != NULL) {
        p->unk18_7 = 1;
    }
}

void func_80105BE0(Actor* arg0, s32 arg1) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p != NULL) {
        p->unk27_5 = arg1;
    }
}

void func_80105C20(void) {
    D_80136ED0 = freelist_new(8, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105C48.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105CD0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105DFC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801060E4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80106138.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801061D8.s")

s32 func_80106314()
{
    return D_80136ED8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80106320.s")

void* func_801063C0(Actor* arg0) {
    return freelist_at(D_80136ED0, arg0->unk90);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801063EC.s")

void func_8010647C(Actor* arg0, s32 arg1) {
    func_801063EC(arg0->unk90, arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010649C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80106520.s")

s32 func_801065A4(Actor* arg0) {
    if (arg0->unk90 != 0) {
        return *(s32*)func_801063C0(arg0);
    }
    return 0;
}
