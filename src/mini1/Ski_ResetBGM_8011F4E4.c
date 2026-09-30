#include "ctx.h"

extern s16 D_800BCE3A;
extern s16 D_800BCE3E;
extern s16 D_800BCEE8;
extern s16 D_800BCEF8;

void Ski_ResetBGM_8011F4E4(void) {
    D_800BCE3A = -1;
    D_800BCE3E = -1;
    D_800BCEE8 = 0;
    D_800BCEF8 = 0;
}
