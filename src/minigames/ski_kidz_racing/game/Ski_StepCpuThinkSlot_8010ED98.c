// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8014050A_countdown
#include "ctx.h"
#include "ski.h"

// Declared as `s16 D_8014050A_countdown[]` (ski.h declares `s16 D_8014050A_countdown`): the shipped code in this file
// needs it.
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
