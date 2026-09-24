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

typedef struct {
    s16 x, y, w, h;
} Rect;

extern GfxCtx D_800EC410;
extern void func_8002B3A0(u8 *, Rect *, s32, s32);

void func_80140498(s32 arg0) {
    u8 *prim;
    DrawBuf *buf;
    Rect r;

    do {} while (0);
    prim = D_800EC410.prim;
    buf = &D_800EC410.buf[D_800EC410.bufIdx];
    r.x = 0x200;
    r.y = arg0 + 0xBE;
    r.w = 0x10;
    r.h = 1;
    func_8002B3A0(prim, &r, 0x200, 0xBD);
    ((Tag *)prim)->addr = buf->ot[0xFFF].addr;
    buf->ot[0xFFF].addr = (u32)prim;
    prim += 0x18;
    D_800EC410.prim = prim;
}
