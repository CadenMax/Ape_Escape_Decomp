#include "ctx.h"
#include "tag24.h"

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
    u8 tag[3];
    u8 len;
    u8 r, g, b, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 code;
} Tpage;

extern GfxCtx D_800EC410;
extern u8 *D_800EC414;
extern u16 D_801391B6;
extern s16 D_801391B8;

s32 func_80138C44(void) {
    u8 *p = D_800EC414;
    s32 c; s32 tp = 0x40;

    if ((u16)(D_801391B6 - 3) < 2) {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8 * 17;
    } else {
        ((Tile *)p)->r = ((Tile *)p)->g = ((Tile *)p)->b = D_801391B8 * 255 / 30;
    }
    ((Tile *)p)->len = 3;
    ((Tile *)p)->code = 0x62;
    ((Tile *)p)->w = 0x180;
    ((Tile *)p)->x = 0;
    ((Tile *)p)->y = 0;
    ((Tile *)p)->h = 0x100;
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    p += sizeof(Tile);
    ((Tpage *)p)->len = 1;
    ((Tpage *)p)->code = 0xE1000200 | tp;
    {
        Tag *ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        u32 t = getaddr24(ot);
        setaddr24(ot, (u32)p << 8);
        setaddr24(p, t);
    }
    p += sizeof(Tpage);
    D_800EC410.prim = p;
    return 0;
}
