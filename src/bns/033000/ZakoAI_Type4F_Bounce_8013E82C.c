#include "ctx.h"
#include "zako.h"

extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type4F_Bounce_8013E82C(Zako *arg0) {
    s16 height;

    height = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
    arg0->velY += 7;
    Obj_ApplyVelocity_80055510(arg0);
    if (height < arg0->posY) {
        arg0->posY = height;
        if (arg0->unk8F == 2) {
            arg0->state = 2;
            arg0->velY = 0;
            Obj_Countdown_800558AC(arg0, 0x28);
        } else {
            arg0->velY = -arg0->velY / 3;
            arg0->unk8F++;
            arg0->velX = arg0->velX / 2;
            arg0->velZ = arg0->velZ / 2;
            Obj_PlaySE_80055424(arg0, 0x51);
        }
    }
}
