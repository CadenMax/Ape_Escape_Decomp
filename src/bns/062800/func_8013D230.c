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
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
    u32 c3;
    u32 xy3;
} PolyG4;

typedef struct {
    Tag tag;
    u32 code;
} Tpage;

extern GfxCtx D_800EC410;
extern MATRIX D_800E7980_viewMatrix;
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

void func_8013D230(SVECTOR *v, s32 a, s32 b, s32 n) {
    u32 sxy[4];
    s32 otz[1];
    PolyG4 *p;
    Tpage *t;
    u32 tp;
    u8 c1, c2;
    u8 h1, h2;
    Tag *ot;
    s32 idx;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    gte_ldv3c(v);
    gte_rtpt();
    gte_stsxy3c(sxy);
    gte_stszotz(otz);
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&sxy[3]);
    if ((u32)(otz[0] - 1) < 0xFFF) {
        c1 = ((a * 255) & 0xFF) / n;
        c2 = ((b * 255) & 0xFF) / n;
        p = (PolyG4 *)D_800EC410.prim;
        idx = D_800EC410.bufIdx;

        p->tag.len = 8;
        h1 = c1 >> 1;
        p->c0 = (h1 << 16) | (h1 << 8) | h1 | 0x3B000000;
        p->xy0 = sxy[0];
        p->c1 = (c1 << 16) | (c1 << 8) | c1;
        p->xy1 = sxy[1];
        h2 = c2 >> 1;
        p->c2 = (h2 << 16) | (h2 << 8) | h2;
        p->xy2 = sxy[2];
        p->c3 = (c2 << 16) | (c2 << 8) | c2;
        p->xy3 = sxy[3];
        ot = D_800EC410.buf[idx].ot;
        { Tag *q = (Tag *)((u32)(otz[0] * 4) + (u32)ot); p->tag.addr = q->addr; q->addr = (u32)p; }
        ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
        p++;
        D_800EC410.prim = (u8 *)p;
        t = (Tpage *)p;
        t->tag.len = 1;
        t->code = 0xE1000220;
        { Tag *q = (Tag *)((u32)(otz[0] * 4) + (u32)ot); t->tag.addr = q->addr; q->addr = (u32)t; }
        t++;
        D_800EC410.prim = (u8 *)t;
    }
}
