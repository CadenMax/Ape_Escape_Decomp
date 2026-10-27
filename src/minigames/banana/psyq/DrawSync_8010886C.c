#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern u8 D_80100370_drawSyncFmt[];

void DrawSync_8010886C(s32 mode) {
    if (D_8011644A_gpuDebugLevel >= 2) {
        D_80116444_gpuPrintf(&D_80100370_drawSyncFmt, mode);
    }

    D_80116440_gpuJtbPtr->sync(mode);
}
