#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type16_BurstFX_8013DC70(s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);

void ZakoAI_Type16_StartHurt_8013DF60(Zako *arg0) {
    ZakoAI_Type16_BurstFX_8013DC70(arg0->posX, arg0->posY, arg0->posZ);
    Obj_PlaySE_80055424(arg0, 0xB1);
    arg0->state = 0xB;
    Obj_Countdown_800558AC(arg0, 0x3C);
    Zako_LoadModel_80052058(arg0, 0x6E);
    Zako_SetAnimSet_80052154(arg0, 0x6E);
    arg0->rotX = 0xC00;
    arg0->size = 0;
    arg0->velY = 0;
    arg0->flags.w = (arg0->flags.w & 0xFF3FFFFF) | 0x400000;
    arg0->posY -= 0x1F4;
}
