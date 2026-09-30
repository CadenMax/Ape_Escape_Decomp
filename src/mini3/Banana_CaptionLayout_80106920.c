#include "ctx.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u8 unk0[0x30];
    PolyFT4 prims[17];
    u8 pad[0x2F8 - 0x30 - 17 * 0x28];
} Buf;

typedef struct {
    Buf bufs[2];
    u8 pad[0x620 - 0x2F8 * 2];
    u16 unk620;
    u16 unk622;
    u8 pad2[0x2C5F - 0x624];
    u8 unk2C5F;
} Obj;

void Banana_CaptionLayout_80106920(Obj *arg0) {
    s32 i, j;
    s32 x;
    s32 base;
    Buf *b;
    PolyFT4 *p;

    base = arg0->unk620 + (0x13 - arg0->unk2C5F) * 8;
    for (i = 0; ; i++) {
        if (i >= 2) return;
        b = &arg0->bufs[i];
        for (j = 0; j < arg0->unk2C5F; j++) {
            p = (PolyFT4 *)((s32)b + j * 0x28 + 0x30);
            x = base + j * 16;
            p->x0 = x;
            p->y0 = arg0->unk622;
            p->x1 = x + 16;
            p->y1 = arg0->unk622;
            p->x2 = x;
            p->y2 = arg0->unk622 + 16;
            p->x3 = x + 16;
            p->y3 = arg0->unk622 + 16;
        }
    }
}
