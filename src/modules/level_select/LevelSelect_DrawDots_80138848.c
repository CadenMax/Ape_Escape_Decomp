#include "ctx.h"
#include "game.h"

typedef struct {
    u8 tag[3], len;
    u32 color;
    s16 x, y;
} Dot;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

extern Game D_800EC410_game;
extern Dot *D_800EC414_gamePrim;

// Draws 300 white 1x1 tiles at positions from a 9-bit LCG (x, y in 0..511,
// the same sequence every call), at ot[4095]. Nothing in this module calls it.
void LevelSelect_DrawDots_80138848(void) {
    s32 state = 0, i = 0;
    Dot *p = D_800EC410_game.prim;
    DrawBuf *buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    Tag *ot = &buf->ot[4095];

    do {
        s32 x;

        state = (state * 87 + 1) & 511;
        x = state;
        state = (state * 87 + 1) & 511;
        p->color = 0xFFFFFF;
        p->len = 2;
        ((u8 *)&p->color)[3] = 0x68;
        p->x = x;
        p->y = state;
        addPrim24(ot, p);
        p++;
        i++;
    } while (i < 300);

    D_800EC414_gamePrim = p;
}
