#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_ReachedDest_8003518C(void);
extern void Monkey_SelectNode_8003B094(s32, s32);
extern void Monkey_Decide_800378E0(void);

s32 MonkeyAct_Dash_8003FB64(void) {
    if (Monkey_ReachedDest_8003518C() != 0) {
        Monkey_SelectNode_8003B094(1, 1);
        Monkey_Decide_800378E0();
    } else {
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }

        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
    }

    if (D_800B4DC8_curMonkey->actionTime < 0x1E) {
        D_800B4DC8_curMonkey->actionTime = D_800B4DC8_curMonkey->actionTime + 1;
    }
}
