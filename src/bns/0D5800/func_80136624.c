#include "ctx.h"

typedef struct {
    u32 addr:24;
    u32 len:8;
} P_TAG;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 mode;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} BarPrim;

typedef struct {
    P_TAG ot[4126];
} GfxBuf;

typedef struct {
    u32 unk00;
    BarPrim *prim;
    u32 unk08;
    s32 idx;
    u8 unk10[0x70];
    GfxBuf buf[1];
} GfxCtx;

extern GfxCtx D_800EC410;

void func_80136624(s32 y) {
    BarPrim *p;
    P_TAG *ot;

    p = D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.idx].ot;

    p->len = 5;
    p->mode = 0xE1000207;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x20;
    p->wh = 0x180100;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    p->len = 5;
    p->mode = 0xE1000208;
    p->code = 0x65000000;
    p->xy = (y << 16) | 0x120;
    p->wh = 0x180040;
    p->uv = 0x3E9CC800;
    p->addr = ot[2].addr;
    ot[2].addr = (u32)p;
    p++;

    D_800EC410.prim = p;
}
