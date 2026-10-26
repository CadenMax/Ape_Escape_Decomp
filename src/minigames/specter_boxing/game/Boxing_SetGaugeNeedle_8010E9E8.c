#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"

extern s16 D_8012E354_sinTable[];

void Boxing_SetGaugeNeedle_8010E9E8(POLY_FT4 *poly, s16 value) {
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
