#include "ctx.h"
#include "zako.h"

extern s16 Zako_MoveGetGround_800527AC(void);
extern s32 Zako_KnockbackBounce_800526A8(Zako *, s16);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 Zako_UpdateLeap_800572EC(Zako *e) {
    s32 ret;
    s16 angle;

    e->velY += 7;
    ret = Zako_KnockbackBounce_800526A8(e, Zako_MoveGetGround_800527AC());
    if ((e->flags.w >> 5) & 1) {
        e->posX += e->velX;
        e->posZ += e->velZ;
        angle = (e->heading + 0x800) % 0x1000;
        e->heading = angle;
        e->dir.vx = func_8002FC40(angle);
        e->dir.vz = func_8002FB70(e->heading);
        ret = 0;
        e->flags.w &= ~0x20;
    }
    return ret;
}
