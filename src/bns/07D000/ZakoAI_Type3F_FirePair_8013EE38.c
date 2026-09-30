#include "ctx.h"

extern void ZakoAI_Type3F_FireShot_8013D2E8(s32, s32, s32, s32, s32, s32);

void ZakoAI_Type3F_FirePair_8013EE38(s32 arg0, s16 arg1) {
    ZakoAI_Type3F_FireShot_8013D2E8(arg0, 0xC8, arg1, 0xC8, 1, 1);
    ZakoAI_Type3F_FireShot_8013D2E8(arg0, -0xC8, arg1, 0xC8, 1, 0);
}
