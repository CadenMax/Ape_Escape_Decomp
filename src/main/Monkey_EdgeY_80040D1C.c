#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern void Monkey_LerpEdgeY_80040BFC(VECTOR *arg0, VECTOR *arg1);

void Monkey_EdgeY_80040D1C(s16 arg0) {
    VECTOR sp10;
    VECTOR sp20;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &sp10);
    if (arg0 != 0) {
        sp20.vx = D_800B4DC8_curMonkey->jumpStart.vx;
        sp20.vy = D_800B4DC8_curMonkey->jumpStart.vy;
        sp20.vz = D_800B4DC8_curMonkey->jumpStart.vz;
    } else {
        Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &sp20);
    }
    Monkey_LerpEdgeY_80040BFC(&sp10, &sp20);
}
