#include "ctx.h"

extern u8 *D_800B4DC0;

s32 func_80034A14(s16 index) {
    return (*(u32 *)(D_800B4DC0 + index * 24) & 0x1800C) != 0;
}
