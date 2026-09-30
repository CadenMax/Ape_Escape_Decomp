#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_SetAction_80033240(s32 a);

// // Starts action 0x35 (edge flag 0x20000); avoidNode = nodeHistory[1].
void Monkey_StartEdgeMove35_80035FAC(void) {
    D_800B4DC8_curMonkey->avoidNode = (s16) D_800B4DC8_curMonkey->nodeHistory[1];
    Monkey_SetAction_80033240(0x35);
}
