#include "ctx.h"
#include "zako.h"

extern void Obj_Countdown_800558AC(Zako *, int);

void ZakoAI_Type25_StartOrbit_8013E5C4(Zako *z) {
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->turnSpeed = 0x5B;
    Obj_Countdown_800558AC(z, 0x3C);
}
