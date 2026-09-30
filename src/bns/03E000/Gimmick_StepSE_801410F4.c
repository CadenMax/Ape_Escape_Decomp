#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s8 unk00[4];
    s16 unk04;
    s16 unk06;
    s16 unk08;
} Arg;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);

s32 Gimmick_StepSE_801410F4(Arg *arg0) {
    RoomObj *e;

    e = D_800EC410_game.roomObjs + arg0->unk04;
    if (e->unk32 == arg0->unk08) {
        Sound_PlaySEAt_80087AF8(0xAE, e);
    }
    return 0;
}
