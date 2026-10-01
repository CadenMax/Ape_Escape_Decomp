#include "ctx.h"

extern s16 D_800BCF22_cpuThinkSlot;
extern s16 D_800BCF20_cpuLookaheadBonus;
extern s16 D_8014050A[];

void Ski_StepCpuThinkSlot_8010ED98(void) {
    D_800BCF22_cpuThinkSlot++;
    if (D_800BCF22_cpuThinkSlot >= 5) {
        D_800BCF22_cpuThinkSlot = 0;
    }
    if (D_800BCF20_cpuLookaheadBonus != 0) {
        if (D_8014050A[0] == 0) {
            D_800BCF20_cpuLookaheadBonus -= 0x10;
            if (D_800BCF20_cpuLookaheadBonus < 0) {
                D_800BCF20_cpuLookaheadBonus = 0;
            }
        }
    }
}
