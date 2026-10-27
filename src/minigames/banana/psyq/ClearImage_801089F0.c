#include "ctx.h"
#include "libgpu.h"
#include "mini3_libgpu.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern char D_801003A8_clearImageStr[];
extern char D_801003B4_clearImage2Str[];

s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b) {
    LibGpu_checkRECT_801088D4(D_801003A8_clearImageStr, rect);
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->clr, rect, 8, (b << 16) | (g << 8) | r);
}

// libgpu ClearImage2 (bit 31 set in the colour word)
s32 ClearImage2_80108A80(RECT *rect, u8 r, u8 g, u8 b) {
    LibGpu_checkRECT_801088D4(D_801003B4_clearImage2Str, rect);
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->clr, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}
