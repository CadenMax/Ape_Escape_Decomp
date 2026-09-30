#include "ctx.h"
#include "zako.h"

void ZakoAI_Type1E_StartWindUp_80140088(Zako *arg0, s32 arg1) {
    arg0->state = 7;
    if (arg1 != 0) {
        arg0->anim = 6;
        arg0->animFrame = arg0->animTable[0xC];
    }
}
