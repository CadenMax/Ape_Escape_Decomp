#include "ctx.h"

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    u8 *prim;
    Tag *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

extern Gfx D_800EC410;
extern void func_8002B400(void *, s32);
/* Full-screen black tile at the back of the ordering table, plus a draw-mode
 * packet from main's func_8002B400. */
void Briefing_DrawBlackBackground_80139748(void) {
    Tile *p = (Tile *)D_800EC410.prim;

    p->len = 3;
    *(u32 *)&p->r = 0;
    p->code = 0x60;
    p->x = 0;
    p->y = 0;
    p->w = 0x180;
    p->h = 0x100;
    {
        DrawBuf *buf = &D_800EC410.buf[D_800EC410.index];
        Tag *ot = &buf->ot[4095];
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    p++;
    func_8002B400(p, 1);
    {
        DrawBuf *buf = &D_800EC410.buf[D_800EC410.index];
        Tag *ot = &buf->ot[4095];
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    D_800EC410.prim = (u8 *)p + 0xC;
}
