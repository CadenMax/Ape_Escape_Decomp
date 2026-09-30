#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type1E_SparkSE_801405BC(Zako *arg0, u8 arg1) {
    u16 rnd;

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;
    if (((rnd >> 8) & arg1) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
