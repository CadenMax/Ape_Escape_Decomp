#include "ctx.h"
#include "zako.h"

extern s32 func_80055390(Zako *, s32);
extern s32 func_80056C78(Zako *, s32, s32, s32);

void func_8013E6E4(Zako *e) {
    SVECTOR sp10;
    s16 v;
    s16 a;

    a = e->turnLeft;
    if (a != 0) {
        if (a >= 11) {
            v = e->unkA8 * 2;
        } else {
            v = (e->unkA8 * a / 10) * 2;
        }
        if (e->turnStep > 0) {
            sp10.vx = (e->dir.vz * v) >> 12;
            sp10.vz = (-(e->dir.vx * v)) >> 12;
        } else {
            sp10.vx = (-(e->dir.vz * v)) >> 12;
            sp10.vz = (e->dir.vx * v) >> 12;
        }
        if (func_80055390(e, 0) == 0) {
            e->posX += sp10.vx;
            e->posZ += sp10.vz;
            e->posY = (s16) func_80056C78(e, 0, 0, 0);
        }
    } else {
        e->state = 1;
    }
}
