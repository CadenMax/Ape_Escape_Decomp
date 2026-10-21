#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y, w, h;
} Tile;

typedef struct {
    u8 tag[3], len;
    u32 code;
} Mode;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Sprt;

extern Game D_800EC410_game;
extern u8 D_80139200_stageOrder[];
extern s16 D_801391BA_stageIdx;
extern s32 Save_StageStatus_80096660(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }

// Two 48x48 marks (x 0x32 and 0x11E, y 0x10) drawn on 21 of every 40 frames, only while the shown level's Save_StageStatus is
// >= 2 (completed: every monkey caught, except levels 0x11, 0x16 and 0x18-0x1D, where the required ones are enough, and 0x1E,
// which is 2 on any clear; Stage_UpdateClearStatus_80097CDC).
s32 MonkeyBook_DrawClearMarks_80137D40(void) {
    Sprt *t;

    t = (Sprt *)D_800EC410_game.prim;

    if (Save_StageStatus_80096660(D_80139200_stageOrder[D_801391BA_stageIdx]) < 2) {
        return 0;
    }

    if (D_800EC410_game.frame % 40 > 20) {
        return 0;
    }

    {
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x32;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t++;
        t->len = 4;
        t->code = 0x65;
        t->clut = 0x3F9C;
        t->x = 0x11E;
        t->y = 0x10;
        t->w = 0x30;
        t->h = 0x30;
        t->u = 0;
        t->v = 0;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t++;
        ((Mode *)t)->len = 1;
        ((Mode *)t)->code = 0xE1000207;
        addp(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, t);
        t = (Sprt *)((u8 *)t + 8);
        D_800EC410_game.prim = (u8 *)t;
    }

    return 0;
}
