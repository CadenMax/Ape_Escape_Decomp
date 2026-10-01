#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type1E_Zigzag_80140398(s32 arg0, s32 arg1);

void ZakoAI_Type1E_HandSparks_801403C0(Zako *z) {
    s32 attach1;

    attach1 = z->attach1;
    ZakoAI_Type1E_Zigzag_80140398(z->attach0, 0);
    ZakoAI_Type1E_Zigzag_80140398(attach1, 0);
}
