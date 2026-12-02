#include "common.h"

void *func_800B26F0(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x28);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

s32 func_800B270C(u8 *arg0) {
    return *(s16 *)(arg0 + 0xA);
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
} Struct_1E8BFE0;

void *func_800B2714(Struct_1E8BFE0 *arg0) {
    return (u8 *)arg0 + arg0->unkC;
}

void *func_800B2720(u8 *arg0) {
    s32 off;

    if (arg0 == NULL) {
        return NULL;
    }
    off = *(s32 *)(arg0 + 0x1C);
    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B274C(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x24);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B2768(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x40);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B2784(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x3C);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B27A0(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x38);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B27BC(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x30);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

f32 func_800B27D8(u8 *arg0) {
    return *(f32 *)(arg0 + 0x48);
}

void *func_800B27E0(void *arg0) {
    s32 off = *(s32 *)((u8 *)arg0 + 0x18);

    if (off == 0) {
        return NULL;
    }
    return (u8 *)arg0 + off;
}

void *func_800B27FC(Struct_1E8BFE0 *arg0) {
    return (u8 *)arg0 + arg0->unk8;
}

void *func_800B2808(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x2C);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

void *func_800B2824(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x14);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}

s32 func_800B2840(void *arg0) {
    return (s32)((u8 *)arg0 + ((Struct_1E8BFE0 *)arg0)->unk10);
}

void *func_800B284C(u8 *arg0) {
    s32 off;
    void *ret;

    off = *(s32 *)(arg0 + 0x20);
    if (off == 0) {
        ret = NULL;
    } else {
        ret = arg0 + off;
    }
    return ret;
}

void *func_800B2868(u8 *arg0) {
    s32 off = *(s32 *)(arg0 + 0x34);

    if (off == 0) {
        return NULL;
    }
    return arg0 + off;
}
