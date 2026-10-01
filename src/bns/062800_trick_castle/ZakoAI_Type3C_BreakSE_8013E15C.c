#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type3C_BreakSE_8013E15C(Zako *entity) {
    Obj_PlaySE_80055424(entity, 0x60);
}
