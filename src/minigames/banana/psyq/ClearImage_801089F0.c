#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    s32 unk0;
    s32 addque;                         // LIBGPU sys.o _addque (GPU jump table +0x4)
    s32 (*addque2)(s32, void *, s32, s32);
    s32 clr;
} GpuCw;

extern GpuCw *D_80116440_gpuJtbPtr;
extern char D_801003A8_clearImageStr[];
extern char D_801003B4_clearImage2Str[];
extern void LibGpu_checkRECT_801088D4(char *, RECT16 *);

s32 ClearImage_801089F0(RECT16 *rect, u8 r, u8 g, u8 b) {
    LibGpu_checkRECT_801088D4(D_801003A8_clearImageStr, rect);
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->clr, rect, 8, (b << 16) | (g << 8) | r);
}

// libgpu ClearImage2 (bit 31 set in the colour word)
s32 func_80108A80(RECT16 *rect, u8 r, u8 g, u8 b) {
    LibGpu_checkRECT_801088D4(D_801003B4_clearImage2Str, rect);
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->clr, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}
