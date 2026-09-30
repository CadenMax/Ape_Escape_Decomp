#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type1E_Zigzag_80140398(s32 arg0, s32 arg1);

void ZakoAI_Type1E_HandSparks_801403C0(Zako *arg0) {
    s32 temp_s0;

    temp_s0 = arg0->attach1;
    ZakoAI_Type1E_Zigzag_80140398(arg0->attach0, 0);
    ZakoAI_Type1E_Zigzag_80140398(temp_s0, 0);
}
