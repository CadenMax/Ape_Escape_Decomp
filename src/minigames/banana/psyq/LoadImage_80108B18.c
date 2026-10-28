#include "ctx.h"
#include "mini3_libgpu.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
char D_801003C0_loadImageStr[] = "LoadImage";

void LoadImage_80108B18(RECT *rect, u32 *p) {
    LibGpu_checkRECT_801088D4(D_801003C0_loadImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->dws, rect, 8, p);
}

// libgpu StoreImage
void StoreImage_80108B78(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003CC_storeImageStr, (RECT *)rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->drs, rect, 8, p);
}
