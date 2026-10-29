#include "ctx.h"
#include "banana.h"

void Banana_DancerAnimate_801042A8(BananaDancer *obj) {
    u8 buf[4];
    s32 i;
    memset(buf, 0, 4);

    for (i = 0; i < 6; i++) {
        obj->off[i].x = 0;
        obj->off[i].y = 0;
    }

    Banana_DancerArmUpdate_801046C4(obj, 0);
    Banana_DancerArmUpdate_801046C4(obj, 1);

    switch (obj->move) {
    case BANANA_MOVE_LIFT_FOOT0:
        Banana_DancerLiftFoot_8010415C(obj, 0, buf);
        Banana_DancerBounce_80103E5C(obj);
        break;
    case BANANA_MOVE_LIFT_FOOT1:
        Banana_DancerLiftFoot_8010415C(obj, 1, buf);
    case 0:
        Banana_DancerBounce_80103E5C(obj);
        break;
    case BANANA_MOVE_JUMP:
        Banana_DancerJump_80103F58(obj, 0, buf);
        break;
    }
}
