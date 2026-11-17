#include "ctx.h"
#include "banana.h"

void Banana_DancerBounce_80103E5C(BananaDancer *o) {
    s32 i, j;

    switch (o->bounceState) {
    case BANANA_BOUNCE_WAIT:
    case 1:
        if (D_80118CC8_bobFrame == 0) {
            o->bounceState = BANANA_BOUNCE_BOB;
        }
        break;
    case BANANA_BOUNCE_BOB:
        if (D_80118CC8_bobFrame == 0) {
            for (i = 0; i < 2; i++) {
                o->input[i].state = BANANA_ARM_INPUT_SHAKE;
                o->input[i].timer = 0;
                o->input[i].cnt = 2;
            }
        }

        for (j = 2; j < 4; j++) {
            { s8 *t = D_80115E0C_bobTable; o->off[j].y = t[D_80118CC8_bobFrame]; }
        }

        for (i = 4; i < 6; i++) {
            { s8 *t = D_80115E0C_bobTable; o->off[i].y += t[D_80118CC8_bobFrame]; }
        }
        break;
    }
}
