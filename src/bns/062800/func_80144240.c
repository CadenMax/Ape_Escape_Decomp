#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
} Arg;

extern Game D_800EC410;

s32 func_80144240(Arg *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->unk04];
    e->flags |= 0x8000;
    return 0;
}
