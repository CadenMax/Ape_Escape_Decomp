#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 (or story byte 13 = 5) starts the gimmick finished
    s16 unkA;
    s16 enableEntry;                    // spawn entry held in state 3 until Spike passes x 0, then set to state 0; its room object gets flag 0x8000 at init
    s16 unkE;
} Actor;

extern Game D_800EC410_game;
extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_EnableOnCrossXInit_80142D9C(Actor *self) {
    SpawnEntry *e;
    RoomObj *obj;

    e = &D_800EC410_game.gimmickEntries[self->watchEntry];
    if ((e->state == 1) || (Save_ProgressByte_8009648C(0xD) == 5)) {
        self->state = 2;
        e = &D_800EC410_game.gimmickEntries[self->enableEntry];
        e->state = 0;
    } else {
        self->state = 0;
        e = &D_800EC410_game.gimmickEntries[self->enableEntry];
        e->state = 3;
    }
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    self->unk6 = -1;
    return 0;
}
