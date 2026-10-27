// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_memset
#include "ctx.h"
#include "libgpu.h"
#include "banana.h"
#include "mini3_libgpu.h"

// Declared as taking 3 arguments (Sony's declaration in libc.h: void *memset()): the shipped code in this file needs
// it.
extern void *memset(void *, s32, s32);

void Banana_CaptionBuildGlyphs_80106DF0(BananaCaption *o) {
    BananaGlyph buf;
    RECT r;
    RECT r0;
    s32 i;

    memset(&r0, 0, 8);
    r0.x = o->vramX;
    r0.y = o->vramY;
    r0.w = 16;
    r0.h = 16;
    r = r0;

    for (i = 0; i < o->glyphCount; i++) {
        r.x = o->vramX + (i % 4) * 16;
        r.y = o->vramY + (i / 4) * 16;
        Banana_GlyphFromKrom_80106FA4(o, (u8 *)&o->text[i], (u16 *)&buf);
        LoadImage_80108B18(&r, (u32 *)&buf);
        o->tex[i] = buf;
        DrawSync_8010886C(0);
    }
}
