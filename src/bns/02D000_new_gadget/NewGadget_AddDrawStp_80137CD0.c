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

extern Game D_800EC410_game;
extern void func_8002B400(u8 *, s32);

void NewGadget_AddDrawStp_80137CD0(void) {
    u8 *prim = D_800EC410_game.prim;
    DrawBuf *buf;
    Tag *ot;

    func_8002B400(prim, 1);
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410_game.prim = prim + 0xC;
}
