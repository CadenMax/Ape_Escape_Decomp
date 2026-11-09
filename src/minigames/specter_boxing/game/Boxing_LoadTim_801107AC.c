#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80135D60_timClutX = 0;
s16 D_80135D62_timClutY = 0;
s16 D_80135D5E_timClutW = 0;
s16 D_80135D56_timClutH = 0;
s16 D_80135D68_timImageX = 0;
s16 D_80135D6A_timImageY = 0;
u16 D_8012D0F8_timPixelsPerUnit[] = { 4, 2, 1, 1, 1, 1, 1, 1 };

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135D58_timClut = 0;
s16 D_80135D5A_timImageH = 0;
s16 D_80135D64_timTpage = 0;
s16 D_80135D66_timImageW = 0;
s16 D_80135D7C_timUv0 = 0;
s16 D_80135D7E_timUv1 = 0;
s16 D_80135D80_timUv2 = 0;
s16 D_80135D82_timUv3 = 0;

// A TIM CLUT or image block header: the block's byte length, then its VRAM rectangle.
typedef struct {
    u32 bnum;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} TimBlockHdr;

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
        D_80135D60_timClutX = cx;
        D_80135D62_timClutY = cy;
        D_80135D5E_timClutW = w;
        D_80135D56_timClutH = h;
        D_80135D58_timClut = GetClut(cx, cy);
    } else {
        D_80135D60_timClutX = D_80135D62_timClutY = D_80135D5E_timClutW = D_80135D56_timClutH = D_80135D58_timClut = -1;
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

    x1 = D_8012D0F8_timPixelsPerUnit[flags & 7] * (ix & 0x3F);
    D_80135D5A_timImageH = ih;
    dv = (ih - 1) << 8;
    x2 = iw * D_8012D0F8_timPixelsPerUnit[flags & 7];
    D_80135D68_timImageX = ix;
    D_80135D6A_timImageY = iy;
    D_80135D66_timImageW = iw;
    x3 = iw * D_8012D0F8_timPixelsPerUnit[flags & 7];
    D_80135D64_timTpage = ((flags & 3) << 7) | ((iy & 0x100) >> 4) | ((ix & 0x3FF) >> 6) | ((iy & 0x200) << 2);
    u = ((iy & 0xFF) << 8) | x1;
    D_80135D7C_timUv0 = u;
    w = u - 1;
    D_80135D7E_timUv1 = w + x2;
    w = u + dv;
    D_80135D80_timUv2 = w;
    w = w - 1;
    D_80135D82_timUv3 = w + x3;
    return 0;
}
