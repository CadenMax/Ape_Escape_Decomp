#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void func_80036194(void);

void func_8003FC28(void) {
    D_800B4DC8_curMonkey->moveTime++;
    if (D_800B4DC8_curMonkey->moveTime < D_800B4DC8_curMonkey->moveLen) {
        if (D_800B4DC8_curMonkey->edgeFlags & 2) {
            D_800B4DC8_curMonkey->posY += D_800B4DC8_curMonkey->vel.vy;
        }
        D_800B4DC8_curMonkey->posX += D_800B4DC8_curMonkey->vel.vx;
        D_800B4DC8_curMonkey->posZ += D_800B4DC8_curMonkey->vel.vz;
    } else {
        func_80036194();
    }
}
