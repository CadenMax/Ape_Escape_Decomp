#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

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
extern void func_801254A0(RECT *, u32 *);
extern s16 func_80127F38(s32, s32);
extern s16 func_80127EF8(s32, s32, s32, s32);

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
            cx = ((u16 *)p)[2];
            cy = ((u16 *)p)[3];
        }
        w = ((u16 *)p)[4];
        h = ((u16 *)p)[5];
        r.x = cx;
        r.y = cy;
        r.w = w;
        r.h = h;
        p += 3;
        func_801254A0(&r, p);
        p = (u32 *)((s16 *)q + (s32)*q / 2);
        D_801403DE_timClutX = cx;
        D_801403E0_timClutY = cy;
        D_801403DC_timClutW = w;
        D_801403D2_timClutH = h;
        D_801403D4_timClut = func_80127F38(cx, cy);
    } else {
        D_801403DE_timClutX = D_801403E0_timClutY = D_801403DC_timClutW = D_801403D2_timClutH = D_801403D4_timClut = -1;
    }
    if (ix < 0) {
        ix = ((u16 *)p)[2];
        iy = ((u16 *)p)[3];
    }
    iw = ((u16 *)p)[4];
    ih = ((u16 *)p)[5];
    r.x = ix;
    r.y = iy;
    r.w = iw;
    r.h = ih;
    func_801254A0(&r, p + 3);
    D_801403EA_timImageX = ix;
    D_801403EC_timImageY = iy;
    D_801403E8_timImageW = iw;
    D_801403DA_timImageH = ih;
    D_801403E6_timTpage = func_80127EF8(flags & 7, 0, ix, iy);
    return 0;
}
