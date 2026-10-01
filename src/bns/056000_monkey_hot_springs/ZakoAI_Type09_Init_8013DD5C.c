#include "ctx.h"
#include "zako.h"

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);

void ZakoAI_Type09_Init_8013DD5C(Zako *obj) {
    obj->turnSpeed = 0x16;
    obj->attack = 1;
    obj->collFlags = -0x3DFD;
    obj->size = 7;
    obj->radius = 0x118;
    obj->life = 3;
    obj->shadowSize = 400;
    obj->unkDD = 0xFF;
    obj->viewRadius = 400;
    obj->velZ = 0;
    obj->velY = 0;
    obj->velX = 0;
    obj->heading = 0;
    obj->flags.w &= ~0x1000;
    obj->dir.vx = func_8002FC40(0);
    obj->dir.vz = func_8002FB70(obj->heading);
    if (obj->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(obj, 0);
        Zako_FacePathPoint_8005868C(obj, 1);
    }
    obj->flags.w |= 0x2000;
    obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 9, 0);
    obj->loopSE = -1;
    obj->anim = 4;
    obj->animFrame = obj->animTable[8];
}
