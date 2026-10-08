#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void ZakoAI_Type3F_StartJump_8013EB94(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type3F_FellOff_8013F660(Zako *z) {
    if (z->state != 0xF) {
        z->state = 0xF;
        z->anim = 3;
        z->animFrame = z->animTable[6];
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
        Zako_SetTypeModel_80052058(z, 0x3F);
        z->kbMode = 0;
        z->turnSpeed = 0x5B;
        z->posY = z->homeY + 0x538;
        ZakoAI_Type3F_StartJump_8013EB94(z, 5);
        Obj_TurnToward_8005687C(z, z->homeX - z->posX, z->homeZ - z->posZ, 0, z->turnSpeed);
        Obj_Countdown_800558AC(z, 0x14);
    }
}
