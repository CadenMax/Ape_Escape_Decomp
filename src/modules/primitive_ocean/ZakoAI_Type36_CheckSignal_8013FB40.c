#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type36_Wreck_8013F984(Zako *arg0);

void ZakoAI_Type36_CheckSignal_8013FB40(Zako *z) {
    if (z->monkeySignal == 4) {
        ZakoAI_Type36_Wreck_8013F984(z);
        z->monkeySignal = 0;
    }
}
