#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u8 data[0x200];
} Blk;

typedef struct {
    u8 pad0[0x624];
    u16 vramX;                          // glyph area in VRAM: x (RECT)
    u16 vramY;                          // glyph area in VRAM: y
    u8 pad628[4];
    Blk tex[19];                        // 16x16 16-bit glyph images (Banana_CaptionHighlight_80106A50 tex)
    u16 text[24];                       // Shift-JIS caption text (2 bytes per glyph)
    u8 pad2C5C[3];
    u8 glyphCount;                      // glyphs in the text
} Obj;

extern void func_80107810(void *, s32, s32);
extern void Banana_GlyphFromKrom_80106FA4(Obj *, u16 *, Blk *);
extern void LoadImage_80108B18(Rect *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionBuildGlyphs_80106DF0(Obj *o) {
    Blk buf;
    Rect r;
    Rect r0;
    s32 i;

    func_80107810(&r0, 0, 8);
    r0.x = o->vramX;
    r0.y = o->vramY;
    r0.w = 16;
    r0.h = 16;
    r = r0;

    for (i = 0; i < o->glyphCount; i++) {
        r.x = o->vramX + (i % 4) * 16;
        r.y = o->vramY + (i / 4) * 16;
        Banana_GlyphFromKrom_80106FA4(o, &o->text[i], &buf);
        LoadImage_80108B18(&r, &buf);
        o->tex[i] = buf;
        DrawSync_8010886C(0);
    }
}
