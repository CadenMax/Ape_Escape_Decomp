#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 mode;
    Rect *crect;
    u32 *caddr;
    Rect *prect;
    u32 *paddr;
} TimImage;

extern s32 func_8010BF10(u32 *);
extern s32 func_8010BF20(TimImage *);
extern void LoadImage_80108B18(Rect *, u32 *);
extern void DrawSync_8010886C(s32);

s32 Banana_LoadTim_801019F8(tim, px, py, cx, cy, out)
    u32 *tim;
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
    Rect *out;
{
    TimImage img;
    s32 mul = 1;
    s32 mode;

    if (func_8010BF10(tim) == 0 && func_8010BF20(&img) != 0) {
        if (img.caddr != 0) {
            img.crect->x = cx;
            img.crect->y = cy;
            LoadImage_80108B18(img.crect, img.caddr);
            DrawSync_8010886C(0);
        }
        if (img.paddr != 0) {
            img.prect->x = px;
            img.prect->y = py;
            LoadImage_80108B18(img.prect, img.paddr);
            DrawSync_8010886C(0);
        }
    }
    mode = img.mode & 7;
    switch (mode) {
    case 0:
        mul <<= 2;
        break;
    case 1:
        mul <<= 1;
        break;
    case 2:
        break;
    }
    if (out == 0) {
        return mode;
    }
    {
        out->x = img.prect->x;
        out->y = img.prect->y;
        out->w = img.prect->w * mul;
        out->h = img.prect->h;
    }
    return mode;
}
