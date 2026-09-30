#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

void ZakoAI_Type1D_EnterHitState_8013D168(Zako *e) {
    e->state = 3;
    e->anim = 1;
    e->animFrame = ((AnimEntry *)e->animTable)[1].unk0;
    e->unkA8 = 0x14;
    e->velZ = 0;
    e->velY = 0;
    e->velX = 0;
    e->animFrame = ((AnimEntry *)e->animTable)[e->anim].unk0 + 0xA;
}
