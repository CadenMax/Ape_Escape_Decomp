#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern u16 D_801391B6_fadeState;
extern s16 D_801391B8_fadeLevel;

s32 MonkeyBook_DrawFade_80138C44(void) {
    u8 *p = D_800EC414_gamePrim;
    s32 c; s32 tp = 0x40;

    if ((u16)(D_801391B6_fadeState - 3) < 2) {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8_fadeLevel * 17;
    } else {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8_fadeLevel * 255 / 30;
    }

    ((Tile *)p)->len = 3;
    ((Tile *)p)->code = 0x62;
    ((Tile *)p)->w = 0x180;
    ((Tile *)p)->x = 0;
    ((Tile *)p)->y = 0;
    ((Tile *)p)->h = 0x100;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p += sizeof(Tile);
    ((Tpage *)p)->len = 1;
    ((Tpage *)p)->code = 0xE1000200 | tp;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }

    p += sizeof(Tpage);
    D_800EC410_game.prim = p;
    return 0;
}
