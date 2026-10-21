#include "ctx.h"
#include "zako.h"

void ZakoAI_Type1E_StartWindUp_80140088(Zako *z, s32 setAnim) {
    z->state = 7;

    if (setAnim != 0) {
        z->anim = 6;
        z->animFrame = z->animTable[0xC];
    }
}
