#include "ctx.h"

extern u32 D_800DFE98_progressBytes[];

u32 Save_SetProgressByte_80096440(u32 idx, u32 value) {
    u32 low3;
    u8 *base;
    u32 *ptr;
    u32 shift;

    low3 = idx & 3;
    base = (u8 *)D_800DFE98_progressBytes;
    ptr = (u32 *)(base + (idx & 0x3FFFC));
    shift = low3 * 8;
    *ptr = (*ptr & ~(0xFF << shift)) | ((value & 0xFF) << shift);
    return 0;
}
