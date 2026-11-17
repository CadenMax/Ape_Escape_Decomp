#include "ctx.h"
#include "banana.h"
#include "libgte.h"

void Banana_DancerArmRotate_80104DD4(BananaDancer *o, s32 i) {
    s16 a;

    if (--o->arm[i].count <= 0) {
        o->arm[i].state = BANANA_ARM_MOVE_IDLE;
        o->input[i].state = BANANA_ARM_INPUT_SHAKE;
        o->input[i].timer = 0;
        o->input[i].cnt = 2;
        o->arm[i].cur = o->arm[i].dst;
        o->arm[i].u.turn.ang = o->arm[i].u.turn.ang0;
    } else {
        a = o->arm[i].u.turn.ang + o->arm[i].u.turn.step;

        if (o->arm[i].u.turn.step >= 0) {
            if (a >= 0x800) {
                a -= 0x1000;
            } else if (a < -0x800) {
                a += 0x1000;
            }
        }

        o->arm[i].u.turn.ang = a;
    }

    o->arm[i].posY = rcos(o->arm[i].u.turn.ang) * 91 / 4096;
    o->arm[i].posX = rsin(o->arm[i].u.turn.ang) * 91 / 4096;
}
