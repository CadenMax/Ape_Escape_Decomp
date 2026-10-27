#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern char D_801003C0_loadImageStr[];

void LoadImage_80108B18(RECT *rect, u32 *p) {
    LibGpu_checkRECT_801088D4(D_801003C0_loadImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->dws, rect, 8, p);
}

// libgpu StoreImage
void StoreImage_80108B78(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003CC_storeImageStr, (RECT *)rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->drs, rect, 8, p);
}
