#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *arg0, s32 arg1);

void ZakoAI_Type06_ResetModel_80141290(Zako *arg0) {
    Zako_LoadModel_80052058(arg0, 6);
    arg0->unk8F = 0;
}
