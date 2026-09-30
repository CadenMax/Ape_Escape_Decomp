#include "ctx.h"
#include "zako.h"

extern s32 func_80056E9C(s32 x, s32 y, s32 z);

// The C returns nothing; callers use the value func_80056E9C leaves in v0.
void ZakoAI_Type6A_IsAtHome_8013EABC(Zako *e) {
    func_80056E9C(e->posX - e->homeX, e->posZ - e->homeZ, 0x32);
}
