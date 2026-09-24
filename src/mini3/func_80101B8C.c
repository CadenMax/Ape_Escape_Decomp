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
extern void func_80101D78(char *, void *, u32);
extern s32 func_8010BF20(TimImage *);
extern void func_80108B18(Rect *, u32 *);
extern void func_8010886C(s32);

s32 func_80101B8C(name, px, py, cx, cy, out)
    char *name;
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
    Rect *out;
{
    Rect *o = out;
    u8 buf[0x18000 + sizeof(TimImage)];
    TimImage *img;
    s32 mul;
    s32 mode;

    func_80101D78(name, buf, 0x18000);
    img = (TimImage *)(buf + 0x18000);
    mul = 1;
    if (func_8010BF10((u32 *)buf) == 0 && func_8010BF20(img) != 0) {
        if (img->caddr != 0) {
            img->crect->x = cx;
            img->crect->y = cy;
            func_80108B18(img->crect, img->caddr);
            func_8010886C(0);
        }
        if (img->paddr != 0) {
            img->prect->x = px;
            img->prect->y = py;
            func_80108B18(img->prect, img->paddr);
            func_8010886C(0);
        }
    }
    mode = img->mode & 7;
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
    if (o != 0) {
        o->x = img->prect->x;
        o->y = img->prect->y;
        o->w = img->prect->w * mul;
        o->h = img->prect->h;
    }
    return mode;
}
