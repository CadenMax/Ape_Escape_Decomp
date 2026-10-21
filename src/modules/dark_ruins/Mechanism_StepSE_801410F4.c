#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s8 unk00[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06;
    s16 seStep;                         // plays SE 0xAE when the room object's unk32 equals this (unk32 is the path step counter on path kinds 2/8/12/14)
} Arg;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);

s32 Mechanism_StepSE_801410F4(Arg *g) {
    RoomObj *e;

    e = D_800EC410_game.roomObjs + g->roomObj;
    if (e->unk32 == g->seStep) {
        Sound_PlaySEAt_80087AF8(0xAE, e);
    }

    return 0;
}
