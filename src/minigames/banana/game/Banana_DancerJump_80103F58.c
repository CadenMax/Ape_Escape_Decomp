#include "ctx.h"
#include "banana.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s8 D_80115D8C_jumpBodyTable[];
extern s8 D_80115D64_jumpFeetTable[];
extern u8 D_80115DB4_jumpRumble[];

u8 Banana_DancerJump_80103F58(BananaDancer *o, u8 flag, u8 *pkt) {
    u8 ret = o->move;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    switch (o->jumpMode) {
    case 1:
        o->jumpMode = 2;
        k = D_80115E0C_bobTable[D_80118CC8_bobFrame];
        i = 0;
        while (D_80115D8C_jumpBodyTable[i] < k) {
            i++;
        }

        o->jumpPos = i;
    case 2:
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
            o->jumpMode = 0;

            for (v = 0; v < 2; v++) {
                o->input[v].state = 1;
                o->input[v].timer = 0;
                o->input[v].cnt = 2;
            }

            o->bounceState = 0;
            ret = 0;
        }
        break;
    }

    return ret;
}
