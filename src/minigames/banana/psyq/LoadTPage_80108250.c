#include "ctx.h"
#include "libgpu.h"

extern void LoadImage_80108B18(RECT *, u32 *);
extern u16 GetTPage(s32, s32, s32, s32);

u16 LoadTPage_80108250(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.h = h;

    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }

    LoadImage_80108B18(&rect, pix);
    return GetTPage(tp, abr, x, y);
}
