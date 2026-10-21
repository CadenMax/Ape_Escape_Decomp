#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;

extern s32 Monkey_SetAction_80033240(s32 a);
extern s32 Monkey_StageKind368OrRoom46_80033A0C(void);
extern void Monkey_SetDir8_80036BF0(s16);
extern void Monkey_FindEdge_8003B8A0(s16, s16, s16 *);

// Starts action 9 (edge flag 4): turnSteps = 0, avoidNode = nodeHistory[1], faces one of 8 directions from the edge parameter; posY += 0xC8 when leaving 0x35, or 0x1A outside the Monkey_StageKind368OrRoom46 mode, with climbDir 2 (climbing down).
void Monkey_StartEdgeMove09_8003603C(void) {
    s16 edgeDir;

    D_800B4DC8_curMonkey->turnSteps = 0;
    D_800B4DC8_curMonkey->avoidNode = D_800B4DC8_curMonkey->nodeHistory[1];
    Monkey_FindEdge_8003B8A0(D_800B4DC8_curMonkey->nodeHistory[1], D_800B4DC8_curMonkey->nodeHistory[0], &edgeDir);

    if ((((D_800B4DC8_curMonkey->action == 0x1A) && (Monkey_StageKind368OrRoom46_80033A0C() == 0)) || (D_800B4DC8_curMonkey->action == 0x35)) && (D_800B4DC8_curMonkey->climbDir == 2)) {
        D_800B4DC8_curMonkey->posY += 0xC8;
    }

    Monkey_SetAction_80033240(9);
    Monkey_SetDir8_80036BF0(edgeDir);
}
