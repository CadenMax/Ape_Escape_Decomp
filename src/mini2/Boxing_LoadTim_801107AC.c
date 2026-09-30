#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

extern s16 D_800BCE5C_timClutX;
extern s16 D_800BCE5E_timClutY;
extern s16 D_800BCE5A_timClutW;
extern s16 D_800BCE52_timClutH;
extern s16 D_800BCE54_timClut;
extern s16 D_800BCE56_timImageH;
extern s16 D_800BCE64_timImageX;
extern s16 D_800BCE66_timImageY;
extern s16 D_800BCE62_timImageW;
extern s16 D_800BCE60_timTpage;
extern s16 D_800BCE78_timUv0;
extern s16 D_800BCE7A_timUv1;
extern s16 D_800BCE7C_timUv2;
extern s16 D_800BCE7E_timUv3;
extern u16 D_8012D0F8_timPixelsPerUnit[];
extern void func_80119990(RECT *, u32 *);
extern s16 func_8011C3A8(s32, s32);

s32 Boxing_LoadTim_801107AC(u32 *p, s16 ix, s16 iy, s16 cx, s16 cy) {
    RECT r;
    u32 flags;
    u32 *q;
    s32 iw;
    s32 ih;
    s32 x1, x2, x3;
    s32 u;
    s32 dv;
    s16 w;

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
        func_80119990(&r, p);
        p = (u32 *)((s16 *)q + (s32)*q / 2);
        D_800BCE5C_timClutX = cx;
        D_800BCE5E_timClutY = cy;
        D_800BCE5A_timClutW = w;
        D_800BCE52_timClutH = h;
        D_800BCE54_timClut = func_8011C3A8(cx, cy);
    } else {
        D_800BCE5C_timClutX = D_800BCE5E_timClutY = D_800BCE5A_timClutW = D_800BCE52_timClutH = D_800BCE54_timClut = -1;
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
    func_80119990(&r, p + 3);

    x1 = D_8012D0F8_timPixelsPerUnit[flags & 7] * (ix & 0x3F);
    D_800BCE56_timImageH = ih;
    dv = (ih - 1) << 8;
    x2 = iw * D_8012D0F8_timPixelsPerUnit[flags & 7];
    D_800BCE64_timImageX = ix;
    D_800BCE66_timImageY = iy;
    D_800BCE62_timImageW = iw;
    x3 = iw * D_8012D0F8_timPixelsPerUnit[flags & 7];
    D_800BCE60_timTpage = ((flags & 3) << 7) | ((iy & 0x100) >> 4) | ((ix & 0x3FF) >> 6) | ((iy & 0x200) << 2);
    u = ((iy & 0xFF) << 8) | x1;
    D_800BCE78_timUv0 = u;
    w = u - 1;
    D_800BCE7A_timUv1 = w + x2;
    w = u + dv;
    D_800BCE7C_timUv2 = w;
    w = w - 1;
    D_800BCE7E_timUv3 = w + x3;
    return 0;
}
