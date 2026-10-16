#include "ctx.h"
#include "zako.h"

// ZakoAI types 0x05/0x21/0x31: enter state 3 (charge, anim 2), reset turnStep/unkA8/unk8F/orbitAngle
void ZakoAI_Type05_21_31_EnterCharge_80053CD4(Zako *z) {
    u16 frame;
    z->state = 3;
    z->anim = 2;
    frame = z->animTable[5];
    z->turnStep = 0;
    z->unkA8 = 0;
    z->unk8F = 0;
    z->orbitAngle = 0;
    z->animFrame = frame - 1;
}
