#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern void func_80107810(void *, s32, s32);
extern void Banana_GlyphFromKrom_80106FA4(BananaCaption *, u16 *, BananaGlyph *);
extern void LoadImage_80108B18(RECT *, void *);
extern void DrawSync_8010886C(s32);

void Banana_CaptionBuildGlyphs_80106DF0(BananaCaption *o) {
    BananaGlyph buf;
    RECT r;
    RECT r0;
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
