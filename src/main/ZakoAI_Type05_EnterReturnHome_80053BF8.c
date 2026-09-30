#include "ctx.h"
#include "zako.h"

extern void Zako_MoveTowardHome_80055694(Zako *a0, s32 a1, s32 a2);

// ZakoAI type 0x05: state 1, anim 0, head home at speed 8
void ZakoAI_Type05_EnterReturnHome_80053BF8(Zako *arg0) {
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = arg0->animTable[0];
    Zako_MoveTowardHome_80055694(arg0, 8, 0);
}
