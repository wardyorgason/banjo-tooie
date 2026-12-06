#include "common.h"
#include "core2/1EDFED0.h"

Unk80132ED0 **_subaddiefind_entrypoint_8(s32);

typedef struct {
    /* 0x00 */ Unk80132ED0 *unk0;
    /* 0x04 */ s32 unk4;
} subaddielink_Struct;

void subaddielink_entrypoint_0(subaddielink_Struct *arg0)
{
    arg0->unk4 = 0;
    arg0->unk0 = 0;
}

void subaddielink_entrypoint_1(subaddielink_Struct *arg0, Unk80132ED0 *arg1)
{
    if (arg1) {
        arg0->unk4 = arg1->unk12_1;
        arg0->unk0 = arg1;
    } else {
        subaddielink_entrypoint_0(arg0);
    }
}

s32 subaddielink_entrypoint_2(subaddielink_Struct *arg0)
{
    if (arg0->unk0 != NULL) {
        if (arg0->unk4 == arg0->unk0->unk12_1 && !func_80106790(arg0->unk0)->unk64_17) {
            return 1;
        }
        arg0->unk0 = NULL;
        arg0->unk4 = 0;
    }
    return 0;
}

s32 subaddielink_entrypoint_3(subaddielink_Struct *arg0)
{
    Unk80132ED0 **temp_v0;

    arg0->unk0 = NULL;
    if (arg0->unk4 != 0) {
        temp_v0 = _subaddiefind_entrypoint_8(arg0->unk4);
        if (temp_v0 != NULL) {
            arg0->unk0 = *temp_v0;
        }
    }
    return arg0->unk0 != NULL;
}

Actor *subaddielink_entrypoint_4(subaddielink_Struct *arg0)
{
    if (!subaddielink_entrypoint_2(arg0)) {
        return NULL;
    }
    return func_80106790(arg0->unk0);
}

void subaddielink_entrypoint_5(subaddielink_Struct *arg0, subaddielink_Struct *arg1)
{
    arg1->unk0 = arg0->unk0;
    arg1->unk4 = arg0->unk4;
}
