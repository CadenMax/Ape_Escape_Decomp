#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnFrom_8006974C(s32, s32, void *, s32);
extern u8 D_801409FC_fxScripts[];

void ZakoAI_Type5F_Trail_8013D62C(Zako *arg0) {
    s32 temp_s1;

    temp_s1 = arg0->attach0;
    Effect_SpawnFrom_8006974C(0xCA, temp_s1, D_801409FC_fxScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, temp_s1, D_801409FC_fxScripts, 0);
}
