#include "ctx.h"

extern u8 D_800DFE98[];

u32 func_8009648C(u32 arg0) {
    u32 shift = arg0 & 3;
    u32 base = (u32)D_800DFE98;
    return (*(volatile u32 *)(base + (arg0 & 0x3FFFC)) >> (shift * 8)) & 0xFF;
}
