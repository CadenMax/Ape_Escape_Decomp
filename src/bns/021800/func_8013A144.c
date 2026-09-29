#include "ctx.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} Poly;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    Poly *prim;
    Tag *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    u8 pad[0x2C];
    s16 toggle;
} State;

extern Gfx D_800EC410;
extern State D_8013B9D8_textCursor;

void func_8013A144(s32 x, s32 y) {
    Poly *p = D_800EC410.prim;
    DrawBuf *buf = &D_800EC410.buf[D_800EC410.index];
    Tag *ot;
    Tile *t;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192-x;
    p->y0 = 128-y;
    p->x1 = 192;
    p->y1 = 128-y;
    p->x2 = 192-x;
    p->y2 = 128+y;
    p->x3 = 192;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_textCursor.toggle ? 0x190 : 0x180;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    ot = &buf->ot[4095];
    addPrim24(ot, p);
    p++;
    p->len = 9;
    p->code = 0x2D;
    p->x0 = 192;
    p->y0 = 128-y;
    p->x1 = 192+x;
    p->y1 = 128-y;
    p->x2 = 192;
    p->y2 = 128+y;
    p->x3 = 192+x;
    p->y3 = 128+y;
    p->tpage = D_8013B9D8_textCursor.toggle ? 0x193 : 0x183;
    p->u0 = 0;
    p->v0 = 0;
    p->u1 = 192;
    p->v1 = 0;
    p->u2 = 0;
    p->v2 = 255;
    p->u3 = 192;
    p->v3 = 255;
    addPrim24(ot, p);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 0;
    t->w = 0x180;
    t->h = 128-y;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 128+y;
    t->w = 0x180;
    t->h = 128-y;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 0;
    t->y = 0;
    t->w = 192-x;
    t->h = 0x100;
    addPrim24(ot, t);
    p++;
    t = (Tile *)p;
    *(u32 *)&t->r = 0;
    t->len = 3;
    t->code = 0x60;
    t->x = 192+x;
    t->y = 0;
    t->w = 192-x;
    t->h = 0x100;
    addPrim24(ot, t);
    p++;
    D_800EC410.prim = p;
}
