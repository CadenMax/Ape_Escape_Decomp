#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

// turnLeft is used here as a strafe timer (speed scales by turnLeft / 10 below 11) and turnStep only for its sign (side)
void ZakoAI_Type1D_Strafe_8013D4AC(Zako *actor) {
    SVECTOR vel;
    s16 speed;
    s16 timer;

    timer = actor->turnLeft;
    if (timer != 0) {
        if (timer >= 11) {
            speed = actor->unkA8 * 2;
        } else {
            speed = actor->unkA8 * timer / 10 * 2;
        }

        if (actor->turnStep > 0) {
            vel.vx = (actor->dir.vz * speed) >> 12;
            vel.vz = -(actor->dir.vx * speed) >> 12;
        } else {
            vel.vx = -(actor->dir.vz * speed) >> 12;
            vel.vz = (actor->dir.vx * speed) >> 12;
        }

        if (Zako_IsOutsideArea_80055390(actor, 0) == 0) {
            actor->posX += vel.vx;
            actor->posZ += vel.vz;
            actor->posY = (s16)Zako_GetGroundY_80056C78(actor, 0, 0, 0);
        }
    } else {
        actor->state = 1;
    }
}
