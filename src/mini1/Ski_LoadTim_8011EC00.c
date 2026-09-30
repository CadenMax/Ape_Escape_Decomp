#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

extern s16 D_800BCEA6_timClutX;
extern s16 D_800BCEA8_timClutY;
extern s16 D_800BCEA4_timClutW;
extern s16 D_800BCE9A_timClutH;
extern s16 D_800BCE9C_timClut;
extern s16 D_800BCEB2_timImageX;
extern s16 D_800BCEB4_timImageY;
extern s16 D_800BCEB0_timImageW;
extern s16 D_800BCEA2_timImageH;
extern s16 D_800BCEAE_timTpage;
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
        D_800BCEA6_timClutX = cx;
        D_800BCEA8_timClutY = cy;
        D_800BCEA4_timClutW = w;
        D_800BCE9A_timClutH = h;
        D_800BCE9C_timClut = func_80127F38(cx, cy);
    } else {
        D_800BCEA6_timClutX = D_800BCEA8_timClutY = D_800BCEA4_timClutW = D_800BCE9A_timClutH = D_800BCE9C_timClut = -1;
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
    D_800BCEB2_timImageX = ix;
    D_800BCEB4_timImageY = iy;
    D_800BCEB0_timImageW = iw;
    D_800BCEA2_timImageH = ih;
    D_800BCEAE_timTpage = func_80127EF8(flags & 7, 0, ix, iy);
    return 0;
}
