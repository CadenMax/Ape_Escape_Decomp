#include "ctx.h"

extern u32 D_800DFE98_progressBytes[];

u32 Save_SetProgressByte_80096440(u32 arg0, u32 arg1) {
    u32 low3;
    u8 *base;
    u32 *ptr;
    u32 shift;

    low3 = arg0 & 3;
    base = (u8 *)D_800DFE98_progressBytes;
    ptr = (u32 *)(base + (arg0 & 0x3FFFC));
    shift = low3 * 8;
    *ptr = (*ptr & ~(0xFF << shift)) | ((arg1 & 0xFF) << shift);
    return 0;
}
