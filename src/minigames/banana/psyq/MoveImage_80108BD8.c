#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct { u32 a, b; } W2;

typedef struct {
    s32 unk0;
    s32 addque;                         // LIBGPU sys.o _addque (GPU jump table +0x4)
    s32 (*addque2)(s32, void *, s32, s32); // LIBGPU sys.o _addque2 (GPU jump table +0x8)
    s32 clr;                            // LIBGPU sys.o _clr (GPU jump table +0xC)
    s32 ctl;                            // LIBGPU sys.o _ctl (GPU jump table +0x10)
    s32 cwb;                            // LIBGPU sys.o _cwb (GPU jump table +0x14)
    s32 cwc;                            // LIBGPU sys.o _cwc (GPU jump table +0x18)
    s32 drs;                            // LIBGPU sys.o _drs (GPU jump table +0x1C)
    s32 dws;                            // LIBGPU sys.o _dws (GPU jump table +0x20)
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
    return D_80116440_gpuJtbPtr->addque2(D_80116440_gpuJtbPtr->cwc, &D_801164E0_com, 0x14, 0);
}
