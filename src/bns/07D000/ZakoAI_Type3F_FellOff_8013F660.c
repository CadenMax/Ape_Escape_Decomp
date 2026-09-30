#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void ZakoAI_Type3F_StartJump_8013EB94(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);

void ZakoAI_Type3F_FellOff_8013F660(Zako *arg0) {
    if (arg0->state != 0xF) {
        arg0->state = 0xF;
        arg0->anim = 3;
        arg0->animFrame = arg0->animTable[6];
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
        Zako_LoadModel_80052058(arg0, 0x3F);
        arg0->kbMode = 0;
        arg0->turnSpeed = 0x5B;
        arg0->posY = arg0->homeY + 0x538;
        ZakoAI_Type3F_StartJump_8013EB94(arg0, 5);
        Obj_TurnToward_8005687C(arg0, arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ, 0, arg0->turnSpeed);
        Obj_Countdown_800558AC(arg0, 0x14);
    }
}
