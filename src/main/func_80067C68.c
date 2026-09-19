#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    u32 addr:24, len:8;
} Tag;

typedef struct {
    Tag ot[4096];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 flags;
    u8 *prim;
    Tag *ot;
    s32 index;
    u8 pad[0x70];
    DrawBuf buf[2];
} Gfx;

extern Gfx D_800EC410;
extern void func_8002B3A0(void *, Rect *, s32, s32);

void func_80067C68(s32 index) {
    u8 *p = D_800EC410.prim;
    Rect rect;
    DrawBuf *buf;
    Tag *ot;

    rect.x = (index << 4) + 0x3D0;
    rect.y = 0;
    rect.w = 16;
    rect.h = 64;
    buf = &D_800EC410.buf[D_800EC410.index];
    ot = &buf->ot[4095];
    func_8002B3A0(p, &rect, 0x3C0, 0);
    addPrim24(ot, p);
    p += 24;
    D_800EC410.prim = p;
}
