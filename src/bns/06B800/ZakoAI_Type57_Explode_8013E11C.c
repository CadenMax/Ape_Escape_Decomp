#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type57_ScatterDebris_8013DB44(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern u8 D_800E7860_zakoGen[];

void ZakoAI_Type57_Explode_8013E11C(Zako *arg0) {
    Zako_SpawnEffect_80057524(arg0, 6, 0, 0x80, 0);
    ZakoAI_Type57_ScatterDebris_8013DB44(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    D_800E7860_zakoGen[1]--;
    Zako_Kill_80051EB8(arg0, 0);
    if (arg0->loopSE != -1) {
        Sound_FreeLoopSlot_800881F8(arg0->loopSE);
    }
}
