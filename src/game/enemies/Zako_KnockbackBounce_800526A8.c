#include "ctx.h"
#include "zako.h"

s32 Zako_KnockbackBounce_800526A8(Zako *obj, s16 ground) {
    s16 step = obj->velY;

    if (step < 64)
        step = 64;
    if (obj->posY > ground + step && !((obj->flags.w >> 5) & 1)) {
        obj->velX *= -1;
        obj->velZ *= -1;
        obj->flags.w |= 0x20;
    } else if (obj->posY >= ground) {
        obj->posY = ground;

        if ((obj->flags.w >> 10) & 1)
            return 1;
        obj->velY = -obj->velY / 2;
        obj->velX >>= 1;
        obj->velZ >>= 1;
        obj->flags.w |= 0x400;
    }

    return 0;
}
