#include "ctx.h"

extern s16 D_8016F288[];
extern s16 D_800BCF22;
extern s16 D_800BCF20;
extern s16 D_800BCE86;

void Ski_InitCpuThinkOrder_8010E91C(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;

    D_800BCF22 = 0;
    D_800BCF20 = 0x320;
    for (i = 0; i < 5; i++) {
        D_8016F288[i] = -1;
    }
    r = D_800BCE86;
    for (i = 0; i < 5; i++) {
        k = r & 7;
        k = k % 5;
        for (j = 0; j < 5; j++) {
            if (D_8016F288[(k + j) % 5] < 0) {
                D_8016F288[(k + j) % 5] = i;
                break;
            }
        }
        r >>= 3;
    }
}
