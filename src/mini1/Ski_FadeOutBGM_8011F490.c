#include "ctx.h"

extern s16 D_800BCE3A;
extern s16 D_800BCEE8;

void Ski_FadeOutBGM_8011F490(s16 arg0) {
    if (D_800BCE3A >= 0) {
        D_800BCEE8 = -0x2000 / arg0;
    }
}
