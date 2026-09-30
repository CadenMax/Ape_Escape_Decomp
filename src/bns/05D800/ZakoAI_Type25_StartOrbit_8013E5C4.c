#include "ctx.h"
#include "zako.h"

extern void Obj_Countdown_800558AC(Zako *, int);

void ZakoAI_Type25_StartOrbit_8013E5C4(Zako *arg0) {
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->turnSpeed = 0x5B;
    Obj_Countdown_800558AC(arg0, 0x3C);
}
