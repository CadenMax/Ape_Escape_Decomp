#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type6B_ScatterParts_8013E9E0(void);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s32, s32, s32);

void ZakoAI_Type6B_Explode_8013F850(Zako *arg0) {
    arg0->state = 0xD;
    ZakoAI_Type6B_ScatterParts_8013E9E0();
    Obj_Countdown_800558AC(arg0, 0x3C);
    arg0->size = 0;
    Zako_DisableCollision_80051E54(arg0);
    Zako_DropItems_8005218C(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    Effect_Explosion_8006B450((s16)arg0->posX, (s16)arg0->posY, (s16)arg0->posZ);
}
