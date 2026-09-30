#include "ctx.h"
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
    s16 x, y, w, h;
} Rect;

extern Game D_800EC410_game;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

void NewGadget_CopyVramTile_80137D48(s32 arg0) {
    u8 *prim = D_800EC410_game.prim;
    DrawBuf *buf;
    Tag *ot;
    Rect r;

    r.w = 0x10;
    r.h = 0x40;
    r.x = 0x230;
    r.y = arg0 * 64 + 0x40;
    func_8002B3A0(prim, &r, 0x230, 0);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410_game.prim = prim + 0x18;
}
