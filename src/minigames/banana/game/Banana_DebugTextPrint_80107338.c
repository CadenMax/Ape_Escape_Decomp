#include "ctx.h"
#include "libgpu.h"
#include "banana.h"

typedef struct {
    POLY_FT4 e[2];
} Row;

typedef struct {
    Row rows[256];
    u8 pad5000[0x30];
    s32 count;                          // glyph quads used this frame
    s32 vramX;                          // glyph cell area VRAM x (tx)
    s32 vramY;                          // glyph cell area VRAM y (ty)
} Obj;

extern s32 MoveImage_80108BD8(RECT *rect, s32 x, s32 y);

void Banana_DebugTextPrint_80107338(Obj *o, BananaDisp *a, s32 x, s32 y, u8 *str) {
    RECT r;
    s32 k = a->bufIndex;

    x *= 6;
    y *= 8;

    while (*str != 0) {
        r.x = (*str - 0x20) * 3 + 0x180;
        r.y = 0x1F0;
        r.w = 3;
        r.h = 8;
        MoveImage_80108BD8(&r, o->vramX + (o->rows[o->count].e[k].u0 >> 1),
                      o->vramY + o->rows[o->count].e[k].v0);
        ((POLY_FT4 *)&o->rows[o->count])[k].x0 = x;
        ((POLY_FT4 *)&o->rows[o->count])[k].y0 = y;
        ((POLY_FT4 *)&o->rows[o->count])[k].x1 = x + 6;
        ((POLY_FT4 *)&o->rows[o->count])[k].y1 = y;
        ((POLY_FT4 *)&o->rows[o->count])[k].x2 = x;
        ((POLY_FT4 *)&o->rows[o->count])[k].y2 = y + 8;
        ((POLY_FT4 *)&o->rows[o->count])[k].x3 = x + 6;
        ((POLY_FT4 *)&o->rows[o->count])[k].y3 = y + 8;
        str++;
        x += 6;

        if (++o->count >= 0x100) {
            break;
        }
    }
}
