#include "ctx.h"
#include "zako.h"

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);

void ZakoAI_Type5F_Init_8013D684(Zako *z) {
    z->shadowSize = 0x32;
    z->turnSpeed = 0x5B;
    z->size = 5;
    z->radius = 0x50;
    z->viewRadius = 0x82;
    z->flags.w &= ~0x1000;
    z->velY = 0;
    z->posY = z->homeY - 0x12C;
    z->flags.w &= ~0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 7, 0x5E);
    z->loopSE = -1;
    Zako_InitOrbit_80055F3C(z, 6);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}
