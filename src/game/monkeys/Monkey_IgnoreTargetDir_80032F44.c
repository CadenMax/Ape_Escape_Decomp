#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;
extern u16 Monkey_Rand_80032E50(void);

// Counts down ignoreTargetCount; true on nodes with flag 0x100000, while ignoreTargetCount > 0, or at random (3%, then ignoreTargetCount = 4). When true, Monkey_StepTowardGoal uses cone rcos(0) and Monkey_CheckTurnBack returns 1 without the direction test.
s32 Monkey_IgnoreTargetDir_80032F44(void) {
    if (D_800B4DC8_curMonkey->ignoreTargetCount > 0) {
        D_800B4DC8_curMonkey->ignoreTargetCount--;
    }

    if ((D_800B4DC0_monkeyNodes[D_800B4DC8_curMonkey->nodeHistory[0]].flags & 0x100000) || (D_800B4DC8_curMonkey->ignoreTargetCount > 0)) {
        return 1;
    }

    if ((u16)(Monkey_Rand_80032E50() % 100) < 3) {
        D_800B4DC8_curMonkey->ignoreTargetCount = 4;
        return 1;
    }

    return 0;
}
