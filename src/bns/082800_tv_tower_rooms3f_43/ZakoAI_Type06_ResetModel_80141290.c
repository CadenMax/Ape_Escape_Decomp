#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *arg0, s32 arg1);

void ZakoAI_Type06_ResetModel_80141290(Zako *z) {
    Zako_SetTypeModel_80052058(z, 6);
    z->unk8F = 0;
}
