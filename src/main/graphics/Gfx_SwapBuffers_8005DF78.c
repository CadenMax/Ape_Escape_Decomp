#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void ClearOTagR(u32 *ot, s32 n);

void Gfx_SwapBuffers_8005DF78(void) {
    DrawBuffer *buf;
    s32 idx;

    idx = D_800EC410_game.bufIdx ^ 1;
    D_800EC410_game.bufIdx = idx;
    buf = &D_800EC410_game.db[idx];
    D_800EC410_game.prim = buf->primBase;
    D_800EC410_game.ot = buf->ot;
    buf->otTerm = 0xFFFFFF;
    ClearOTagR(buf->ot, 0x1000);
    buf->ot[0] = (buf->ot[0] & 0xFF000000) | ((u32)&buf->otTerm & 0xFFFFFF);
}
