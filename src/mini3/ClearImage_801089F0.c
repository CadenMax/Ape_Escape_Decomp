#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 (*addque2)(s32, void *, s32, s32);
    s32 clr;
} GpuCw;

extern GpuCw *D_80116440;
extern char D_801003A8[];
extern char D_801003B4[];
extern void func_801088D4(char *, RECT16 *);

s32 ClearImage_801089F0(RECT16 *rect, u8 r, u8 g, u8 b) {
    func_801088D4(D_801003A8, rect);
    return D_80116440->addque2(D_80116440->clr, rect, 8, (b << 16) | (g << 8) | r);
}

s32 func_80108A80(RECT16 *rect, u8 r, u8 g, u8 b) {
    func_801088D4(D_801003B4, rect);
    return D_80116440->addque2(D_80116440->clr, rect, 8, 0x80000000 | (b << 16) | (g << 8) | r);
}
