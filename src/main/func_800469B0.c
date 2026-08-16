#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 code;
    u32 xy;
    u32 wh;
} Prim;

typedef struct {
    Tag ot[0x1000];
    u8 pad[0x78];
} DrawBuf;

typedef struct {
    u32 unk0;
    Prim *prim;
    u32 unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;

void func_800469B0(s32 arg0) {
    Prim *p;
    DrawBuf *b;

    p = D_800EC410.prim;
    b = &D_800EC410.buf[D_800EC410.bufIdx];
    p->len = 3;
    p->code = (arg0 << 16 | arg0 << 8 | arg0) | 0x62000000;
    p->xy = 0;
    p->wh = 0x01000180;
    p->addr = b->ot[0].addr;
    b->ot[0].addr = (u32)p;
    p++;
    p->len = 1;
    p->code = 0xE1000240;
    p->addr = b->ot[0].addr;
    b->ot[0].addr = (u32)p;
    D_800EC410.prim = (Prim *)((u8 *)p + 8);
}
