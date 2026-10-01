#include "ctx.h"

void ZakoAI_Type12_EaseTilt_80141A40(s16 *p, s32 a) {
    s16 v;
    u16 u;

    v = *p;
    u = *(volatile u16 *) p;
    if (v > 0) {
        u -= 5;
        *p = u;
        if (a < (s16) u) {
            *p = a;
        }
    } else if (v < 0) {
        u += 5;
        *p = u;
        if ((s16) u < -a) {
            *p = -a;
        }
    }
}
