#include "ctx.h"

extern s16 D_800BCEBC;
extern s16 D_800BCEC6;

void Boxing_FadeOutBgm_801121B4(s16 arg0) {
    if (D_800BCEBC >= 0) {
        D_800BCEC6 = -0x1C00 / arg0;
    }
}
