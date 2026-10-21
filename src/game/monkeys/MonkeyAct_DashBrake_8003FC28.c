#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void Monkey_StartDashStop_80036194(void);

void MonkeyAct_DashBrake_8003FC28(void) {
    D_800B4DC8_curMonkey->actionTime++;
    if (D_800B4DC8_curMonkey->actionTime < D_800B4DC8_curMonkey->actionLen) {
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }

        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
    } else {
        Monkey_StartDashStop_80036194();
    }
}
