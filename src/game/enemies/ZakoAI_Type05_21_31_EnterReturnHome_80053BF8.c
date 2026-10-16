#include "ctx.h"
#include "zako.h"

extern void Zako_MoveTowardHome_80055694(Zako *a0, s32 a1, s32 a2);

// ZakoAI types 0x05/0x21/0x31: state 1, anim 0, head home at speed 8
void ZakoAI_Type05_21_31_EnterReturnHome_80053BF8(Zako *z) {
    z->state = 1;
    z->anim = 0;
    z->animFrame = z->animTable[0];
    Zako_MoveTowardHome_80055694(z, 8, 0);
}
