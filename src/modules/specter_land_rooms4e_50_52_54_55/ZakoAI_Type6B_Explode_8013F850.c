#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type6B_ScatterParts_8013E9E0(void);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s32, s32, s32);

void ZakoAI_Type6B_Explode_8013F850(Zako *z) {
    z->state = 0xD;
    ZakoAI_Type6B_ScatterParts_8013E9E0(); // takes z; it arrives through a0
    Obj_Countdown_800558AC(z, 0x3C);
    z->size = 0;
    Zako_DisableCollision_80051E54(z);
    Zako_DropItems_8005218C(z);
    Obj_PlaySE_80055424(z, 0x4D);
    Effect_Explosion_8006B450((s16)z->posX, (s16)z->posY, (s16)z->posZ);
}
