#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_801403DE_timClutX = 0;
s16 D_801403E0_timClutY = 0;
s16 D_801403DC_timClutW = 0;
s16 D_801403D2_timClutH = 0;
s16 D_801403EA_timImageX = 0;
s16 D_801403EC_timImageY = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_801403D4_timClut = 0;
s16 D_801403DA_timImageH = 0;
s16 D_801403E6_timTpage = 0;
s16 D_801403E8_timImageW = 0;

// A TIM CLUT or image block header: the block's byte length, then its VRAM rectangle.
typedef struct {
    u32 bnum;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} TimBlockHdr;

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
