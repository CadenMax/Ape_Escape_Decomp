#include "ctx.h"

extern s32 Monkey_Rand_80032E50(void);
extern s32 Monkey_SetAction_80033240(s32 a);

// Randomly starts action 0x16 or 0x26 (both MonkeyAct_InPlace in docs/monkeys.md, variants not identified); used when Monkey_SelectNode fails and on flag-8 nodes when the target is beyond the node's distance.
void Monkey_StartRandomInPlace_80036404(void) {
    Monkey_SetAction_80033240(((Monkey_Rand_80032E50() & 1) == 0) ? 0x16 : 0x26);
}
