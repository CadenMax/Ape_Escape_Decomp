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
    u32 c0;
    s16 x0, y0;
    u32 c1;
    s16 x1, y1;
    u32 c2;
    s16 x2, y2;
    u32 c3;
    s16 x3, y3;
} PolyG4;

extern GfxCtx D_800EC410;

static inline void addp(void *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

void func_801386F0(s32 arg0, u32 *arg1) {
    PolyG4 *p = (PolyG4 *)D_800EC410.prim;
    DrawBuf *buf;
    Tag *ot;

    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x180;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x100;
    p->x3 = 0x180;
    p->y3 = 0x100;
    p->c0 = arg1[0];
    p->c1 = arg1[1];
    p->c2 = arg1[2];
    p->c3 = arg1[3];
    p->len = 8;
    ((u8 *)p)[7] = 0x38;
    buf = &D_800EC410.buf[D_800EC410.bufIdx];
    ot = &buf->ot[0xFFF];
    addp(ot, p);
    D_800EC410.prim += sizeof(PolyG4);
}
