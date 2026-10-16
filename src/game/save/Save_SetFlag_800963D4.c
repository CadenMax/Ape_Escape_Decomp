#include "ctx.h"

extern s32 D_800DFD80_saveFlags[];

s32 Save_SetFlag_800963D4(s32 flag) {
    s32 *ptr = D_800DFD80_saveFlags;
    ptr[(s32)(flag << 11) >> 16] |= 1 << (flag & 0x1F);
    return 0;
}
