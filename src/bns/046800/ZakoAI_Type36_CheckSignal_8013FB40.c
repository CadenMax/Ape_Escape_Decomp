#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type36_Wreck_8013F984(Zako *arg0);

void ZakoAI_Type36_CheckSignal_8013FB40(Zako *arg0) {
    if (arg0->unkCF == 4) {
        ZakoAI_Type36_Wreck_8013F984(arg0);
        arg0->unkCF = 0;
    }
}
