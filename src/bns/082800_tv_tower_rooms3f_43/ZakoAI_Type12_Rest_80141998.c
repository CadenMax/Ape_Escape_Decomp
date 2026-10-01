#include "ctx.h"
#include "zako.h"
typedef struct { u16 start, end; } Animation;
extern u16 D_800AE9D0_rand1;
extern void Obj_Countdown_800558AC(Zako *, s32);
void ZakoAI_Type12_Rest_80141998(Zako *actor) {
    u16 random;
    actor->state = 1;
    actor->anim = 0;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    random = D_800AE9D0_rand1;
    actor->animFrame = ((Animation *)actor->animTable)[0].start;
    Obj_Countdown_800558AC(actor, (random >> 9) + 0x40);
}
