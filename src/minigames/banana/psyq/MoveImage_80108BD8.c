#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct { u32 a, b; } W2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 (*unk8)(s32, void *, s32, s32);
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Unk80116440;

extern Unk80116440 *D_80116440_gpuJtbPtr;
typedef struct { u32 tag; u32 cmd; u32 xy; u32 dst; u32 wh; } Param;
extern Param D_801164E0_com;
extern char D_801003D8_moveImageStr[];
extern void LibGpu_checkRECT_801088D4(char *, RECT16 *);

s32 MoveImage_80108BD8(RECT16 *rect, s32 x, s32 y) {
    LibGpu_checkRECT_801088D4(D_801003D8_moveImageStr, rect);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    D_801164E0_com.xy = ((W2 *)rect)->a;
    D_801164E0_com.dst = (y << 16) | (x & 0xFFFF);
    D_801164E0_com.wh = ((W2 *)rect)->b;
    return D_80116440_gpuJtbPtr->unk8(D_80116440_gpuJtbPtr->unk18, &D_801164E0_com, 0x14, 0);
}
