#include "ctx.h"

extern s16 D_800BCEBC;
extern s16 D_800BCEBE;
extern s16 D_800BCEC6;
extern s16 D_800BCEC8;

void Boxing_ResetBgm_80112208(void) {
    D_800BCEBC = -1;
    D_800BCEBE = -1;
    D_800BCEC6 = 0;
    D_800BCEC8 = 0;
}
