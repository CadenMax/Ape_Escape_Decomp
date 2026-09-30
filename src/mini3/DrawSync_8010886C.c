#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x3C];
    void (*unk3C)(s32);
} Struct80116440;

extern u8 D_8011644A;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern Struct80116440 *D_80116440_gpuJtbPtr;
extern u8 D_80100370_drawSyncFmt[];

void DrawSync_8010886C(s32 arg0) {
    if (D_8011644A >= 2) {
        D_80116444_gpuPrintf(&D_80100370_drawSyncFmt, arg0);
    }
    D_80116440_gpuJtbPtr->unk3C(arg0);
}
