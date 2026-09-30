#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_SignalMoverInit_8013DF6C(Actor *arg0) {
    RoomObj *temp;
    SpawnEntry *temp2;

    temp = &D_800EC410_game.roomObjs[arg0->unk04];
    temp2 = &D_800EC410_game.spawnEntries[arg0->unk08];
    if (temp2->state == 2) {
        arg0->unk02 = 1;
        temp->flags = (temp->flags & 0xFFF0) | 2;
    } else {
        arg0->unk02 = 0;
        temp->flags = (temp->flags & 0xFFF0) | 1;
    }
    arg0->unk16 = -1;
    arg0->unk06 = 0;
    return 0;
}
