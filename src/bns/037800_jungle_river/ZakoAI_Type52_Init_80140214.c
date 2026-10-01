#include "ctx.h"
#include "zako.h"

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type52_ClearBolts_8013F904(void);
extern void ZakoAI_Type52_RegisterCollider_8013F8A4(Zako *);

void ZakoAI_Type52_Init_80140214(Zako *self) {
    self->shadowSize = 0x12C;
    self->turnSpeed = 0x16;
    self->size = 0x1B;
    self->attack = 0x400;
    self->collFlags = -0x3EFF;
    self->viewRadius = 0x12C;
    self->radius = 0x10E;
    self->flags.w |= 0x10000;
    self->unkA8 = 0;
    self->flags.w |= 0x200;
    self->unk8F = 0;
    self->flags.w &= ~0x40;
    self->pathIdx = 1;
    if (self->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(self, 0);
        Zako_FacePathPoint_8005868C(self, 1);
    }
    ZakoAI_Type52_ClearBolts_8013F904();
    self->state = 1;
    self->anim = 0;
    self->animFrame = *self->animTable;
    ZakoAI_Type52_RegisterCollider_8013F8A4(self);
}
