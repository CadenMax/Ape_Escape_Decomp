#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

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
} FT4;

typedef struct {
    FT4 e[2];
} Row;

typedef struct {
    Row rows[256];
    u8 pad5000[0x30];
    s32 count;                          // glyph quads used this frame
    s32 vramX;                          // glyph cell area VRAM x (tx)
    s32 vramY;                          // glyph cell area VRAM y (ty)
} Obj;

typedef struct {
    u8 pad[0x84];
    u8 bufIndex;                        // display double-buffer index (Banana_Disp* +0x84)
} Arg;

extern void MoveImage_80108BD8(Rect *, s32, s32);

void Banana_DebugTextPrint_80107338(Obj *o, Arg *a, s32 x, s32 y, u8 *str) {
    Rect r;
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
        ((FT4 *)&o->rows[o->count])[k].x0 = x;
        ((FT4 *)&o->rows[o->count])[k].y0 = y;
        ((FT4 *)&o->rows[o->count])[k].x1 = x + 6;
        ((FT4 *)&o->rows[o->count])[k].y1 = y;
        ((FT4 *)&o->rows[o->count])[k].x2 = x;
        ((FT4 *)&o->rows[o->count])[k].y2 = y + 8;
        ((FT4 *)&o->rows[o->count])[k].x3 = x + 6;
        ((FT4 *)&o->rows[o->count])[k].y3 = y + 8;
        str++;
        x += 6;

        if (++o->count >= 0x100) {
            break;
        }
    }
}
