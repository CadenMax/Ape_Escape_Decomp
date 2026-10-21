#include "ctx.h"
#include "zako.h"

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type19_StopLoopSE_8013F96C(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}
