#include "ctx.h"
//  libgpu primitive macros (libgpu.h); setlen/setcode must go through the P_TAG
// bitfield, or the prim pointer's +0x30 folds into the first two stores.
#include "libgpu.h"

typedef struct {
    POLY_F4 bg[2];
    POLY_FT4 ft[2][19];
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

extern void Banana_CaptionClearVram_801068EC(Obj *);
extern void SetSemiTrans(void *, s32);
extern void SetShadeTex(void *, s32);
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
        setPolyF4(&o->bg[i]);
        SetSemiTrans(&o->bg[i], 1);
        SetShadeTex(&o->bg[i], 0);
        setRGB0(&o->bg[i], 0, 0, 0);
        setXY4(&o->bg[i], 0, y, 320, y, 0, y + 16, 320, y + 16);

        for (j = 0; j < 19; j++) {
            setPolyFT4(&o->ft[i][j]);
            SetSemiTrans(&o->ft[i][j], 0);
            SetShadeTex(&o->ft[i][j], 0);
            setRGB0(&o->ft[i][j], 128, 128, 128);
            // a byte offset, not o->ft[i][j]: the target keeps i * 0x2F8 as its own induction variable
            ((POLY_FT4 *)((u8 *)o + (i * sizeof(o->ft[0]) + j * sizeof(POLY_FT4)) + offsetof(Obj, ft)))->tpage = getTPage(2, 0, tx, ty);
            setUVWH(&o->ft[i][j], bx - tx / 64 * 64 + (j % 4) * 16, by - ty / 256 * 256 + (j / 4) * 16, 16, 16);
            Banana_CaptionLayout_80106920(o);
        }
    }
}
