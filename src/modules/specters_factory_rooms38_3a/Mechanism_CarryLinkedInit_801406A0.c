#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

// Unreferenced: sets the room object's mode to 2, state 1, and saves its x/y/z in unkE/unk10/unk12 (the fields Mechanism_CarryLinkedUpdate reads).
// An Init by shape only: room 0x39 pairs CarryLinkedUpdate with Mechanism_DefaultInit.
s32 Mechanism_CarryLinkedInit_801406A0(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;
    e->state = 1;
    e->unk6 = 0;
    e->unkE = obj->x;
    e->unk10 = obj->y;
    e->unk12 = obj->z;
    return 0;
}
