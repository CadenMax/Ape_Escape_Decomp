#include "ctx.h"

extern s32 Monkey_ActionRunning_80033A5C(void);
extern s32 Monkey_Rand_80032E50(void);
extern void Monkey_StartIdle_80036320(void);
extern void Monkey_DecideCalm_80037928(void);

void MonkeyAct_LookEnd_8003F4D4(void) {
    u16 value;

    if (Monkey_ActionRunning_80033A5C() == 0) {
        value = Monkey_Rand_80032E50();
        if ((u16)(value % 6) == 0) {
            Monkey_StartIdle_80036320();
        } else {
            Monkey_DecideCalm_80037928();
        }
    }
}
