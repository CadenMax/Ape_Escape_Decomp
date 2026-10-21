#include "ctx.h"

extern s16 D_8014045A_cpuThinkSlot;
extern s16 D_80140458_cpuLookaheadBonus;
extern s16 D_8014050A_countdown[];

void Ski_StepCpuThinkSlot_8010ED98(void) {
    D_8014045A_cpuThinkSlot++;
    if (D_8014045A_cpuThinkSlot >= 5) {
        D_8014045A_cpuThinkSlot = 0;
    }

    if (D_80140458_cpuLookaheadBonus != 0) {
        if (D_8014050A_countdown[0] == 0) {
            D_80140458_cpuLookaheadBonus -= 0x10;
            if (D_80140458_cpuLookaheadBonus < 0) {
                D_80140458_cpuLookaheadBonus = 0;
            }
        }
    }
}
