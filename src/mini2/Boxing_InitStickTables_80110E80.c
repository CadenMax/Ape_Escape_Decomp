#include "ctx.h"
#include "mini2_inline.h"

typedef struct {
    s16 x;
    s16 y;
} P;

extern s16 D_800BCF04;
extern s16 D_800BCF06;
extern s16 D_8012E354[];
extern s32 D_80169030[];
extern P D_80169238[];

void Boxing_InitStickTables_80110E80(s16 a, s16 b) {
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
    D_800BCF04 = a;
    D_800BCF06 = b;
    for (i = 0; i < 0x81; i++) {
        q = (D_8012E354[i] << 7) / D_8012E354[(i - 0x100) & 0x3FF];
        w = dist2d(q, 0x80);
        D_80169030[i] = (b * (w << 4)) / (w - a);
    }
    for (i = 0; i < 0x400; i++) {
        D_80169238[i].x = (D_8012E354[i] * a) / 1024;
        D_80169238[i].y = (D_8012E354[(i + 0x100) & 0x3FF] * a) / 1024;
    }
}
