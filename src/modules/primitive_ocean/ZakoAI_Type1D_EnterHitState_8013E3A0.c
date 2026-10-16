#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimFrame;

void ZakoAI_Type1D_EnterHitState_8013E3A0(Zako *actor) {
    actor->state = 3;
    actor->anim = 1;
    actor->animFrame = ((AnimFrame *)actor->animTable)[1].start;
    actor->unkA8 = 0x14;
    actor->velZ = 0;
    actor->velY = 0;
    actor->velX = 0;
    actor->animFrame = ((AnimFrame *)actor->animTable)[actor->anim].start + 0xA;
}
