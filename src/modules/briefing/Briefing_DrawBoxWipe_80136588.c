#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

extern Game D_800EC410_game;
extern s16 D_8013AF4C_boxWipe;

#define TILE_HEAD(p) \
    (p)->b = 0; \
    (p)->g = 0; \
    (p)->r = 0; \
    (p)->len = 3; \
    (p)->code = 0x60

static inline void addp(Tag *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

s32 Briefing_DrawBoxWipe_80136588(s16 d) {
    s32 dir = d;
    Tile *p = D_800EC410_game.prim;
    s32 off;
    s32 q;

    off = (dir < 0) ? 0x100 : 0;
    TILE_HEAD(p);
    p->x = 0;
    p->w = 0x180;
    p->y = off + (D_8013AF4C_boxWipe + 0x6A);
    p->h = 0x88 - D_8013AF4C_boxWipe;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p++;
    TILE_HEAD(p);
    p->x = 0;
    p->y = off;
    p->w = 0x180;
    p->h = 0x6A - D_8013AF4C_boxWipe;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p++;
    TILE_HEAD(p);
    p->x = 0;
    p->y = off;
    p->h = 0x100;
    p->w = 0xC0 - (D_8013AF4C_boxWipe * 384) / 152;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p++;
    TILE_HEAD(p);
    q = (D_8013AF4C_boxWipe * 384) / 152;
    p->y = off;
    p->h = 0x100;
    p->x = q + 0xC0;
    p->w = 0xC0 - q;
    {
        DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        Tag *ot = buf->ot;
        addp(ot, p);
    }

    p++;
    D_800EC410_game.prim = p;

    switch (dir) {
    case 0:
        D_8013AF4C_boxWipe = 0;
        break;
    case 1:
        D_8013AF4C_boxWipe += 2;
        if (D_8013AF4C_boxWipe >= 0x4D) {
            D_8013AF4C_boxWipe = 0x4C;
            return 1;
        }
        break;
    case -1:
        D_8013AF4C_boxWipe -= 2;
        if (D_8013AF4C_boxWipe < 0) {
            D_8013AF4C_boxWipe = 0;
            return -1;
        }
        break;
    }

    return 0;
}
