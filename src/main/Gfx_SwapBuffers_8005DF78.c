#include "ctx.h"
#include "game.h"

extern Game D_800EC410;
extern void func_80028BD8(u32 *ot, s32 n);

void Gfx_SwapBuffers_8005DF78(void) {
    DrawBuffer *buf;
    s32 idx;

    idx = D_800EC410.bufIdx ^ 1;
    D_800EC410.bufIdx = idx;
    buf = &D_800EC410.db[idx];
    D_800EC410.prim = buf->primBase;
    D_800EC410.ot = buf->ot;
    buf->otTerm = 0xFFFFFF;
    func_80028BD8(buf->ot, 0x1000);
    buf->ot[0] = (buf->ot[0] & 0xFF000000) | ((u32)&buf->otTerm & 0xFFFFFF);
}
