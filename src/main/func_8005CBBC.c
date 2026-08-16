#include "ctx.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} PolyF4;

typedef struct {
    u8 unk0[0x3FFC];
    PTag ot;
    u8 unk4000[0x78];
} DrawBuf;

typedef struct {
    s32 unk0;
    PolyF4 *prim;
    s32 unk8;
    s32 bufIdx;
    u8 unk10[0x70];
    DrawBuf buf[2];
} GfxCtx;

extern GfxCtx D_800EC410;
extern u32 D_800F46D8;

void func_8005CBBC(void) {
    PolyF4 *p;
    DrawBuf *b;

    p = D_800EC410.prim;
    b = &D_800EC410.buf[D_800EC410.bufIdx];
    *(u32 *)&p->r0 = D_800F46D8;
    p->len = 5;
    p->code = 0x28;
    p->x0 = 0xA0;
    p->y0 = 0x72;
    p->x1 = 0xE0;
    p->y1 = 0x72;
    p->x2 = 0xA0;
    p->y2 = 0x7C;
    p->x3 = 0xE0;
    p->y3 = 0x7C;
    p->addr = b->ot.addr;
    b->ot.addr = (u32)p;
    D_800EC410.prim = p + 1;
}
