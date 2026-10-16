#include "ctx.h"
#include "monkey.h"

extern s32 Monkey_SetAction_80033240(s32 a);

extern Monkey *D_800B4DC8_curMonkey;

void Monkey_EndNodeAnim_800359D4(void) {
    Monkey_SetAction_80033240(0x34);
    D_800B4DC8_curMonkey->nodeAnim = (u16) (D_800B4DC8_curMonkey->nodeAnim + 1);
}
