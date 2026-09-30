#include "ctx.h"
#include "monkey.h"

typedef struct Entry800B4DC0 {
    u8 pad0[0x14];
    u8 unk14[4];
} Entry800B4DC0;

extern s16 D_800B4DD8_monkeyNodeCount;
extern Entry800B4DC0 *D_800B4DC0_monkeyNodes;
extern Monkey *D_800B4DC8_curMonkey;

void Monkey_ClearGoalField_80040810(void) {
    Monkey *p;
    s32 i;

    for (i = 0; i < D_800B4DD8_monkeyNodeCount; i++) {
        D_800B4DC0_monkeyNodes[i].unk14[D_800B4DC8_curMonkey->nearSlot] = 0;
    }
    p = D_800B4DC8_curMonkey;
    p->goalAge = 0;
    p->goalNode = -1;
    p->flags.w &= 0xF7FFFFFF;
}
