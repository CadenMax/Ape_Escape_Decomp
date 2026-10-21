#include "ctx.h"
#include "monkey.h"

extern s16 D_800B4DD8_monkeyNodeCount;
extern MonkeyNode *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;

void Monkey_ClearGoalField_80040810(void) {
    Monkey *p;
    s32 i;

    for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
        D_800B4DC0_monkeyNodes[i].goalField[D_800B4DC8_curMonkey->nearSlot] = 0;
    }

    p = D_800B4DC8_curMonkey;
    p->goalAge = 0;
    p->goalNode = -1;
    p->flags.w &= 0xF7FFFFFF;
}
