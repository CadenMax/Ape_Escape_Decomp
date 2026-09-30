#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Actor;

extern Game D_800EC410;

s32 func_80140098(Actor *arg0) {
    RoomObj *e;

    e = &D_800EC410.roomObjs[arg0->unk4];
    e->flags = (u16)((e->flags & 0xFFF0) | 1);
    arg0->unk6 = 0;
    arg0->unk2 = 0;
    return 0;
}
