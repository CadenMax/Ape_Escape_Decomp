#include "ctx.h"
#include "mini3_libgpu.h"

extern char D_801003C0_loadImageStr[];
extern char D_801003CC_storeImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, s32);

void LoadImage_80108B18(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003C0_loadImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->dws, rect, 8, p);
}

// libgpu StoreImage
void StoreImage_80108B78(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003CC_storeImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->drs, rect, 8, p);
}
