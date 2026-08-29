#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

typedef struct {
    P_TAG tag;
    u32 code;
    u32 xy;
    u32 wh;
} TILE_T;

typedef struct {
    P_TAG tag;
    u32 code;
} DR_TPAGE_T;

typedef struct {
    u8 unk_00[0x4078];
} OTBuf;

typedef struct {
    s32 unk_00;
    u8 *prim;
    s32 unk_08;
    s32 idx;
    u8 unk_10[0x70];
    OTBuf bufs[2];
} DrawCtl;

extern DrawCtl D_800EC410;

void func_80142310(u32 rgb) {
    TILE_T *tile;
    DR_TPAGE_T *tp;
    P_TAG *ot;
    u8 *p;

    p = D_800EC410.prim;
    ot = (P_TAG *)&D_800EC410.bufs[D_800EC410.idx];

    tile = (TILE_T *)p;
    tile->tag.len = 3;
    tile->code = rgb | 0x62000000;
    tile->xy = 0;
    tile->wh = 0x01000180;
    tile->tag.addr = ot->addr;
    ot->addr = (u32)tile;
    p += sizeof(TILE_T);

    tp = (DR_TPAGE_T *)p;
    tp->tag.len = 1;
    tp->code = 0xE1000220;
    tp->tag.addr = ot->addr;
    ot->addr = (u32)tp;
    p += sizeof(DR_TPAGE_T);

    D_800EC410.prim = p;
}
