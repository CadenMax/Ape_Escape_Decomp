#include "ctx.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 tpage;
    u32 code;
    u32 xy;
    u32 uvclut;
    u32 wh;
} Prim;

typedef struct {
    u8 u, v, w, h;
    u16 clut;
    u16 tpage;
} SprDef;

extern Game D_800EC410_game;
extern SprDef D_800AF1C0_hudIconSprites[];

void Hud_DrawIcon_80046AEC(s32 icon, s32 x, s32 y, s32 semi) {

    Prim *p;
    SprDef *d;
    Tag *ot;
    u32 code;
    u32 xy;
    s32 buf;
    u32 tp = 0xE1000200;
    u32 mk = 0xFFFFFF;

    d = &D_800AF1C0_hudIconSprites[icon];
    semi = (semi != 0);
    code = (semi << 25) | 0x65000000;
    xy = (y << 16) | (x & 0xFFFF);
    p = D_800EC410_game.prim;
    buf = D_800EC410_game.bufIdx;
    p->len = 5;
    p->tpage = (d->tpage & 0x9FF) | tp;
    p->code = code;
    p->xy = xy;
    p->wh = (d->h << 16) | d->w;
    p->uvclut = (d->v << 8) | d->u | (d->clut << 16);
    ot = (Tag *)&D_800EC410_game.db[buf].otTerm;
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*(u32 *)ot & mk);
    *(u32 *)ot = (*(u32 *)ot & 0xFF000000) | ((u32)p & mk);
    p++;
    D_800EC410_game.prim = p;
}
