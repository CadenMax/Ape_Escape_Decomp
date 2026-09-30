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

extern Game D_800EC410;
extern void func_8002B400(u8 *, s32);

void NewGadget_AddDrawStp_80137CD0(void) {
    u8 *prim = D_800EC410.prim;
    DrawBuf *buf;
    Tag *ot;

    func_8002B400(prim, 1);
    buf = (DrawBuf *)D_800EC410.db[D_800EC410.bufIdx].ot;
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410.prim = prim + 0xC;
}
