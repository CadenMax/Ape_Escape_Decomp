#include "ctx.h"
#include "zako.h"

typedef struct Sub88 {
    char pad0[0x28];
    u16 unk28;
} Sub88;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type6A_Init_8013F3D0(Zako *arg0) {
    arg0->shadowSize = 0xE6;
    arg0->turnSpeed = 0x5B;
    arg0->radius = 0x118;
    arg0->viewRadius = 0x1E0;
    arg0->hitAnim = 4;
    arg0->drops = 6;
    arg0->weight = 7;
    arg0->unkDD = 1;
    arg0->flags.w = (arg0->flags.w & 0xFCFFFFFF) | 0x1000000;
    arg0->flags.w |= 0x200000;
    arg0->size = 0;
    arg0->flags.w &= ~0x1000;
    arg0->life = 0x14;
    arg0->flags.w |= 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0x11, 0xD7);
    arg0->attach1 = Zako_AllocAttachPoint_80057160(arg0, 0x11, 0xD9);
    if (arg0->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    arg0->loopSE = -1;
    arg0->state = 8;
    arg0->anim = 0xA;
    arg0->posY = arg0->posY - 0xBB8;
    arg0->animFrame = ((Sub88 *)arg0->animTable)->unk28;
    Zako_DisableCollision_80051E54(arg0);
}
