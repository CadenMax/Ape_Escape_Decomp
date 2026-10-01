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
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} PolyFT4;

extern s16 D_8012E354_sinTable[];

void Boxing_SetGaugeNeedle_8010E9E8(PolyFT4 *poly, s16 value) {
    s16 idx;
    s32 tmp0;
    s32 tmp1;

    idx = (value * 1024) / 4000;
    poly->x1 = ((D_8012E354_sinTable[idx & 0x3FF] * 13) >> 9) + 0x30;
    poly->y1 = 0xA0 - ((D_8012E354_sinTable[(idx + 0x100) & 0x3FF] * 13) >> 9);
    tmp0 = (D_8012E354_sinTable[(idx + 0x100) & 0x3FF] * 2) >> 9;
    tmp1 = -((D_8012E354_sinTable[(idx + 0x200) & 0x3FF] * 2) >> 9);
    poly->x0 = tmp0 + 0x30;
    poly->y0 = tmp1 + 0xA0;
    poly->x3 = 0x30 - tmp0;
    poly->y3 = 0xA0 - tmp1;
    poly->x2 = ((D_8012E354_sinTable[(idx + 0x200) & 0x3FF] * 4) >> 9) + 0x30;
    poly->y2 = 0xA0 - ((D_8012E354_sinTable[(idx + 0x300) & 0x3FF] * 4) >> 9);
}
