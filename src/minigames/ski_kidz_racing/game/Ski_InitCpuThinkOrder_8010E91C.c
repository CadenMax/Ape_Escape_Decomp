#include "ctx.h"

extern s16 D_8016F288_cpuThinkOrder[];
extern s16 D_800BCF22_cpuThinkSlot;
extern s16 D_800BCF20_cpuLookaheadBonus;
extern s16 D_800BCE86_sessionSeed;

void Ski_InitCpuThinkOrder_8010E91C(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;

    D_800BCF22_cpuThinkSlot = 0;
    D_800BCF20_cpuLookaheadBonus = 0x320;
    for (i = 0; i < 5; i++) {
        D_8016F288_cpuThinkOrder[i] = -1;
    }
    r = D_800BCE86_sessionSeed;
    for (i = 0; i < 5; i++) {
        k = r & 7;
        k = k % 5;
        for (j = 0; j < 5; j++) {
            if (D_8016F288_cpuThinkOrder[(k + j) % 5] < 0) {
                D_8016F288_cpuThinkOrder[(k + j) % 5] = i;
                break;
            }
        }
        r >>= 3;
    }
}
