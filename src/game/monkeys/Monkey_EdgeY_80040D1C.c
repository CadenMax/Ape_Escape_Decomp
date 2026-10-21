#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern void Monkey_NodePos_80034F18(u16 arg0, VECTOR *arg1);
extern void Monkey_LerpEdgeY_80040BFC(VECTOR *arg0, VECTOR *arg1);

// Declared void, but callers use the result: Monkey_LerpEdgeY's return is left in v0.
void Monkey_EdgeY_80040D1C(s16 fromJump) {
    VECTOR pos0;
    VECTOR pos1;

    Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[0], &pos0);

    if (fromJump != 0) {
        pos1.vx = D_800B4DC8_curMonkey->jumpStart.vx;
        pos1.vy = D_800B4DC8_curMonkey->jumpStart.vy;
        pos1.vz = D_800B4DC8_curMonkey->jumpStart.vz;
    } else {
        Monkey_NodePos_80034F18(D_800B4DC8_curMonkey->nodeHistory[1], &pos1);
    }

    Monkey_LerpEdgeY_80040BFC(&pos0, &pos1);
}
