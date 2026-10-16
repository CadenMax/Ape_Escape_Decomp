#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *, int);

void ZakoAI_Type52_StopZap_8013FE4C(Zako *self) {
    Zako_SetTypeModel_80052058(self, 0x52);
    self->state = 6;
    self->anim = 3;
    self->animFrame = self->animTable[6];
}
