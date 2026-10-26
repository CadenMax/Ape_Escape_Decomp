#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// A TIM CLUT or image block header: the block's byte length, then its VRAM rectangle.
typedef struct {
    u32 bnum;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} TimBlockHdr;

extern s16 D_801403DE_timClutX;
extern s16 D_801403E0_timClutY;
extern s16 D_801403DC_timClutW;
extern s16 D_801403D2_timClutH;
extern s16 D_801403D4_timClut;
extern s16 D_801403EA_timImageX;
extern s16 D_801403EC_timImageY;
extern s16 D_801403E8_timImageW;
extern s16 D_801403DA_timImageH;
extern s16 D_801403E6_timTpage;
extern void LoadImage(RECT *, u32 *);
extern s16 GetClut(s32, s32);
extern s16 GetTPage(s32, s32, s32, s32);

s32 Ski_LoadTim_8011EC00(u32 *p, s16 ix, s16 iy, s16 cx, s16 cy) {
    RECT r;
    u32 flags;
    u32 *q;
    s16 iw;
    s16 ih;

    if (*p++ != 0x10) {
        return 1;
    }

    flags = *p++;
    if (flags & 8) {
        s16 w;
        s16 h;

        q = p;

        if (cx < 0) {
            cx = ((TimBlockHdr *)p)->x;
            cy = ((TimBlockHdr *)p)->y;
        }

        w = ((TimBlockHdr *)p)->w;
        h = ((TimBlockHdr *)p)->h;
        r.x = cx;
        r.y = cy;
        r.w = w;
        r.h = h;
        p += 3;
        LoadImage(&r, p);
        p = (u32 *)((s16 *)q + (s32)*q / 2);
        D_801403DE_timClutX = cx;
        D_801403E0_timClutY = cy;
        D_801403DC_timClutW = w;
        D_801403D2_timClutH = h;
        D_801403D4_timClut = GetClut(cx, cy);
    } else {
        D_801403DE_timClutX = D_801403E0_timClutY = D_801403DC_timClutW = D_801403D2_timClutH = D_801403D4_timClut = -1;
    }

    if (ix < 0) {
        ix = ((TimBlockHdr *)p)->x;
        iy = ((TimBlockHdr *)p)->y;
    }

    iw = ((TimBlockHdr *)p)->w;
    ih = ((TimBlockHdr *)p)->h;
    r.x = ix;
    r.y = iy;
    r.w = iw;
    r.h = ih;
    LoadImage(&r, p + 3);
    D_801403EA_timImageX = ix;
    D_801403EC_timImageY = iy;
    D_801403E8_timImageW = iw;
    D_801403DA_timImageH = ih;
    D_801403E6_timTpage = GetTPage(flags & 7, 0, ix, iy);
    return 0;
}
