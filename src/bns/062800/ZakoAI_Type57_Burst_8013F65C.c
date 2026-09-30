#include "ctx.h"
#include "zako.h"

extern u8 D_800E7860_zakoGen[];

extern void Zako_SpawnEffect_80057524(Zako *, int, int, int, int);
extern void ZakoAI_Type57_BurstDebris_8013F1CC(Zako *);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Zako_Kill_80051EB8(Zako *, int);
extern void Sound_FreeLoopSlot_800881F8(int);

void ZakoAI_Type57_Burst_8013F65C(Zako *arg0) {
    Zako_SpawnEffect_80057524(arg0, 6, 0, 0x80, 0);
    ZakoAI_Type57_BurstDebris_8013F1CC(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    D_800E7860_zakoGen[1] = D_800E7860_zakoGen[1] - 1;
    Zako_Kill_80051EB8(arg0, 0);
    if (arg0->loopSE != -1) {
        Sound_FreeLoopSlot_800881F8(arg0->loopSE);
    }
}
