#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimFrame;

void ZakoAI_Type1D_EnterHitState_8013E3A0(Zako *actor) {
    actor->state = 3;
    actor->anim = 1;
    actor->animFrame = ((AnimFrame *)actor->animTable)[1].unk0;
    actor->unkA8 = 0x14;
    actor->velZ = 0;
    actor->velY = 0;
    actor->velX = 0;
    actor->animFrame = ((AnimFrame *)actor->animTable)[actor->anim].unk0 + 0xA;
}
