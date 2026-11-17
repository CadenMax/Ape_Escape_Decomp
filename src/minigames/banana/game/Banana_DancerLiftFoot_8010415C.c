#include "ctx.h"
#include "banana.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s8 D_80115DDC_footLiftTable[] = {
    0, 0, 0, 0, -1, -3, -6, -10, -13, -15, -16, -16, -16, -16, -16, -15, -13, -10, -6, -1, 0, 99, 0, 0,
};
u8 D_80115DF4_footLiftRumble[] = {
    0, 0, 0, 0, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 70, 200, 200, 99, 0, 0,
};

s32 Banana_DancerLiftFoot_8010415C(BananaDancer *o, s32 i, u8 *out) {
    s32 map[2];
    s32 ret;
    s32 c;

    // empty do/while(0): schedules the o->move load first, ahead of the map setup; needed for the byte match
    do {} while (0);
    ret = o->move;
    map[0] = 0;
    map[1] = 1;

    switch (o->lift[i].mode) {
    case BANANA_LIFT_START:
        o->lift[i].pos = 0;
        o->lift[i].mode = BANANA_LIFT_STEP;
    case BANANA_LIFT_STEP:
        c = D_80115DDC_footLiftTable[o->lift[i].pos];
        if (c != 99) {
            o->off[map[i]].y = c;
            o->lift[i].pos++;
            out[2] = D_80115DF4_footLiftRumble[o->lift[i].pos];
            out[3] = 2;
        } else {
            ret = 0;
            o->lift[i].pos = 0;
            o->lift[i].mode = BANANA_LIFT_IDLE;
        }
        break;
    }

    return ret;
}
