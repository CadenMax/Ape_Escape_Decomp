#include "ctx.h"
#include "banana.h"

// Data only this file uses. It lives in the image's disassembly: the game's data is not decompiled yet.
extern s8 D_80115DDC_footLiftTable[];
extern u8 D_80115DF4_footLiftRumble[];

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
    case 1:
        o->lift[i].pos = 0;
        o->lift[i].mode = 2;
    case 2:
        c = D_80115DDC_footLiftTable[o->lift[i].pos];
        if (c != 99) {
            o->off[map[i]].y = c;
            o->lift[i].pos++;
            out[2] = D_80115DF4_footLiftRumble[o->lift[i].pos];
            out[3] = 2;
        } else {
            ret = 0;
            o->lift[i].pos = 0;
            o->lift[i].mode = 0;
        }
        break;
    }

    return ret;
}
