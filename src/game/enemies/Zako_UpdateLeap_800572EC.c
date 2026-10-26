// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Zako_MoveGetGround_800527AC
#include "ctx.h"
#include "zako.h"

// Declared as taking no arguments (the definition takes 1): the shipped code in this file needs it.
short Zako_MoveGetGround_800527AC(void);

extern s32 Zako_KnockbackBounce_800526A8(Zako *, s16);
extern s16 rcos(s16);
extern s16 rsin(s16);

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
        e->dir.vx = rcos(angle);
        e->dir.vz = rsin(e->heading);
        ret = 0;
        e->flags.w &= ~0x20;
    }

    return ret;
}
