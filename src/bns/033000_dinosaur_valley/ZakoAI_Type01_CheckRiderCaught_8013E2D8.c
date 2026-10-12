#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type01_Orbit_8013E284(Zako *);

void ZakoAI_Type01_CheckRiderCaught_8013E2D8(Zako *z) {
    if (z->monkeySignal == 4) {
        z->state = 5;
        z->anim = 5;
        z->animFrame = z->animTable[10];
        z->life = 0;
        z->monkeySignal = 0;
        ZakoAI_Type01_Orbit_8013E284(z);
    }
}
