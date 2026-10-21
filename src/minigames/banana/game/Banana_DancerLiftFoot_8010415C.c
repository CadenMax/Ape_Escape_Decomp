#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
} Vec2s;

typedef struct {
    u8 pos;
    u8 mode;
} Seq;

typedef struct {
    u8 pad0[0x1F8];
    Vec2s off[19];                      // per-part offsets (only [0]/[1] = feet are used here)
    Seq seq[2];
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
} Obj;

extern s8 D_80115DDC_footLiftTable[];
extern u8 D_80115DF4_footLiftRumble[];

s32 Banana_DancerLiftFoot_8010415C(Obj *o, s32 i, u8 *out) {
    s32 map[2];
    s32 ret;
    s32 c;

    // empty do/while(0): schedules the o->move load first, ahead of the map setup; needed for the byte match
    do {} while (0);
    ret = o->move;
    map[0] = 0;
    map[1] = 1;

    switch (o->seq[i].mode) {
    case 1:
        o->seq[i].pos = 0;
        o->seq[i].mode = 2;
    case 2:
        c = D_80115DDC_footLiftTable[o->seq[i].pos];
        if (c != 99) {
            o->off[map[i]].y = c;
            o->seq[i].pos++;
            out[2] = D_80115DF4_footLiftRumble[o->seq[i].pos];
            out[3] = 2;
        } else {
            ret = 0;
            o->seq[i].pos = 0;
            o->seq[i].mode = 0;
        }
        break;
    }

    return ret;
}
