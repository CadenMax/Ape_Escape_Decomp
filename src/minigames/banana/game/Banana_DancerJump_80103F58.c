#include "ctx.h"
#include "banana.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s8 D_80115D8C_jumpBodyTable[] = {
    0, 5, 9, 12, 14, 15, 15, 15, 15, 15, 9, 3, -2, -7, -11, -15, -18, -21, -23, -25, -26, -27, -27, -27, -26, -24,
    -21, -17, -12, -6, 0, 3, 6, 8, 9, 5, 2, 0, 99, 0,
};
s8 D_80115D64_jumpFeetTable[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -2, -7, -11, -15, -18, -21, -23, -25, -26, -27, -27, -27, -26, -24, -21,
    -17, -12, -6, 0, 0, 0, 0, 0, 0, 0, 0, 99, 0,
};
u8 D_80115DB4_jumpRumble[] = {
    0, 70, 70, 70, 70, 70, 0, 0, 0, 0, 250, 250, 250, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 250, 250, 250,
    250, 250, 0, 0, 0, 0, 99, 0, 0,
};

u8 Banana_DancerJump_80103F58(BananaDancer *o, u8 flag, u8 *pkt) {
    u8 ret = o->move;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    switch (o->jumpMode) {
    case BANANA_JUMP_START:
        o->jumpMode = BANANA_JUMP_RUN;
        k = D_80115E0C_bobTable[D_80118CC8_bobFrame];
        i = 0;
        while (D_80115D8C_jumpBodyTable[i] < k) {
            i++;
        }

        o->jumpPos = i;
    case BANANA_JUMP_RUN:
        for (k = 2; k < 4; k++) {
            o->off[k].y = D_80115D8C_jumpBodyTable[o->jumpPos];
        }

        for (j = 4; j < 6; j++) {
            o->off[j].y += D_80115D8C_jumpBodyTable[o->jumpPos];
        }

        for (k = 0; k < 2; k++) {
            o->off[k].y = D_80115D64_jumpFeetTable[o->jumpPos];
        }

        i = D_80115DB4_jumpRumble[o->jumpPos];
        pkt[3] = 2;
        pkt[2] = i;

        if (++o->jumpPos == 0x1F) {
            if (flag) {
                o->jumpPos = 1;
            }
        }

        if (D_80115D8C_jumpBodyTable[o->jumpPos] == 99 || D_80115D64_jumpFeetTable[o->jumpPos] == 99) {
            o->jumpPos = 0;
            o->jumpMode = BANANA_JUMP_IDLE;

            for (v = 0; v < 2; v++) {
                o->input[v].state = BANANA_ARM_INPUT_SHAKE;
                o->input[v].timer = 0;
                o->input[v].cnt = 2;
            }

            o->bounceState = BANANA_BOUNCE_WAIT;
            ret = 0;
        }
        break;
    }

    return ret;
}
