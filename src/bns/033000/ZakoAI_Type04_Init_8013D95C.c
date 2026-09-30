#include "ctx.h"
#include "zako.h"

extern s32 D_80141154_type04SmashPending;
extern s32 D_80141150;
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);

void ZakoAI_Type04_Init_8013D95C(Zako *obj) {
    obj->turnSpeed = 0x2D;
    obj->collFlags = -0x4000;
    obj->viewRadius = 0x3E8;
    obj->shadowSize = 300;
    obj->life = 4;
    obj->radius = 300;
    obj->attack = 0;
    obj->flags.w &= ~0x1000;
    obj->flags.w &= ~0x8000;
    obj->unk8F = 0;
    obj->pathIdx = 0;
    obj->flags.w &= ~0x40;
    D_80141154_type04SmashPending = 0;
    obj->flags.w |= 0x2200;
    obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 0xD, -1);
    obj->attach1 = Zako_AllocAttachPoint_80057160(obj, 6, 0x3E);
    Zako_WarpToPathPoint_80058658(obj, 0);
    Zako_FacePathPoint_8005868C(obj, 1);
    D_80141150 = 0;
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
}
