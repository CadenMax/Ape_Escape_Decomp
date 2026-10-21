#include "ctx.h"
#include "zako.h"

extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type4F_Bounce_8013E82C(Zako *z) {
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    z->velY += 7;
    Obj_ApplyVelocity_80055510(z);

    if (groundY < z->posY) {
        z->posY = groundY;

        if (z->unk8F == 2) {
            z->state = 2;
            z->velY = 0;
            Obj_Countdown_800558AC(z, 0x28);
        } else {
            z->velY = -z->velY / 3;
            z->unk8F++;
            z->velX = z->velX / 2;
            z->velZ = z->velZ / 2;
            Obj_PlaySE_80055424(z, 0x51);
        }
    }
}
