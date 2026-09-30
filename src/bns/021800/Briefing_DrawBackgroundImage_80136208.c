#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

extern Game D_800EC410_game;

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 Briefing_DrawBackgroundImage_80136208(void) {
    Game *g = &D_800EC410_game;
    u8 *p = g->prim;
    u8 *q;

    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = 0;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    ((Sprt *)p)->w = 0xFF;
    ((Sprt *)p)->h = 0xF0;
    ((Sprt *)p)->clut = 0x3C5C;
    { DrawBuf *bb = (DrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Mode *)q)->len = 1;
    ((Mode *)q)->code = 0xE1000307;
    { DrawBuf *bb = (DrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, q); }
    p = q + sizeof(Mode); q = 0;
    *(u32 *)&((Sprt *)p)->r = 0x808080;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x64;
    ((Sprt *)p)->x = 0xFF;
    ((Sprt *)p)->y = 0;
    ((Sprt *)p)->u = 0;
    ((Sprt *)p)->v = 0;
    ((Sprt *)p)->w = 0x80;
    ((Sprt *)p)->h = 0xF0;
    ((Sprt *)p)->clut = 0x3C5C;
    { DrawBuf *bb = (DrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, p); }
    q = p + sizeof(Sprt); p = 0;
    ((Mode *)q)->len = 1;
    ((Mode *)q)->code = 0xE100030B;
    { DrawBuf *bb = (DrawBuf *)g->db[0].ot; u32 *ot = &bb[g->bufIdx].ot[0xFFF]; addPrim24(ot, q); }
    p = q + sizeof(Mode); q = 0;
    g->prim = p;
    return 0;
}
