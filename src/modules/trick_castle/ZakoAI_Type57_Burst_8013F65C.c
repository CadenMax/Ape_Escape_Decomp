#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;

extern void Zako_SpawnEffect_80057524(Zako *, int, int, int, int);
extern void ZakoAI_Type57_BurstDebris_8013F1CC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_Kill_80051EB8(Zako *, int);
extern void Sound_FreeLoopSlot_800881F8(int);

void ZakoAI_Type57_Burst_8013F65C(Zako *z) {
    Zako_SpawnEffect_80057524(z, 6, 0, 0x80, 0);
    ZakoAI_Type57_BurstDebris_8013F1CC(z);
    Obj_PlaySE_80055424(z, 0x4D);
    D_800E7860_zakoGen.live = D_800E7860_zakoGen.live - 1;
    Zako_Kill_80051EB8(z, 0);

    if (z->loopSE != -1) {
        Sound_FreeLoopSlot_800881F8(z->loopSE);
    }
}
