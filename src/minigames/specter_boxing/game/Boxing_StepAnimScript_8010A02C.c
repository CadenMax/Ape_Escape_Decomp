#include "ctx.h"
#include "boxer.h"

extern u8 *D_80135D84_anims;

extern void Boxing_PoseFromAnim_8010A720(Boxer *o, s16 x, s16 y, s16 z, s32 facing, s32 fallAngle);
extern void Boxing_UpdateBodyPoints_8010B960(Boxer *);

static __inline__ s32 seq_step(Boxer *o) {
    s16 v;
    s16 r;

    v = *o->animScript++;
    while (v < 0) {
        switch (v & 0xFF00) {
        default:
            o->animScript += v;
            break;
        case 0x8100:
            o->animScript -= 2;
            r = 1;
            // goto out leaves the loop from inside the switch to the shared return; a return 1 there changes the code; needed for the byte match
            goto out;
        case 0x8000:
            o->altHeadIndex = v & 0xFF;
            break;
        }

        v = *o->animScript++;
    }

    o->anim = D_80135D84_anims + ((s32 *)D_80135D84_anims)[v];
    r = 0;
out:
    return r;
}

void Boxing_StepAnimScript_8010A02C(Boxer *o) {
    s32 lim;
    s32 d;

    d = (*(s16 *)o->animScript * 6) / 5;
    lim = *(s16 *)o->anim << 7;
    o->animFrame += d;
    if (o->animFrame >= lim) {
        o->animFrame &= 0x7F;
        o->animScript++;

        if (seq_step(o)) {
            o->animFrame = lim - 1;
        }
    }

    o->pose[1].vz = 0;
    o->pose[1].vy = 0;
    o->pose[1].vx = 0;
    Boxing_PoseFromAnim_8010A720(o, o->x, o->y, o->z, o->facing, 0);
    Boxing_UpdateBodyPoints_8010B960(o);
}
