#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_RideMountInit_8014119C(Actor *arg0) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + arg0->unk4;
    arg0->unk6 = 0;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    arg0->unk2 = 0;
    return 0;
}
