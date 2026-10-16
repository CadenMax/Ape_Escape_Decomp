#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);

void ZakoAI_Type1E_StepEffect_801408C8(Zako *z, s32 side) {
    Zako_SpawnEffect_80057524(z, 5, (s16)(-((z->dir.vz * 65) >> 11) * side), 0,
                  (s16)(((z->dir.vx * 65) >> 11) * side));
    Obj_PlaySE_80055424(z, 0xB7);
    Zako_ShakeCamera_800553EC(z, 0);
}
