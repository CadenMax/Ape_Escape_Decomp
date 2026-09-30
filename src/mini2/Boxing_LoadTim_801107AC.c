#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

extern s16 D_800BCE5C;
extern s16 D_800BCE5E;
extern s16 D_800BCE5A;
extern s16 D_800BCE52;
extern s16 D_800BCE54;
extern s16 D_800BCE56;
extern s16 D_800BCE64;
extern s16 D_800BCE66;
extern s16 D_800BCE62;
extern s16 D_800BCE60;
extern s16 D_800BCE78;
extern s16 D_800BCE7A;
extern s16 D_800BCE7C;
extern s16 D_800BCE7E;
extern u16 D_8012D0F8[];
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
        D_800BCE5C = cx;
        D_800BCE5E = cy;
        D_800BCE5A = w;
        D_800BCE52 = h;
        D_800BCE54 = func_8011C3A8(cx, cy);
    } else {
        D_800BCE5C = D_800BCE5E = D_800BCE5A = D_800BCE52 = D_800BCE54 = -1;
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

    x1 = D_8012D0F8[flags & 7] * (ix & 0x3F);
    D_800BCE56 = ih;
    dv = (ih - 1) << 8;
    x2 = iw * D_8012D0F8[flags & 7];
    D_800BCE64 = ix;
    D_800BCE66 = iy;
    D_800BCE62 = iw;
    x3 = iw * D_8012D0F8[flags & 7];
    D_800BCE60 = ((flags & 3) << 7) | ((iy & 0x100) >> 4) | ((ix & 0x3FF) >> 6) | ((iy & 0x200) << 2);
    u = ((iy & 0xFF) << 8) | x1;
    D_800BCE78 = u;
    w = u - 1;
    D_800BCE7A = w + x2;
    w = u + dv;
    D_800BCE7C = w;
    w = w - 1;
    D_800BCE7E = w + x3;
    return 0;
}
