#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);

void ZakoAI_Type1E_StepFX_801408C8(Zako *arg0, s32 arg1) {
    Zako_SpawnEffect_80057524(arg0, 5, (s16)(-((arg0->dir.vz * 65) >> 11) * arg1), 0,
                  (s16)(((arg0->dir.vx * 65) >> 11) * arg1));
    Obj_PlaySE_80055424(arg0, 0xB7);
    Zako_ShakeCamera_800553EC(arg0, 0);
}
