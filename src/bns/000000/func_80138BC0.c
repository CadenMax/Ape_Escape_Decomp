#include "ctx.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    Rect clip;
    s16 ofs[2];
    u8 pad[0x5C - 0xC];
} DrawEnv;

typedef struct {
    Rect disp;
    u8 pad[0xC];
} DispEnv;

typedef struct {
    DrawEnv draw;
    DispEnv disp;
    Tag ot[0x1000];
    u8 pad[8];
} DrawBuf;

typedef struct {
    u32 ot[0x1000];
    u8 pad[0x78];
} OtBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    union {
        DrawBuf buf[2];
        struct { u8 pad[0x70]; OtBuf ob[2]; } s;
    } u;
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;


#define getTPage(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
#define _get_mode(dfe, dtd, tpage) ((0xe1000000)|((dtd)?0x0200:0)|((dfe)?0x0400:0)|((tpage)&0x9ff))

extern GfxCtx D_800EC410;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

void func_80138BC0(void) {
    GfxCtx *g = &D_800EC410;
    u8 *p = g->prim;
    u8 *q;
    s32 y = g->u.buf[g->bufIdx].disp.disp.y;

    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x67;
    ((Sprt *)p)->x = 0x100;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->w = 0x80;
    ((Sprt *)p)->h = 0x100;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    { OtBuf *bb = g->u.s.ob; u32 *ot = &bb[g->bufIdx].ot[0]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Tpage *)q)->len = 1;
    ((Tpage *)q)->code = _get_mode(0, 1, getTPage(2, 0, 0x100, y));
    { OtBuf *bb = g->u.s.ob; u32 *ot = &bb[g->bufIdx].ot[0]; addPrim24(ot, q); }
    p = q + sizeof(Tpage); q = 0;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x67;
    ((Sprt *)p)->x = 0;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->w = 0x100;
    ((Sprt *)p)->h = 0x100;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    { OtBuf *bb = g->u.s.ob; u32 *ot = &bb[g->bufIdx].ot[0]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Tpage *)q)->len = 1;
    ((Tpage *)q)->code = _get_mode(0, 1, getTPage(2, 0, 0, y));
    { OtBuf *bb = g->u.s.ob; u32 *ot = &bb[g->bufIdx].ot[0]; addPrim24(ot, q); }
    p = q + sizeof(Tpage); q = 0;
    g->prim = p;
}
