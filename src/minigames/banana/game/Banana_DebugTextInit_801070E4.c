#include "ctx.h"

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
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} F4;

typedef struct {
    FT4 e[2];
} Row;

typedef struct {
    Row rows[256];
    F4 bg[2];                           // black F4 box behind the text, one per buffer
    s32 count;                          // glyph quads used this frame
    s32 vramX;                          // glyph cell area VRAM x (tx)
    s32 vramY;                          // glyph cell area VRAM y (ty)
    s32 clutX;                          // CLUT x (cx)
    s32 clutY;                          // CLUT y (cy)
} Obj;

#define setlen(p, _len) (((u8 *)(p))[3] = (u8)(_len))
#define setcode(p, _code) (((u8 *)(p))[7] = (u8)(_code))
#define getTPage(tp, abr, x, y) \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3f))

extern void func_8010D830(void *, s32);
extern void func_8010D860(void *, s32);

void Banana_DebugTextInit_801070E4(Obj *o, s32 tx, s32 ty, s32 cx, s32 cy) {
    s32 i, j;
    F4 *f;
    FT4 *q;

    o->count = 0;
    o->vramX = tx;
    o->vramY = ty;
    o->clutX = cx;
    o->clutY = cy;
    i = 0;
    while (1) {
        if (i >= 2) {
            break;
        }
        f = (F4 *)((u8 *)o + i * sizeof(F4) + 0x5000);
        { s32 c = 0x28; setlen(f, 5); setcode(f, c); }

        func_8010D830(&o->bg[i], 1);
        func_8010D860(&o->bg[i], 0);
        f->r0 = 0;
        f->g0 = 0;
        f->b0 = 0;
        f->x0 = 0x28;
        f->y0 = 0xC;
        f->x1 = 0xE8;
        f->y1 = 0xC;
        f->x2 = 0x28;
        f->y2 = 0x4C;
        f->x3 = 0xE8;
        f->y3 = 0x4C;
        j = 0;
        while (1) {
            if (j >= 256) {
                break;
            }
            q = (FT4 *)(i * sizeof(FT4) + (s32)&o->rows[j]);
            setlen(q, 9);
            setcode(q, 0x2C);
            func_8010D830(q, 0);
            func_8010D860(q, 0);
            q->r0 = 0x80;
            q->g0 = 0x80;
            q->b0 = 0x80;
            o->rows[j].e[i].tpage = getTPage(1, 0, tx, ty);
            q->u0 = (j % 20) * 6;
            q->v0 = (j / 20) * 8;
            q->u1 = (j % 20) * 6 + 6;
            q->v1 = (j / 20) * 8;
            q->u2 = (j % 20) * 6;
            q->v2 = (j / 20) * 8 + 8;
            q->u3 = (j % 20) * 6 + 6;
            q->v3 = (j / 20) * 8 + 8;
            o->rows[j].e[i].clut = getClut(cx, cy);
            j++;
        }
        i++;
    }
}
