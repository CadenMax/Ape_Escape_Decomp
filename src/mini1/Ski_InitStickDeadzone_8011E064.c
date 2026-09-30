#include "ctx.h"
#include "mini1_inline.h"

typedef struct {
    s16 x;
    s16 y;
} P;

extern s16 D_800BCF7C;
extern s16 D_800BCF7E;
extern s16 D_8013906C[];
extern s32 D_801781B0[];
extern P D_801783B8[];

void Ski_InitStickDeadzone_8011E064(s16 a, s16 b) {
    s16 i;
    s32 q;
    s16 w;

    if (a >= 0x40) {
        a = 0x40;
    }
    if (b < 2) {
        b = 1;
    }
    if (b >= 0x400) {
        b = 0x400;
    }
    D_800BCF7C = a;
    D_800BCF7E = b;
    for (i = 0; i < 0x81; i++) {
        q = (D_8013906C[i] << 7) / D_8013906C[(i - 0x100) & 0x3FF];
        w = dist2d(q, 0x80);
        D_801781B0[i] = (b * (w << 4)) / (w - a);
    }
    for (i = 0; i < 0x400; i++) {
        D_801783B8[i].x = (D_8013906C[i] * a) / 1024;
        D_801783B8[i].y = (D_8013906C[(i - 0x100) & 0x3FF] * a) / 1024;
    }
}
