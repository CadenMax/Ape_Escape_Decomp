#include "ctx.h"
#include "zako.h"

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);

void ZakoAI_Type5F_Init_8013D684(Zako *arg0) {
    arg0->shadowSize = 0x32;
    arg0->turnSpeed = 0x5B;
    arg0->size = 5;
    arg0->radius = 0x50;
    arg0->viewRadius = 0x82;
    arg0->flags.w &= ~0x1000;
    arg0->velY = 0;
    arg0->posY = arg0->homeY - 0x12C;
    arg0->flags.w &= ~0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 7, 0x5E);
    arg0->loopSE = -1;
    Zako_InitOrbit_80055F3C(arg0, 6);
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
}
