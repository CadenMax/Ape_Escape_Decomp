#include "ctx.h"
#include "zako.h"

extern void Zako_DisableCollision_80051E54(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type11_StartDeath_8013D608(Zako *z) {
    z->state = 7;
    z->anim = 0;
    z->animFrame = *z->animTable;
    Zako_DisableCollision_80051E54(z);
    Obj_PlaySE_80055424(z, 0x9A);
    Obj_Countdown_800558AC(z, 0xC);
    z->turnLeft = 0;
}
