#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// Unreferenced: sets the room object's mode to 2, state 1, and saves its x/y/z in unkE/unk10/unk12 (the fields Gimmick_CarryLinkedUpdate reads).
s32 func_801406A0(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->flags = (e->flags & 0xFFF0) | 2;
    arg0->state = 1;
    arg0->unk6 = 0;
    arg0->unkE = e->x;
    arg0->unk10 = e->y;
    arg0->unk12 = e->z;
    return 0;
}
