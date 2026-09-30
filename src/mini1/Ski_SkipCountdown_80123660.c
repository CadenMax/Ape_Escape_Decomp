#include "ctx.h"

extern s16 D_800BCFD2;
extern s16 D_800BCFB8;
extern s16 D_800BCFBC;
extern s16 D_800BCFBA;
extern s16 D_800BCFBE;

void Ski_SkipCountdown_80123660(void) {
    D_800BCFD2 = 4;
}

void func_80123670(void) {
    D_800BCFB8 = 0;
    D_800BCFBC = 0;
    D_800BCFBA = 0;
    D_800BCFBE = 0;
}
