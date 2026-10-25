#include "ctx.h"
#include "libgpu.h"

extern void LoadImage_80108B18(RECT *, u32 *);
extern u16 GetClut(s32, s32);

u16 LoadClut_80108338(u32 *clut, s32 x, s32 y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage_80108B18(&rect, clut);
    return GetClut(x, y);
}
