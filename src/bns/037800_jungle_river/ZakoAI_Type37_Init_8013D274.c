#include "ctx.h"
#include "zako.h"

extern void Zako_FacePathPoint_8005868C(Zako *, s32);
void ZakoAI_Type37_Init_8013D274(Zako *obj) {
    obj->viewRadius = -0x12C;
    obj->collFlags = -0x3EFF;
    obj->shadowSize = 0xA0;
    obj->viewRadius = -0x14A;
    obj->radius = 0xA0;
    obj->attack = 0;
    obj->flags.w &= ~0x1000;
    obj->flags.w &= ~1;
    if (obj->pathLen != 0) {
        Zako_FacePathPoint_8005868C(obj, 1);
    }
    obj->anim = 2;
    obj->animFrame = obj->animTable[4];
}
