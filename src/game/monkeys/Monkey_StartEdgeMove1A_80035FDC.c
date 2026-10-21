#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern s32 Monkey_SetAction_80033240(s32 a);

// Starts action 0x1A (edge flag 0x20); avoidNode = nodeHistory[1]; saves jumpStart in the Monkey_StageKind368OrRoom46_80033A0C mode. Room 0x24 plays loop sound 0x602D during 0x1A (Monkey_Draw).
void Monkey_StartEdgeMove1A_80035FDC(void) {
    D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[1];

    if (Monkey_StageKind368OrRoom46_80033A0C() != 0) {
        D_800B4DC8_curMonkey->jumpStart.vx = D_800B4DC8_curMonkey->posX;
        D_800B4DC8_curMonkey->jumpStart.vy = D_800B4DC8_curMonkey->posY;
        D_800B4DC8_curMonkey->jumpStart.vz = D_800B4DC8_curMonkey->posZ;
    }

    Monkey_SetAction_80033240(0x1A);
}
