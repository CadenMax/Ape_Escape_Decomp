#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x3C];
    void (*sync)(s32);                  // LIBGPU sys.o _sync (GPU jump table +0x3C)
} Struct80116440;

extern u8 D_8011644A_gpuDebugLevel;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern Struct80116440 *D_80116440_gpuJtbPtr;
extern u8 D_80100370_drawSyncFmt[];

void DrawSync_8010886C(s32 mode) {
    if (D_8011644A_gpuDebugLevel >= 2) {
        D_80116444_gpuPrintf(&D_80100370_drawSyncFmt, mode);
    }

    D_80116440_gpuJtbPtr->sync(mode);
}
