#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    u8 *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;
extern void func_8002B400(u8 *, s32);

void func_80137CA4(void) {
    u8 *prim = D_800EC410.prim;
    DrawBuf *buf;
    Tag *ot;

    func_8002B400(prim, 1);
    buf = &D_800EC410.buf[D_800EC410.bufIdx];
    ot = &buf->ot[0xFFF];
    addPrim24(ot, prim);
    D_800EC410.prim = prim + 0xC;
}
