#include "ctx.h"
#include "zako.h"

typedef struct Sub8013F528 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013F528;

extern s32 D_80140D40_hittable;
extern s32 D_80140D48_type39Active;
extern Zako *D_80140D4C_type39;
extern void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *, s32);

void ZakoAI_Type39_Init_8013F528(Zako *z) {
    z->shadowSize = 0xB4;
    z->turnSpeed = 0x2D;
    z->attack = 1;
    z->collFlags = -0x7EFD;
    z->radius = 0x8C;
    z->viewRadius = 0x168;
    z->weight = 0xA;
    z->life = 0xE;
    z->hitAnim = 3;
    z->size = 0xF;
    z->loopSE = -1;
    D_80140D40_hittable = 1;
    D_80140D48_type39Active = 1;
    z->flags.w = z->flags.w & ~0x1000;
    ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0xB1);
    z->state = 1;
    z->anim = 3;
    D_80140D4C_type39 = z;
    z->animFrame = ((Sub8013F528 *)z->animTable)->anim3Start;
}
