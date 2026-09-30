#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type25_RampSpeed_8013E6A8(u16 *, s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);

void ZakoAI_Type25_Chase_8013E6F8(Zako *arg0) {
    s32 dx;
    s32 dy;
    s32 limit;

    limit = 0x9C3F;
    dx = D_800EC2A0_player.posX - arg0->posX;
    dy = D_800EC2A0_player.posZ - arg0->posZ;
    if (((dx * dx) + (dy * dy)) <= limit) {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&arg0->scaleZ, 0x14, 0);
        if (arg0->state != 5) {
            arg0->state = 5;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
    } else {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&arg0->scaleZ, 0x14, 1);
        Obj_TurnToward_8005687C(arg0, dx, dy, 0, arg0->turnSpeed);
    }
    Zako_SetForwardVel_80056220(arg0, (s32) ((u16)arg0->scaleZ << 0x10) >> 0x13);
}
