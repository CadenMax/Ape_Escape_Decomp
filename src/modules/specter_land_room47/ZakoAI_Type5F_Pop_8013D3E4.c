#include "ctx.h"

extern void SpecterLand_BurstFlashRings_8013D180(s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Zako_Kill_80051EB8(s32, s32);
extern void ZakoAI_Type5F_StopLoopSE_8013D3B4(s32);

void ZakoAI_Type5F_Pop_8013D3E4(s32 z) {
    SpecterLand_BurstFlashRings_8013D180(z, 0, 0, 0);
    Obj_PlaySE_80055424(z, 0x5F);
    Sound_PlaySE_800878D0(0x15);
    Zako_Kill_80051EB8(z, 1);
    ZakoAI_Type5F_StopLoopSE_8013D3B4(z);
}
