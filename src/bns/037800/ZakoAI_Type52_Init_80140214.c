#include "ctx.h"
#include "zako.h"

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type52_ClearBolts_8013F904(void);
extern void ZakoAI_Type52_RegisterCollider_8013F8A4(Zako *);

void ZakoAI_Type52_Init_80140214(Zako *arg0) {
    arg0->shadowSize = 0x12C;
    arg0->turnSpeed = 0x16;
    arg0->size = 0x1B;
    arg0->attack = 0x400;
    arg0->collFlags = -0x3EFF;
    arg0->viewRadius = 0x12C;
    arg0->radius = 0x10E;
    arg0->flags.w |= 0x10000;
    arg0->unkA8 = 0;
    arg0->flags.w |= 0x200;
    arg0->unk8F = 0;
    arg0->flags.w &= ~0x40;
    arg0->pathIdx = 1;
    if (arg0->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(arg0, 0);
        Zako_FacePathPoint_8005868C(arg0, 1);
    }
    ZakoAI_Type52_ClearBolts_8013F904();
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    ZakoAI_Type52_RegisterCollider_8013F8A4(arg0);
}
