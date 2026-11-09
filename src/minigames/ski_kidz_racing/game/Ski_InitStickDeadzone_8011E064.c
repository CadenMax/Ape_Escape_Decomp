// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801783B8_deadzoneEdge
#include "ctx.h"
#include "mini1_inline.h"
#include "ski.h"

// Declared as `Vec2s D_801783B8_deadzoneEdge[]` (ski.h declares `s16 D_801783B8_deadzoneEdge[][2]`): the shipped code
// in this file needs it.
extern Vec2s D_801783B8_deadzoneEdge[];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_801404B6_deadzoneOuter = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_8013906C_sinTable[] = {
    0, 6, 13, 19, 25, 31, 38, 44, 50, 57, 63, 69, 75, 82, 88, 94, 100, 107, 113, 119, 125, 132, 138, 144, 150, 156,
    163, 169, 175, 181,
};
s16 D_801404B4_deadzoneInner = 0;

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

    D_801404B4_deadzoneInner = a;
    D_801404B6_deadzoneOuter = b;

    for (i = 0; i < 0x81; i++) {
        q = (D_8013906C_sinTable[i] << 7) / D_8013906C_sinTable[(i - 0x100) & 0x3FF];
        w = dist2d(q, 0x80);
        D_801781B0_deadzoneScale[i] = (b * (w << 4)) / (w - a);
    }

    for (i = 0; i < 0x400; i++) {
        D_801783B8_deadzoneEdge[i].x = (D_8013906C_sinTable[i] * a) / 1024;
        D_801783B8_deadzoneEdge[i].y = (D_8013906C_sinTable[(i - 0x100) & 0x3FF] * a) / 1024;
    }
}
