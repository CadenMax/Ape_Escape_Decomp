#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type1F_HitSE_8013D834(Zako *self) {
    if ((self->contact >> 28) == 0xB) {
        Obj_PlaySE_80055424(self, 0x15);
    }
}
