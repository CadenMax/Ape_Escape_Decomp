#include "ctx.h"
#include "zako.h"

typedef struct Sub88 {
    char pad0[0x28];
    u16 anim10Start;                    // animTable[10].start
} Sub88;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type6A_Init_8013F3D0(Zako *z) {
    z->shadowSize = 0xE6;
    z->turnSpeed = 0x5B;
    z->radius = 0x118;
    z->viewRadius = 0x1E0;
    z->hitAnim = 4;
    z->drops = 6;
    z->weight = 7;
    z->unkDD = 1;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x1000000;
    z->flags.w |= 0x200000;
    z->size = 0;
    z->flags.w &= ~0x1000;
    z->life = 0x14;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0x11, 0xD7);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 0x11, 0xD9);
    if (z->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
    }
    z->loopSE = -1;
    z->state = 8;
    z->anim = 0xA;
    z->posY = z->posY - 0xBB8;
    z->animFrame = ((Sub88 *)z->animTable)->anim10Start;
    Zako_DisableCollision_80051E54(z);
}
