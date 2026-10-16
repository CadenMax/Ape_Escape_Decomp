#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame (not read in this file)
} AnimEntry;

void ZakoAI_Type1D_EnterHitState_8013D168(Zako *e) {
    e->state = 3;
    e->anim = 1;
    e->animFrame = ((AnimEntry *)e->animTable)[1].start;
    e->unkA8 = 0x14;
    e->velZ = 0;
    e->velY = 0;
    e->velX = 0;
    e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start + 0xA;
}
