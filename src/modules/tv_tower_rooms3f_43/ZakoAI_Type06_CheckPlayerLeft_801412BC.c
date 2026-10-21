#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type06_PlayerInRange_80140FA0(Zako *arg0);
extern void ZakoAI_Type06_ResetModel_80141290(Zako *arg0);

s32 ZakoAI_Type06_CheckPlayerLeft_801412BC(Zako *z) {
    if (ZakoAI_Type06_PlayerInRange_80140FA0(z) == 0) {
        ZakoAI_Type06_ResetModel_80141290(z);
        z->state = 1;
        return 1;
    }

    return 0;
}
