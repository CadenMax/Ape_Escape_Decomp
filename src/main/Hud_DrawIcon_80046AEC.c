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
extern SprDef D_800AF1C0[];

void Hud_DrawIcon_80046AEC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {

    Prim *p;
    SprDef *d;
    Tag *ot;
    u32 code;
    u32 xy;
    s32 t;
    u32 tp = 0xE1000200;
    u32 mk = 0xFFFFFF;

    d = &D_800AF1C0[arg0];
    arg3 = (arg3 != 0);
    code = (arg3 << 25) | 0x65000000;
    xy = (arg2 << 16) | (arg1 & 0xFFFF);
    p = D_800EC410_game.prim;
    t = D_800EC410_game.bufIdx;
    p->len = 5;
    p->tpage = (d->tpage & 0x9FF) | tp;
    p->code = code;
    p->xy = xy;
    p->wh = (d->h << 16) | d->w;
    p->uvclut = (d->v << 8) | d->u | (d->clut << 16);
    ot = (Tag *)&D_800EC410_game.db[t].otTerm;
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*(u32 *)ot & mk);
    *(u32 *)ot = (*(u32 *)ot & 0xFF000000) | ((u32)p & mk);
    p++;
    D_800EC410_game.prim = p;
}
