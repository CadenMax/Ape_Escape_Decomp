#include "ctx.h"

/* IRGB (data reg 28) written from a general register, IR1-IR3 read back into
 * general registers, and ORGB (data reg 29) read after the IR writes settle.
 * Local, gte_extra.h style. */


typedef struct {
    s16 off;
    s16 shift;
} Tap;

extern Tap D_800B27D0_pauseBlurTaps[];

void Pause_BlurRow_8007F954(s32 row) {
    u16 *p;
    Tap *t;
    s32 x, k;
    s32 r, g, b;
    s32 ir1, ir2, ir3;
    s32 sh;
    s32 c;

    p = (u16 *)0x801A8002 + row * 0x180;
    for (x = 0; x < 0x17E; x++, p++) {
        r = 0;
        g = 0;
        b = 0;
        for (k = 0; k < 9; k++) {
            gte_ldIRGB(p[D_800B27D0_pauseBlurTaps[k].off]);
            sh = D_800B27D0_pauseBlurTaps[k].shift;
            gte_stirv(ir1, ir2, ir3);
            r += ir1 << sh;
            g += ir2 << sh;
            b += ir3 << sh;
        }
        r >>= 4;
        g >>= 4;
        b >>= 4;
        gte_ldir1(r); gte_ldir2(g); gte_ldir3(b);
        gte_ReadOrgb(c);
        p[0x300] = c;
    }
}
