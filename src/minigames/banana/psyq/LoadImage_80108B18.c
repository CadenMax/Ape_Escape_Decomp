#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    void (*unk8)(s32, s32, s32, s32);
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Unk80116440;

extern Unk80116440 *D_80116440_gpuJtbPtr;
extern char D_801003C0_loadImageStr[];
extern char D_801003CC_storeImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, s32);

void LoadImage_80108B18(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003C0_loadImageStr, rect);
    D_80116440_gpuJtbPtr->unk8(D_80116440_gpuJtbPtr->unk20, rect, 8, p);
}

void func_80108B78(s32 rect, s32 p) {
    LibGpu_checkRECT_801088D4(D_801003CC_storeImageStr, rect);
    D_80116440_gpuJtbPtr->unk8(D_80116440_gpuJtbPtr->unk1C, rect, 8, p);
}
