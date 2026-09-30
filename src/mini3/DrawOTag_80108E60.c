#include "ctx.h"

typedef struct Struct80116440 {
    u8 unk00[0x8];
    void (*unk08)(void *, s32, s32, s32);
    u8 unk0C[0x18 - 0xC];
    void *unk18;
} Struct80116440;

extern u8 D_8011644A_gpuDebugLevel;
extern void (*D_80116444_gpuPrintf)(void *, s32);
extern Struct80116440 *D_80116440_gpuJtbPtr;
extern u8 D_80100414_drawOTagFmt[];

void DrawOTag_80108E60(s32 ot) {
    if (D_8011644A_gpuDebugLevel >= 2) {
        D_80116444_gpuPrintf(&D_80100414_drawOTagFmt, ot);
    }
    D_80116440_gpuJtbPtr->unk08(D_80116440_gpuJtbPtr->unk18, ot, 0, 0);
}
