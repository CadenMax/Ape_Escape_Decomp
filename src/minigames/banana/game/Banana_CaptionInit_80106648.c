#include "ctx.h"

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    PolyF4 bg[2];
    PolyFT4 ft[2][19];
    u8 pad[0x620 - 0x30 - 2 * 19 * 0x28];
    u16 x;                              // screen X of the bar text
    u16 y;                              // screen Y of the text
    u16 vramX;                          // glyph area in VRAM: x (RECT)
    u16 vramY;                          // glyph area in VRAM: y
    u16 vramW;                          // glyph area width (0x130)
    u16 vramH;                          // glyph area height (0x10)
    u8 pad2[0x2C5F - 0x62C];
    u8 glyphCount;                      // glyphs in the text
} Obj;

//  libgpu primitive macros; setlen/setcode must go through the P_TAG
// bitfield, or the prim pointer's +0x30 folds into the first two stores.
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define SetPolyF4(p) setlen(p, 5), setcode(p, 0x28)
#define SetPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3) \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), \
    (p)->x2 = (_x2), (p)->y2 = (_y2), (p)->x3 = (_x3), (p)->y3 = (_y3)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3) \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u1), (p)->v1 = (_v1), \
    (p)->u2 = (_u2), (p)->v2 = (_v2), (p)->u3 = (_u3), (p)->v3 = (_v3)
#define setUVWH(p, _u0, _v0, _w, _h) \
    setUV4(p, _u0, _v0, (_u0) + (_w), _v0, _u0, (_v0) + (_h), (_u0) + (_w), (_v0) + (_h))
#define getTPage(tp, abr, x, y) \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))

extern void Banana_CaptionClearVram_801068EC(Obj *);
extern void func_8010D830(void *, s32);
extern void func_8010D860(void *, s32);
extern void Banana_CaptionLayout_80106920(Obj *);

void Banana_CaptionInit_80106648(Obj *o, s16 x, s16 y, s16 tx, s16 ty) {
    s32 i, j;
    u8 bx, by;

    bx = tx;
    o->x = x;
    o->y = y;
    o->glyphCount = 0x13;
    o->vramW = 0x130;
    o->vramX = tx;
    o->vramH = 0x10;
    o->vramY = ty;
    Banana_CaptionClearVram_801068EC(o);
    by = ty;
    for (i = 0; ; i++) {
        if (i >= 2) return;
        SetPolyF4(&o->bg[i]);
        func_8010D830(&o->bg[i], 1);
        func_8010D860(&o->bg[i], 0);
        setRGB0(&o->bg[i], 0, 0, 0);
        setXY4(&o->bg[i], 0, y, 320, y, 0, y + 16, 320, y + 16);
        for (j = 0; j < 19; j++) {
            SetPolyFT4(&o->ft[i][j]);
            func_8010D830(&o->ft[i][j], 0);
            func_8010D860(&o->ft[i][j], 0);
            setRGB0(&o->ft[i][j], 128, 128, 128);
            // a byte offset, not o->ft[i][j]: the target keeps i * 0x2F8 as its own induction variable
            ((PolyFT4 *)((u8 *)o + (i * 0x2F8 + j * 0x28) + 0x30))->tpage = getTPage(2, 0, tx, ty);
            setUVWH(&o->ft[i][j], bx - tx / 64 * 64 + (j % 4) * 16, by - ty / 256 * 256 + (j / 4) * 16, 16, 16);
            Banana_CaptionLayout_80106920(o);
        }
    }
}
