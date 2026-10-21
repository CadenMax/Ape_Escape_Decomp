#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0, w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Mode;

extern Game D_800EC410_game;
extern s16 D_8013783A_fadeLevel;
extern s16 D_80137838_fadeState;

// Full-screen tile with intensity fadeLevel * 255 / 30, blended additively
// (white) in fade states 0 and 3 and subtractively (black) otherwise.
s32 Title_DrawFade_801375DC(void) {
    u8 *prim = D_800EC410_game.prim;
    s32 c = D_8013783A_fadeLevel * 255 / 30;

    ((Tile *)prim)->len = 3;
    ((Tile *)prim)->code = 0x62;
    ((Tile *)prim)->w = 0x180;
    ((Tile *)prim)->x0 = 0;
    ((Tile *)prim)->y0 = 0;
    ((Tile *)prim)->h = 0x100;
    ((Tile *)prim)->r0 = ((Tile *)prim)->g0 = ((Tile *)prim)->b0 = c;
    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 0x10;

    if (D_80137838_fadeState == 0 || D_80137838_fadeState == 3) {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000220;
    } else {
        ((Mode *)prim)->len = 1;
        ((Mode *)prim)->code = 0xE1000240;
    }

    {
        Tag *ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)prim << 8);
        setaddr24(prim, t);
    }

    prim += 8;
    D_800EC410_game.prim = prim;
    return 0;
}
