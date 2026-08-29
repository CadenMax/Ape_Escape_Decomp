#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    u32 ot[0x101E];
} DrawBuf;

typedef struct {
    s32 unk0;
    u32 *prim;
    s32 unk8;
    s32 idx;
    s8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;

void func_8013F954(u32 color) {
    u32 *p;
    u32 *ot;

    p = D_800EC410.prim;
    ot = D_800EC410.buf[D_800EC410.idx].ot;

    ((P_TAG *)p)->len = 3;
    p[1] = color | 0x62000000;
    p[3] = 0x01000180;
    p[2] = 0;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    p += 4;
    ((P_TAG *)p)->len = 1;
    p[1] = 0xE1000220;
    ((P_TAG *)p)->addr = ((P_TAG *)ot)->addr;
    ((P_TAG *)ot)->addr = (u32)p;

    D_800EC410.prim = p + 2;
}
