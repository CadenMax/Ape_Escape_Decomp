// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Boxing_UpdateTrainingTarget_8010806C
#include "ctx.h"
#include "boxer.h"
#include "boxing.h"

// Declared as taking no arguments (the definition takes 1): the shipped code in this file needs it.
void Boxing_UpdateTrainingTarget_8010806C(void);

extern u16 D_80135D08_gameFlags;
extern s16 D_80135D2C_downTimer;
extern void Boxing_UpdateBoxerControl_801067FC(Boxer *);
extern void Boxing_PoseFromAnim_8010A720(Boxer *o, s16 x, s16 y, s16 z, s32 facing, s32 fallAngle);
extern void Boxing_UpdateBodyPoints_8010B960(Boxer *);
extern void Boxing_PoseFromIK_8010AD80(Boxer *);

void Boxing_UpdateBoxer_80108468(Boxer *o) {
    s16 t;
    s16 v;
    s16 lim;
    s32 q;
    s16 s;

    if (o->id >= 0x14) {
        Boxing_UpdateTrainingTarget_8010806C(); // no argument: a0 still holds o
    } else {
        Boxing_UpdateBoxerControl_801067FC(o);
    }

    if ((D_80135D08_gameFlags & 0x500) == 0x100) {
        o->pose[1].vz = 0;
        o->pose[1].vy = 0;
        o->pose[1].vx = 0;
        t = ((0x4000 - o->health) >> 7) + 0x10;
        lim = *(u16 *)o->anim << 7;
        v = t;

        if (t >= 0x80) {
            v = 0x80;
        }

        q = (v * 6) / 5;
        o->animFrame += q;
        if (o->animFrame >= lim) {
            o->animFrame -= lim;
        }

        Boxing_PoseFromAnim_8010A720(o, 0, 0, 0x80, 0x800, 0);
        Boxing_UpdateBodyPoints_8010B960(o);
    } else {
        if (o->downTimer != 0) {
            if (o->downTimer > 0 && o->downTimer < D_80135D2C_downTimer) {
                o->downTimer = D_80135D2C_downTimer;
            }

            s = o->damageBuildup >> 9;
            if (s > 0x40) {
                s = 0x40;
            }

            if (s < 8) {
                s = 8;
            }

            o->downAnimClock += s;

            if (o->downTimer < 0x1F5) {
                Boxing_PoseFromAnim_8010A720(o, o->x, 0, o->z, o->facing, o->fallAngle);
                Boxing_UpdateBodyPoints_8010B960(o);
                D_80135D08_gameFlags |= 0x20;
                return;
            }
        }

        Boxing_PoseFromIK_8010AD80(o);
        Boxing_UpdateBodyPoints_8010B960(o);
    }
}
