#include "ctx.h"
#include "zako.h"

extern int Zako_PopHitResult_8005830C(Zako *, int);
extern void Zako_DisableCollision_80051E54(Zako *);

// declared int but has no return statement
int ZakoAI_Type11_CheckGrab_8013D4C8(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = z->animTable[2];
        Zako_DisableCollision_80051E54(z);
        z->turnLeft = 0;
    }
}
