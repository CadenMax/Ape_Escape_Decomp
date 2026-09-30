#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type01_Orbit_8013E284(Zako *);

void ZakoAI_Type01_CheckDeath_8013E2D8(Zako *arg0) {
    if (arg0->monkeySignal == 4) {
        arg0->state = 5;
        arg0->anim = 5;
        arg0->animFrame = arg0->animTable[10];
        arg0->life = 0;
        arg0->monkeySignal = 0;
        ZakoAI_Type01_Orbit_8013E284(arg0);
    }
}
