#include "ctx.h"

extern void ZakoAI_Type06_ShootAtPlayer_8014105C(s32 arg0, s32 arg1, s32 arg2);
extern void Obj_PlaySE_80055424(s32 arg0, s32 arg1);

void ZakoAI_Type06_Fire_80141214(s32 z) {
    ZakoAI_Type06_ShootAtPlayer_8014105C(z, 0, 0);
    Obj_PlaySE_80055424(z, 0xA0);
}
