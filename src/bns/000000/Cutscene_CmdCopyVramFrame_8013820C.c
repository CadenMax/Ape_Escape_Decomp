#include "ctx.h"
#include "tag24.h"
#include "game.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    s16 x, y; u16 w, h;
} Rect;

typedef struct {
    s16 x, y;
} Pos __attribute__((aligned(4)));

typedef struct {
    Rect r;
    u16 n;
} Arg;

extern Game D_800EC410_game;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

void Cutscene_CmdCopyVramFrame_8013820C(s32 arg0, Arg *arg1) {
    Rect r;
    Pos pos;
    u8 *prim;
    DrawBuf *buf;
    Tag *ot;
    s32 d;

    r = arg1->r;
    d = arg1->n;
    prim = D_800EC410_game.prim;
    D_800EC410_game.prim = prim;
    pos = *(Pos *)&r;
    r.x += r.w * d;
    func_8002B3A0(prim, &r, pos.x, pos.y);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410_game.prim = prim + 0x18;
}
