#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type57_ScatterDebris_8013DB44(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern ZakoGen D_800E7860_zakoGen;

void ZakoAI_Type57_Explode_8013E11C(Zako *z) {
    Zako_SpawnEffect_80057524(z, 6, 0, 0x80, 0);
    ZakoAI_Type57_ScatterDebris_8013DB44(z);
    Obj_PlaySE_80055424(z, 0x4D);
    D_800E7860_zakoGen.live--;
    Zako_Kill_80051EB8(z, 0);

    if (z->loopSE != -1) {
        Sound_FreeLoopSlot_800881F8(z->loopSE);
    }
}
