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
    Tag *unk8;
    s32 bufIdx;
    u8 pad[0x70];
    DrawBuf buf[2];
} GfxCtx;

typedef struct {
    u8 tag[3];
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
} Sprt8;

extern GfxCtx D_800EC410;
extern u8 D_801469D0[];
extern void func_8002B430(u8 *, s32, s32, s32);

void func_8014666C(u8 *str, s32 x, s32 y, s32 clutY) {
    u8 *prim = D_800EC410.prim;
    Tag *ot = D_800EC410.unk8;
    Sprt8 *sprt;
    u8 c;

    for (c = *str; c != 0; c = *str) {
        sprt = (Sprt8 *)prim;
        sprt->len = 3;
        sprt->code = 0x7D;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->u0 = (c & 0xF) << 4;
        sprt->v0 = c & 0xF0;
        sprt->clut = ((clutY + 0x100) << 6) | 0x1B;
        addPrim24(ot, prim);
        prim += 0x10;
        str++;
        x += D_801469D0[c];
    }
    func_8002B430(prim, 0, 1, 0x16);
    addPrim24(ot, prim);
    prim += 0x10;
    D_800EC410.prim = prim;
}
