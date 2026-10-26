#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

extern s32 MoveImage_80108BD8(RECT *rect, s32 x, s32 y);

void Banana_DebugTextPrint_80107338(BananaDebugText *o, BananaDisp *a, s32 x, s32 y, u8 *str, s32 unused) {
    RECT r;
    s32 k = a->bufIndex;

    x *= 6;
    y *= 8;

    while (*str != 0) {
        r.x = (*str - 0x20) * 3 + 0x180;
        r.y = 0x1F0;
        r.w = 3;
        r.h = 8;
        MoveImage_80108BD8(&r, o->vramX + (o->glyphs[o->count][k].u0 >> 1),
                      o->vramY + o->glyphs[o->count][k].v0);
        // (&glyphs[count][0])[k]: the row's first quad indexed by k, which the bytes address differently from
        // glyphs[count][k] in the read above
        (&o->glyphs[o->count][0])[k].x0 = x;
        (&o->glyphs[o->count][0])[k].y0 = y;
        (&o->glyphs[o->count][0])[k].x1 = x + 6;
        (&o->glyphs[o->count][0])[k].y1 = y;
        (&o->glyphs[o->count][0])[k].x2 = x;
        (&o->glyphs[o->count][0])[k].y2 = y + 8;
        (&o->glyphs[o->count][0])[k].x3 = x + 6;
        (&o->glyphs[o->count][0])[k].y3 = y + 8;
        str++;
        x += 6;

        if (++o->count >= 0x100) {
            break;
        }
    }
}
