#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type25_RampSpeed_8013E6A8(u16 *, s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);

void ZakoAI_Type25_Chase_8013E6F8(Zako *z) {
    s32 dx;
    s32 dz;
    s32 limit;

    limit = 0x9C3F;
    dx = D_800EC2A0_player.posX - z->posX;
    dz = D_800EC2A0_player.posZ - z->posZ;
    if (((dx * dx) + (dz * dz)) <= limit) {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&z->scaleZ, 0x14, 0);

        if (z->state != 5) {
            z->state = 5;
            Obj_Countdown_800558AC(z, 0x3C);
        }
    } else {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&z->scaleZ, 0x14, 1);
        Obj_TurnToward_8005687C(z, dx, dz, 0, z->turnSpeed);
    }

    Zako_SetForwardVel_80056220(z, (s32) ((u16)z->scaleZ << 0x10) >> 0x13);
}
