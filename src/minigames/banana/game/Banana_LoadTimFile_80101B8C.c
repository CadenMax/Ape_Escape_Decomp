#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u32 mode;
    RECT *crect;
    u32 *caddr;
    RECT *prect;
    u32 *paddr;
} TimImage;

extern s32 OpenTIM(u32 *);
extern void Banana_ReadFile_80101D78(char *, void *, u32);
extern s32 ReadTIM(TimImage *);
extern void LoadImage_80108B18(RECT *, u32 *);
extern void DrawSync_8010886C(s32);

s32 Banana_LoadTimFile_80101B8C(name, px, py, cx, cy, out)
    char *name;
    s16 px;
    s16 py;
    s16 cx;
    s16 cy;
    RECT *out;
{
    RECT *o = out;
    struct {
        u8 data[0x18000];               // the file
        TimImage img;                   // ReadTIM's result
    } buf;

    TimImage *img;
    s32 mul;
    s32 mode;

    Banana_ReadFile_80101D78(name, buf.data, sizeof(buf.data));
    img = &buf.img;
    mul = 1;

    if (OpenTIM((u32 *)buf.data) == 0 && ReadTIM(img) != 0) {
        if (img->caddr != 0) {
            img->crect->x = cx;
            img->crect->y = cy;
            LoadImage_80108B18(img->crect, img->caddr);
            DrawSync_8010886C(0);
        }

        if (img->paddr != 0) {
            img->prect->x = px;
            img->prect->y = py;
            LoadImage_80108B18(img->prect, img->paddr);
            DrawSync_8010886C(0);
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
