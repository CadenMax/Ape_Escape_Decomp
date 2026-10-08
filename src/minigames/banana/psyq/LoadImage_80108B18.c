#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 addque;                         // LIBGPU sys.o _addque (GPU jump table +0x4)
    void (*addque2)(s32, s32, s32, s32); // LIBGPU sys.o _addque2 (GPU jump table +0x8)
    s32 clr;                            // LIBGPU sys.o _clr (GPU jump table +0xC)
    s32 ctl;                            // LIBGPU sys.o _ctl (GPU jump table +0x10)
    s32 cwb;                            // LIBGPU sys.o _cwb (GPU jump table +0x14)
    s32 cwc;                            // LIBGPU sys.o _cwc (GPU jump table +0x18)
    s32 drs;                            // LIBGPU sys.o _drs (GPU jump table +0x1C)
    s32 dws;                            // LIBGPU sys.o _dws (GPU jump table +0x20)
} Unk80116440;

extern Unk80116440 *D_80116440_gpuJtbPtr;
extern char D_801003C0_loadImageStr[];
extern char D_801003CC_storeImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, s32);

void LoadImage_80108B18(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003C0_loadImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->dws, rect, 8, p);
}

// libgpu StoreImage
void func_80108B78(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003CC_storeImageStr, rect);
    D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->drs, rect, 8, p);
}
