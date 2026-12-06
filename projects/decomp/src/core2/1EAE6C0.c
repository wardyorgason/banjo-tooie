#include "core2/1EAE6C0.h"

extern s32 D_8012B420;
typedef struct {
	u8 uiIcon;
	u8 currentHealth;
	u8 maxHealth;
}HealthInfo;

extern HealthInfo D_8011B640[];

s32 func_800D4DD0(TransformationId arg0)
{
    if (D_8012B420 != 0)
    {
        switch (arg0)
        {
            default:
                break;
            case TRANSFORM_A_BANJO:
                arg0 = 1;
                break;
            case 4:
            case TRANSFORM_B_KAZOOIE:
                arg0 = 0;
                break;
        }
    }
    return arg0;

}

void transformation_affectCurrentHealth(TransformationId arg0, s32 arg1)
{
    if (arg0 == TRANSFORM_9_FIRSTPERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    if (arg1 < 0)
    {
        func_800FC660(0x74);
    }
    transformation_setCurrentHealth(arg0, transformation_getCurrentHealth(arg0) + arg1);
}

u8 transformation_getCurrentHealth(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRSTPERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[func_800D4DD0(arg0)].currentHealth;
}


u8 transformation_getMaxHealth(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRSTPERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[func_800D4DD0(arg0)].maxHealth;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAE6C0/transformation_getStartMaxHealth.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
s32 transformation_getStartMaxHealth(s32 arg0)
{
    switch (arg0)
    {
        case 1:
            return 5;
        case 2:
            return 5;
        case 6:
            return 3;
        case 7:
            return 6;
        case 8:
            return 5;
        case 10:
            return 3;
        case 11:
            return 2;
        case 12:
            return 5;
        case 13:
            return 4;
        case 14:
            return 0;
        case 15:
            return 4;
        case 16:
            return 0;
        case 17:
            return 0;
        case 18:
            return 4;
        case 19:
            return 0;
        case 3:
        case 4:
        case 5:
        case 9:
        default:
            return 0;
    }
}
#endif

s32 transformation_isNotSnowball(s32 arg0)
{
    if (arg0 == TRANSFORM_2_SNOWBALL)
    {
        return 0;
    }
    return 1;
}

void transformation_setCurrentHealth(TransformationId arg0, s32 arg1)
{
    s32 temp_v0;

    if (arg0 == TRANSFORM_9_FIRSTPERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    temp_v0 = func_800D4DD0(arg0);
    if (arg1 < 0)
    {
        arg1 = 0;
    }
    else
    {
        if (D_8011B640[temp_v0].maxHealth < arg1)
        {
            arg1 = D_8011B640[temp_v0].maxHealth;
        }
    }
    D_8011B640[temp_v0].currentHealth = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAE6C0/func_800D5034.s")
#else
// NONMATCHING: idx spilled to the stack (original keeps it in a3), register choice, frame size, scheduling, jump table label
void func_800D5034(TransformationId arg0, TransformationId arg1)
{
    s32 cur;
    s32 max;

    s32 idx = (arg1 == TRANSFORM_9_FIRSTPERSON) ? 1 : arg1;

    cur = D_8011B640[idx].currentHealth;
    max = D_8011B640[idx].maxHealth;
    switch (idx)
    {
        case 1:
            switch (arg0)
            {
                case 0:
                case 2:
                case 6:
                case 7:
                case 8:
                case 12:
                case 15:
                case 16:
                case 18:
                case 19:
                    cur = max;
                    break;
                case 10:
                case 11:
                    cur = D_8011B640[11].currentHealth + D_8011B640[10].currentHealth;
                    break;
                case 1:
                case 3:
                case 4:
                case 5:
                case 9:
                case 13:
                case 14:
                case 17:
                default:
                    break;
            }
            break;
        case 2:
            cur = 1;
            break;
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            cur = max;
            break;
        case 10:
        case 11:
            if (arg0 == 0)
            {
                cur = max;
                if (idx == 10)
                {
                    arg0 = 11;
                }
                else
                {
                    arg0 = 10;
                }
                transformation_setCurrentHealth(arg0, cur);
            }
            else
            {
                s32 v = D_8011B640[arg0].currentHealth;
                cur = v / 2;
                if (idx == 10)
                {
                    cur += v % 2;
                }
                if (cur == 0)
                {
                    cur = 1;
                }
            }
            break;
        case 3:
        case 4:
        case 5:
        case 9:
        default:
            break;
    }
    transformation_setCurrentHealth(idx, cur);
}
#endif

void transformation_setAllMaxHealth(void)
{
	s32 numUpgrades;
	s32 transformIdx;
	s32 maxHealth;

	numUpgrades = _gcextra_entrypoint_0();
	D_8012B420 = 0;
	for (transformIdx = 0; transformIdx < 0x14; transformIdx++)
	{
		maxHealth = transformation_getStartMaxHealth(transformIdx);
		if (maxHealth != 0)
		{
			if (transformation_isNotSnowball(transformIdx))
			{
				maxHealth += numUpgrades;
			}
		}
		D_8011B640[transformIdx].maxHealth = maxHealth;
		D_8011B640[transformIdx].currentHealth = maxHealth;
	}
}

u8 transformation_getIcon(TransformationId arg0)
{
    if (arg0 == TRANSFORM_9_FIRSTPERSON)
    {
        arg0 = TRANSFORM_1_BK;
    }
    return D_8011B640[arg0].uiIcon;
}

void func_800D5234(s32 arg0) {
    D_8012B420 = arg0;
}

s32 func_800D5240(void) {
    return D_8012B420;
}