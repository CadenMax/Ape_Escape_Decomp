#include "ctx.h"
#include "zako.h"

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type11_StartDeath_8013D608(Zako *arg0) {
    arg0->state = 7;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    Zako_DisableCollision_80051E54(arg0);
    Obj_PlaySE_80055424(arg0, 0x9A);
    Obj_Countdown_800558AC(arg0, 0xC);
    arg0->turnLeft = 0;
}
