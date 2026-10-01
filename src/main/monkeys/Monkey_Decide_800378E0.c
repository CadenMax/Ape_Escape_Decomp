#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_DecideAlert_80037570(void);
extern void Monkey_DecideCalm_80037928(void);

void Monkey_Decide_800378E0(void) {
    if (D_800B4DC8_curMonkey->alerted == 1) {
        Monkey_DecideAlert_80037570();
    } else {
        Monkey_DecideCalm_80037928();
    }
}
