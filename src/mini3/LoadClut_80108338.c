#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT16;

extern void LoadImage_80108B18(RECT16 *, u32 *);
extern u16 func_8010D7D0(s32, s32);

u16 LoadClut_80108338(u32 *clut, s32 x, s32 y) {
    RECT16 rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage_80108B18(&rect, clut);
    return func_8010D7D0(x, y);
}
