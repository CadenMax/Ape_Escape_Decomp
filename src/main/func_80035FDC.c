#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 func_80033A0C(void);
extern s32 func_80033240(s32 a);

void func_80035FDC(void) {
    D_800B4DC8_curMonkey->unkEC = D_800B4DC8_curMonkey->nodeHistory[1];
    if (func_80033A0C() != 0) {
        D_800B4DC8_curMonkey->jumpStart.vx = D_800B4DC8_curMonkey->posX;
        D_800B4DC8_curMonkey->jumpStart.vy = D_800B4DC8_curMonkey->posY;
        D_800B4DC8_curMonkey->jumpStart.vz = D_800B4DC8_curMonkey->posZ;
    }
    func_80033240(0x1A);
}
