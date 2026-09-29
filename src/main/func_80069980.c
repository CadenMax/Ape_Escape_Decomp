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
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    u8 active;
    u8 pad1[0x11];
    u8 w;
    u8 h;
    SVECTOR pos;
    u8 pad1C[8];
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 col;
} Spr;

typedef struct {
    u16 sx;
    s16 sy;
    u32 otz;
} Scr;

typedef union { Scr *p; u32 i; } SP;
extern GfxCtx D_800EC410;
extern u8 *D_800EC414;
extern MATRIX D_800E7980_viewMatrix;
extern Spr D_800B99C0_effects[];
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);

#define scr (sp.p)
void func_80069980(void) {
    SP sp = { (Scr *)0x1F800000 };
    Spr *e;
    PolyFT4 *p;
    Tag *ot;
    s32 i;
    u16 sx;
    s32 sy;
    s16 y;
    u32 w;
    s32 h;
    s16 x0;
    s16 y0;

    func_8002FB20(&D_800E7980_viewMatrix);
    func_8002FB50(&D_800E7980_viewMatrix);
    i = 99;
    e = D_800B99C0_effects;
    ot = D_800EC410.buf[D_800EC410.bufIdx].ot;
    p = (PolyFT4 *)D_800EC410.prim;
    for (; i >= 0; i--, e++) {
        if (e->active == 0) {
            continue;
        }
        if (e->w == 0) {
            continue;
        }
        gte_ldv0(&e->pos);
        gte_rtps();
        gte_stsxy(scr);
        sx = scr->sx;
        sy = scr->sy;
        if ((u16)(sx + 0x20) >= 0x1C1) {
            continue;
        }
        y = sy;
        if (y < -0x20) {
            continue;
        }
        if (y > 0x120) {
            continue;
        }
        gte_stszotz(&scr->otz);
        if (scr->otz - 1 >= 0xFFF) {
            continue;
        }
        w = (e->w * 328) / scr->otz;
        h = (u32)(e->h * 23930880) / 92160 / scr->otz;
        y = 9;
        p->tag.len = y;
        p->c0 = e->col;
        x0 = sx - (w >> 1);
        y0 = sy - h / 2;
        p->xy0 = (y0 << 16) | (x0 & 0xFFFF);
        p->xy1 = (y0 << 16) | ((x0 + w) & 0xFFFF);
        p->xy2 = ((y0 + h) << 16) | (x0 & 0xFFFF);
        p->xy3 = ((y0 + h) << 16) | ((x0 + w) & 0xFFFF);
        p->uv0 = e->uv0;
        p->uv1 = e->uv1;
        p->uv2 = e->uv2;
        p->uv3 = e->uv3;
        p->tag.addr = ot[scr->otz].addr;
        ot[scr->otz].addr = (u32)p;
        p++;
    }
    D_800EC414 = (u8 *)p;
}
