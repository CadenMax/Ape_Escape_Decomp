#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type16_BurstEffect_8013DC70(s16, s16, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);

void ZakoAI_Type16_StartHurt_8013DF60(Zako *z) {
    ZakoAI_Type16_BurstEffect_8013DC70(z->posX, z->posY, z->posZ);
    Obj_PlaySE_80055424(z, 0xB1);
    z->state = 0xB;
    Obj_Countdown_800558AC(z, 0x3C);
    Zako_SetTypeModel_80052058(z, 0x6E);
    Zako_SetAnimSet_80052154(z, 0x6E);
    z->rotX = 0xC00;
    z->size = 0;
    z->velY = 0;
    z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x400000;
    z->posY -= 0x1F4;
}
