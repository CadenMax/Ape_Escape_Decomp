#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);

// turnLeft is used here as a strafe timer (speed scales by turnLeft / 10 below 11) and turnStep only for its sign (side)
void ZakoAI_Type1D_Strafe_8013E6E4(Zako *z) {
    SVECTOR step;
    s16 speed;
    s16 timer;

    timer = z->turnLeft;
    if (timer != 0) {
        if (timer >= 11) {
            speed = z->unkA8 * 2;
        } else {
            speed = (z->unkA8 * timer / 10) * 2;
        }

        if (z->turnStep > 0) {
            step.vx = (z->dir.vz * speed) >> 12;
            step.vz = (-(z->dir.vx * speed)) >> 12;
        } else {
            step.vx = (-(z->dir.vz * speed)) >> 12;
            step.vz = (z->dir.vx * speed) >> 12;
        }

        if (Zako_IsOutsideArea_80055390(z, 0) == 0) {
            z->posX += step.vx;
            z->posZ += step.vz;
            z->posY = (s16) Zako_GetGroundY_80056C78(z, 0, 0, 0);
        }
    } else {
        z->state = 1;
    }
}
