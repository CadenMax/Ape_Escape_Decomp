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
extern void SetDrawMove(u8 *, Rect *, s32, s32);

void SpecterLand_Room56Boss_CopyClutRowBD_80140498(s32 row) {
    u8 *prim;
    DrawBuf *buf;
    Rect r;

    // empty do/while(0): keeps the global base load out of the prologue saves; needed for the byte match
    do {} while (0);
    prim = D_800EC410_game.prim;
    buf = (DrawBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    r.x = 0x200;
    r.y = row + 0xBE;
    r.w = 0x10;
    r.h = 1;
    SetDrawMove(prim, &r, 0x200, 0xBD);
    ((Tag *)prim)->addr = buf->ot[0xFFF].addr;
    buf->ot[0xFFF].addr = (u32)prim;
    prim += 0x18;
    D_800EC410_game.prim = prim;
}
