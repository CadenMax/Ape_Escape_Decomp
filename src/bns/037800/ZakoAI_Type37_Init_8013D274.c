#include "ctx.h"
#include "zako.h"

extern void Zako_FacePathPoint_8005868C(Zako *, s32);
void ZakoAI_Type37_Init_8013D274(Zako *obj) {
    obj->viewRadius = -0x12C;
    obj->unk4A = -0x3EFF;
    obj->unkA0 = 0xA0;
    obj->viewRadius = -0x14A;
    obj->unk44 = 0xA0;
    obj->unk48 = 0;
    obj->flags.w &= ~0x1000;
    obj->flags.w &= ~1;
    if (obj->pathLen != 0) {
        Zako_FacePathPoint_8005868C(obj, 1);
    }
    obj->anim = 2;
    obj->animFrame = obj->animTable[4];
}
